using System.Runtime.InteropServices;

namespace BuildSetup
{
	public enum AnimationChannel
	{
		Position,
		Rotation,
		Scale,
		Count,
	}

	public class AnimationCurves
	{
		internal long ArrayOffset { get; init; }
		internal long DataOffset { get; init; }
		internal int DataSize { get; init; }

		public int ComponentCount { get; init; }
		public int Stride => 1 + (ComponentCount * 4);
		public int Count => Values.Length / Stride;
		public float[] Values { get; private set; } = [];
		public bool IsModified { get; private set; }

		internal AnimationCurves(float[] values)
		{
			Values = values;
		}

		public void SetValues(float[] values)
		{
			Values = values;
			IsModified = true;
		}

		public int GetFrame(int index)
		{
			return (int)Values[index * Stride];
		}

		public ReadOnlySpan<float> GetFactors(int index)
		{
			return Values.AsSpan((index * Stride) + 1, ComponentCount * 4);
		}

		public void Evaluate(int index, float delta, Span<float> result)
		{
			var factors = GetFactors(index);

			for (int i = 0; i < ComponentCount; ++i)
			{
				var factor = factors.Slice(i * 4, 4);

				result[i] = (factor[0] * delta * delta * delta) + (factor[1] * delta * delta) + (factor[2] * delta) + factor[3];
			}
		}

		public int FindIndex(float frame)
		{
			int low = 0;
			int high = Count;

			while (low < high)
			{
				var mid = (low + high) / 2;

				if (frame < Values[mid * Stride])
				{
					high = mid;
				}
				else
				{
					low = mid + 1;
				}
			}

			return Math.Max(low - 1, 0);
		}
	}

	public class AnimationTrack
	{
		public AnimationCurves[] Channels { get; } = new AnimationCurves[(int)AnimationChannel.Count];
	}

	public class Animation
	{
		private static readonly int[] _componentCounts = [3, 4, 3];

		private readonly byte[] _data;
		private readonly BcHeader _header;

		public int FrameCount { get; }
		public AnimationSpaceMode SpaceMode { get; }
		public AnimationTrack[] Tracks { get; }

		private Animation(byte[] data, BcHeader header, long animationOffset, AnimationHeader animation)
		{
			_data = data;
			_header = header;

			FrameCount = animation.FrameCount;
			SpaceMode = animation.SpaceMode;
			Tracks = new AnimationTrack[animation.Tracks.Count];

			for (int i = 0; i < Tracks.Length; ++i)
			{
				Tracks[i] = new AnimationTrack();

				for (int j = 0; j < (int)AnimationChannel.Count; ++j)
				{
					var arrayOffset = animation.Tracks.Offset + (((i * (int)AnimationChannel.Count) + j) * Marshal.SizeOf<BcArray>());
					var array = Read<BcArray>(data, arrayOffset);
					var size = array.Count * (1 + (_componentCounts[j] * 4)) * sizeof(float);

					Tracks[i].Channels[j] = new AnimationCurves(MemoryMarshal.Cast<byte, float>(data.AsSpan((int)array.Offset, size)).ToArray())
					{
						ArrayOffset = arrayOffset,
						DataOffset = array.Offset,
						DataSize = size,
						ComponentCount = _componentCounts[j],
					};
				}
			}
		}

		private static T Read<T>(ReadOnlySpan<byte> data, long offset) where T : struct
		{
			return MemoryMarshal.Read<T>(data[(int)offset..]);
		}

		public static bool IsAnimation(ReadOnlySpan<byte> data)
		{
			if (data.Length < 0x30 || Read<uint>(data, 0) != BcHeader.BC_MAGIC)
			{
				return false;
			}

			var header = Read<BcHeader>(data, 0);

			return Read<AnimResourceHeader>(data, header.DataOffset).Magic == AnimResourceHeader.ANIM_MAGIC;
		}

		public static Animation? Parse(byte[] data)
		{
			if (!IsAnimation(data))
			{
				throw new InvalidDataException("Not an animation");
			}

			var header = Read<BcHeader>(data, 0);
			var resource = Read<AnimResourceHeader>(data, header.DataOffset);
			var animationOffset = Read<long>(data, resource.BindingOffset + 0x18);
			var animation = Read<AnimationHeader>(data, animationOffset);

			if (animation.Type != AnimationType.Cubic)
			{
				return null;
			}

			return new Animation(data, header, animationOffset, animation);
		}

		public byte[] Save()
		{
			var curves = Tracks.SelectMany(track => track.Channels).Where(channel => channel.IsModified).OrderBy(channel => channel.DataOffset).ToArray();

			if (curves.Length == 0)
			{
				return _data;
			}

			var starts = new long[curves.Length];
			var shifts = new long[curves.Length + 1];

			for (int i = 0; i < curves.Length; ++i)
			{
				starts[i] = curves[i].DataOffset;
				shifts[i + 1] = shifts[i] + (curves[i].Values.Length * sizeof(float)) - curves[i].DataSize;
			}

			var padding = Utils.AlignUp(shifts[^1], 16) - shifts[^1];
			var lastCurveEnd = Tracks.SelectMany(track => track.Channels).Max(channel => channel.DataOffset + channel.DataSize);

			long Move(long offset)
			{
				var index = Array.BinarySearch(starts, offset);

				index = index >= 0 ? index : ~index;

				return offset + shifts[index] + (offset >= lastCurveEnd ? padding : 0);
			}

			var pointersOffset = Move(_header.PointersOffset);
			var output = new byte[pointersOffset + (_header.PointersCount * sizeof(long))];
			var cursor = 0L;

			void CopyTo(long end)
			{
				if (cursor < lastCurveEnd && end > lastCurveEnd)
				{
					CopyTo(lastCurveEnd);
				}

				_data.AsSpan((int)cursor, (int)(end - cursor)).CopyTo(output.AsSpan((int)(cursor + CurrentShift())));
				cursor = end;
			}

			long CurrentShift()
			{
				var index = Array.BinarySearch(starts, cursor);

				index = index >= 0 ? index : ~index;

				return shifts[index] + (cursor >= lastCurveEnd ? padding : 0);
			}

			foreach (var curve in curves)
			{
				CopyTo(curve.DataOffset);
				MemoryMarshal.AsBytes(curve.Values.AsSpan()).CopyTo(output.AsSpan((int)Move(curve.DataOffset)));
				cursor = curve.DataOffset + curve.DataSize;
			}

			CopyTo(_header.PointersOffset);

			for (int i = 0; i < _header.PointersCount; ++i)
			{
				var pointerOffset = Read<long>(_data, _header.PointersOffset + (i * sizeof(long)));
				var newPointerOffset = Move(pointerOffset);
				var newTarget = Move(Read<long>(_data, pointerOffset));

				MemoryMarshal.Write(output.AsSpan((int)newPointerOffset), in newTarget);
				MemoryMarshal.Write(output.AsSpan((int)pointersOffset + (i * sizeof(long))), in newPointerOffset);
			}

			foreach (var curve in curves)
			{
				var count = curve.Count;

				MemoryMarshal.Write(output.AsSpan((int)Move(curve.ArrayOffset) + 8), in count);
			}

			var header = _header;

			header.FileSize = output.Length;
			header.PointersOffset = pointersOffset;

			MemoryMarshal.Write(output, in header);

			return output;
		}
	}
}
