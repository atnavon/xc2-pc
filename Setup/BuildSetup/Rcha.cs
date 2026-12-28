using System.Buffers.Binary;
using System.Numerics;

namespace BuildSetup
{
	[Flags]
	public enum RchaHoldFlag : uint
	{
		None = 0x0,
		Position = 0x1,
		Rotation = 0x2,
		WeaponPosition = 0x4,
		WeaponRotation = 0x8,
		Target = 0x10,
		All = 0x1F,
	}

	[Flags]
	enum RchaTrackFlag : uint
	{
		None = 0x0,
		Constant = 0x1,
		VariableFrameRate = 0x2,
	}

	public class Rcha
	{
		public const string HOLD_TRACK_NAME = "hold";

		private const uint RCHA_MAGIC = 0x62616D;
		private const int HEADER_SIZE = 84;
		private const int TABLE_SIZE_OFFSET = 68;
		private const int TRACK_COUNT_OFFSET = 72;
		private const int FRAME_COUNT_OFFSET = 74;
		private const int ENDIAN_OFFSET = 80;
		private const float JUMP_RATIO = 4.0f;
		private const float POSITION_JUMP_MIN = 0.1f;
		private const float ROTATION_JUMP_MIN = 5.0f * MathF.PI / 180.0f;

		private readonly byte[] _data;
		private readonly Dictionary<uint, int> _tracks = [];

		public int TrackCount { get; }
		public int FrameCount { get; }
		public bool IsCamera => HasTrack("cam/translate_x");

		public Rcha(byte[] data)
		{
			if (!IsRcha(data))
			{
				throw new InvalidDataException("Not an .eva file");
			}

			_data = data;

			TrackCount = BinaryPrimitives.ReadUInt16BigEndian(data.AsSpan(TRACK_COUNT_OFFSET));
			FrameCount = BinaryPrimitives.ReadUInt16BigEndian(data.AsSpan(FRAME_COUNT_OFFSET));

			for (int i = 0; i < TrackCount; ++i)
			{
				_tracks[ReadTable(2, i)] = i;
			}
		}

		public static bool IsRcha(ReadOnlySpan<byte> data)
		{
			return data.Length >= HEADER_SIZE && BinaryPrimitives.ReadUInt32LittleEndian(data) == RCHA_MAGIC && BinaryPrimitives.ReadUInt32LittleEndian(data[ENDIAN_OFFSET..]) == 0;
		}

		private static uint HashString(string str)
		{
			if (string.IsNullOrEmpty(str))
			{
				return 0;
			}

			uint hash = 0x811C9DC5;

			for (int i = 0; i < Math.Min(str.Length, 128); ++i)
			{
				hash = (uint)str[i] ^ (hash * 0x1000193);
			}

			return hash;
		}

		private uint ReadTable(int table, int index)
		{
			return BinaryPrimitives.ReadUInt32BigEndian(_data.AsSpan(HEADER_SIZE + (((table * TrackCount) + index) * sizeof(uint))));
		}

		public bool HasTrack(string name)
		{
			return _tracks.ContainsKey(HashString(name));
		}

		public float[] GetTrack(string name, float defaultValue = 0.0f)
		{
			var values = new float[FrameCount];

			if (!_tracks.TryGetValue(HashString(name), out var index))
			{
				Array.Fill(values, defaultValue);

				return values;
			}

			var flags = (RchaTrackFlag)ReadTable(0, index);
			var cursor = (int)ReadTable(1, index);

			if (flags.HasFlag(RchaTrackFlag.Constant))
			{
				Array.Fill(values, BinaryPrimitives.ReadSingleBigEndian(_data.AsSpan(cursor)));
			}
			else if (flags.HasFlag(RchaTrackFlag.VariableFrameRate))
			{
				var frame = 0;

				while (frame < FrameCount)
				{
					var groupHeader = BinaryPrimitives.ReadUInt32BigEndian(_data.AsSpan(cursor));
					var groupFrameCount = (int)(groupHeader & 0xFFFFFFF);
					var groupType = groupHeader >> 28;

					if (groupFrameCount == 0 || frame + groupFrameCount > FrameCount)
					{
						throw new InvalidDataException($"Bad group in track {name}");
					}

					cursor += sizeof(uint);

					if (groupType == 2)
					{
						var baseValue = BinaryPrimitives.ReadInt32BigEndian(_data.AsSpan(cursor));

						cursor += sizeof(int);
						values[frame] = BitConverter.Int32BitsToSingle(baseValue);

						for (int i = 1; i < groupFrameCount; ++i)
						{
							values[frame + i] = BitConverter.Int32BitsToSingle(baseValue - BinaryPrimitives.ReadInt16BigEndian(_data.AsSpan(cursor + ((i - 1) * sizeof(short)))));
						}

						cursor += Utils.AlignUp((groupFrameCount - 1) * sizeof(short), sizeof(uint));
					}
					else if (groupType == 1)
					{
						values.AsSpan(frame, groupFrameCount).Fill(BinaryPrimitives.ReadSingleBigEndian(_data.AsSpan(cursor)));
						cursor += sizeof(float);
					}
					else
					{
						for (int i = 0; i < groupFrameCount; ++i)
						{
							values[frame + i] = BinaryPrimitives.ReadSingleBigEndian(_data.AsSpan(cursor + (i * sizeof(float))));
						}

						cursor += groupFrameCount * sizeof(float);
					}

					frame += groupFrameCount;
				}
			}
			else
			{
				for (int i = 0; i < FrameCount; ++i)
				{
					values[i] = BinaryPrimitives.ReadSingleBigEndian(_data.AsSpan(cursor + (i * sizeof(float))));
				}
			}

			return values;
		}

		public byte[] AddTrack(string name, float[] values)
		{
			if (HasTrack(name) || values.Length != FrameCount)
			{
				throw new ArgumentException($"Can't add track {name}");
			}

			var newTrackCount = TrackCount + 1;
			var shift = sizeof(uint) * 3;
			var tableEnd = HEADER_SIZE + (TrackCount * shift);
			var output = new byte[_data.Length + shift + (values.Length * sizeof(float))];

			_data.AsSpan(0, HEADER_SIZE).CopyTo(output);
			_data.AsSpan(tableEnd).CopyTo(output.AsSpan(tableEnd + shift));

			BinaryPrimitives.WriteUInt32BigEndian(output.AsSpan(TABLE_SIZE_OFFSET), (uint)(newTrackCount * sizeof(uint)));
			BinaryPrimitives.WriteUInt16BigEndian(output.AsSpan(TRACK_COUNT_OFFSET), (ushort)newTrackCount);

			void WriteTable(int table, int index, uint value)
			{
				BinaryPrimitives.WriteUInt32BigEndian(output.AsSpan(HEADER_SIZE + (((table * newTrackCount) + index) * sizeof(uint))), value);
			}

			for (int i = 0; i < TrackCount; ++i)
			{
				WriteTable(0, i, ReadTable(0, i));
				WriteTable(1, i, ReadTable(1, i) + (uint)shift);
				WriteTable(2, i, ReadTable(2, i));
			}

			var dataOffset = _data.Length + shift;

			WriteTable(0, TrackCount, (uint)RchaTrackFlag.None);
			WriteTable(1, TrackCount, (uint)dataOffset);
			WriteTable(2, TrackCount, HashString(name));

			for (int i = 0; i < values.Length; ++i)
			{
				BinaryPrimitives.WriteSingleBigEndian(output.AsSpan(dataOffset + (i * sizeof(float))), values[i]);
			}

			return output;
		}

		public RchaHoldFlag[] FindHolds()
		{
			var holds = new RchaHoldFlag[FrameCount];

			void Mark(bool[] jumps, RchaHoldFlag flags)
			{
				for (int i = 0; i < jumps.Length; ++i)
				{
					if (jumps[i])
					{
						holds[i] |= flags;
					}
				}
			}

			if (IsCamera)
			{
				Mark(FindPositionJumps("cam/translate_x", "cam/translate_y", "cam/translate_z"), RchaHoldFlag.All);
				Mark(FindRotationJumps(GetCameraRotations()), RchaHoldFlag.All);
			}
			else if (HasTrack("eff/translate_x"))
			{
				Mark(FindPositionJumps("eff/translate_x", "eff/translate_y", "eff/translate_z"), RchaHoldFlag.Position | RchaHoldFlag.Rotation);
				Mark(FindRotationJumps(GetRotations("eff/rotate_x", "eff/rotate_y", "eff/rotate_z")), RchaHoldFlag.Rotation);
			}
			else
			{
				Mark(FindPositionJumps("ptExAnm/AO_translate_x", "ptExAnm/AO_translate_y", "ptExAnm/AO_translate_z"), RchaHoldFlag.Position | RchaHoldFlag.Rotation);
				Mark(FindRotationJumps(GetRotations("ptExAnm/AO_rotate_x", "ptExAnm/AO_rotate_y", "ptExAnm/AO_rotate_z")), RchaHoldFlag.Rotation);
				Mark(FindPositionJumps("ptExAnm/WeaponTranslateX", "ptExAnm/WeaponTranslateY", "ptExAnm/WeaponTranslateZ"), RchaHoldFlag.WeaponPosition | RchaHoldFlag.WeaponRotation);
				Mark(FindRotationJumps(GetRotations("ptExAnm/WeaponRotateX", "ptExAnm/WeaponRotateY", "ptExAnm/WeaponRotateZ")), RchaHoldFlag.WeaponRotation);
				Mark(FindPositionJumps("ptExAnm/AOTGT_translate_x", "ptExAnm/AOTGT_translate_y", "ptExAnm/AOTGT_translate_z"), RchaHoldFlag.Target);
			}

			return holds;
		}

		private bool[] FindPositionJumps(string trackX, string trackY, string trackZ)
		{
			var x = GetTrack(trackX);
			var y = GetTrack(trackY);
			var z = GetTrack(trackZ);

			return FindPositionJumps([.. Enumerable.Range(0, FrameCount).Select(frame => new Vector3(x[frame], y[frame], z[frame]))]);
		}

		public static bool[] FindPositionJumps(Vector3[] positions)
		{
			return FindJumps(positions.Length, frame => Vector3.Distance(positions[frame], positions[frame + 1]), POSITION_JUMP_MIN);
		}

		public static bool[] FindRotationJumps(Quaternion[] rotations)
		{
			return FindJumps(rotations.Length, frame => MathF.Acos(Math.Min(MathF.Abs(Quaternion.Dot(rotations[frame], rotations[frame + 1])), 1.0f)) * 2.0f, ROTATION_JUMP_MIN);
		}

		private static bool[] FindJumps(int frameCount, Func<int, float> calcStep, float jumpMin)
		{
			var steps = new float[Math.Max(frameCount - 1, 0)];
			var jumps = new bool[steps.Length];

			for (int i = 0; i < steps.Length; ++i)
			{
				steps[i] = calcStep(i);
			}

			for (int i = 0; i < steps.Length; ++i)
			{
				var neighborStep = Math.Max(i > 0 ? steps[i - 1] : 0.0f, i + 1 < steps.Length ? steps[i + 1] : 0.0f);

				jumps[i] = steps[i] >= jumpMin && steps[i] > neighborStep * JUMP_RATIO;
			}

			return jumps;
		}

		private Quaternion[] GetRotations(string trackX, string trackY, string trackZ)
		{
			var x = GetTrack(trackX);
			var y = GetTrack(trackY);
			var z = GetTrack(trackZ);

			return Enumerable.Range(0, FrameCount).Select(frame => Quaternion.CreateFromYawPitchRoll(float.DegreesToRadians(y[frame]), float.DegreesToRadians(x[frame]), float.DegreesToRadians(z[frame]))).ToArray();
		}

		private Quaternion[] GetCameraRotations()
		{
			var x = GetTrack("cam/rotate_x");
			var y = GetTrack("cam/rotate_y");
			var z = GetTrack("cam/rotate_z");
			var orders = GetTrack("cam/rotate_order");
			var rotations = new Quaternion[FrameCount];

			for (int i = 0; i < FrameCount; ++i)
			{
				var rotationX = Matrix4x4.CreateRotationX(float.DegreesToRadians(x[i]));
				var rotationY = Matrix4x4.CreateRotationY(float.DegreesToRadians(y[i]));
				var rotationZ = Matrix4x4.CreateRotationZ(float.DegreesToRadians(z[i]));

				rotations[i] = Quaternion.CreateFromRotationMatrix((int)MathF.Round(orders[i]) switch
				{
					0 => rotationX * rotationY * rotationZ,
					1 => rotationY * rotationZ * rotationX,
					2 => rotationZ * rotationX * rotationY,
					3 => rotationX * rotationZ * rotationY,
					4 => rotationY * rotationX * rotationZ,
					5 => rotationZ * rotationY * rotationX,
					_ => throw new InvalidDataException("Unknown rotation order"),
				});
			}

			return rotations;
		}
	}
}
