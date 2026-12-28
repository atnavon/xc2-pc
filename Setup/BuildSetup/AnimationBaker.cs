namespace BuildSetup
{
	public static class AnimationBaker
	{
		private const float JUMP_RATIO = 4.0f;
		private const float POSE_JUMP_RATIO = 0.3f;
		private const float BEND_RATIO = 0.3f;
		private const float JUMP_TOLERANCE_SCALE = 0.05f;
		private const float MOTION_RATIO = 0.2f;
		private const float STRAIGHT_TOLERANCE_SCALE = 0.5f;
		private const float MOVING_STEP_MIN = 0.05f;
		private const float MERGE_TOLERANCE = 0.00001f;

		private static readonly float[] _jumpMin = [0.01f, 3.0f * MathF.PI / 180.0f, 0.01f];
		private static readonly float[] _localJumpMin = [0.01f, 10.0f * MathF.PI / 180.0f, 0.01f];
		private static readonly float[] _localHoldMin = [1.0f, 150.0f * MathF.PI / 180.0f, 1.0f];
		private static readonly float[] _holdStepMin = [0.00001f, 0.05f * MathF.PI / 180.0f, 0.00001f];
		private static readonly float[] _tolerances = [0.005f, 0.5f * MathF.PI / 180.0f, 0.005f];

		private class Channel
		{
			public AnimationCurves Curves { get; }
			public AnimationChannel Type { get; }
			public float[] Values { get; }
			public float[] Steps { get; }
			public bool[] Jumps { get; }
			public float[] Bends { get; }
			public bool IsConstant { get; }

			public Channel(AnimationCurves curves, AnimationChannel type, int frameCount)
			{
				Curves = curves;
				Type = type;
				Values = new float[frameCount * curves.ComponentCount];
				Steps = new float[frameCount - 1];
				Jumps = new bool[frameCount - 1];
				Bends = new float[frameCount];

				IsConstant = curves.Count == 0 || (curves.Count == 1 && IsConstantCurve(0));

				if (IsConstant)
				{
					return;
				}

				var index = 0;

				for (int i = 0; i < frameCount; ++i)
				{
					while (index + 1 < curves.Count && curves.GetFrame(index + 1) <= i)
					{
						index++;
					}

					curves.Evaluate(index, i - curves.GetFrame(index), Values.AsSpan(i * curves.ComponentCount, curves.ComponentCount));
				}

				for (int i = 0; i < Steps.Length; ++i)
				{
					Steps[i] = CalcStep(GetValue(i), GetValue(i + 1));
				}

				for (int i = 0; i < Steps.Length; ++i)
				{
					var neighborStep = Math.Max(i > 0 ? Steps[i - 1] : 0.0f, i + 1 < Steps.Length ? Steps[i + 1] : 0.0f);

					Jumps[i] = Steps[i] > _jumpMin[(int)type] && Steps[i] > neighborStep * JUMP_RATIO;
				}

				for (int i = 1; i < frameCount - 1; ++i)
				{
					Bends[i] = Jumps[i - 1] || Jumps[i] ? 0.0f : CalcBend(GetValue(i - 1), GetValue(i), GetValue(i + 1));
				}

				if (frameCount > 3)
				{
					Bends[0] = Math.Min(Bends[1], Bends[2]);
					Bends[^1] = Math.Min(Bends[^2], Bends[^3]);
				}
			}

			public ReadOnlySpan<float> GetValue(int frame)
			{
				return Values.AsSpan(frame * Curves.ComponentCount, Curves.ComponentCount);
			}

			public int GetEndFrame(int curveIndex, int frameCount)
			{
				return curveIndex + 1 < Curves.Count ? Math.Min(Curves.GetFrame(curveIndex + 1), frameCount - 1) : frameCount - 1;
			}

			public float CalcStep(ReadOnlySpan<float> value1, ReadOnlySpan<float> value2)
			{
				if (Type == AnimationChannel.Rotation)
				{
					var dot = 0.0f;
					var length1 = 0.0f;
					var length2 = 0.0f;

					for (int i = 0; i < value1.Length; ++i)
					{
						dot += value1[i] * value2[i];
						length1 += value1[i] * value1[i];
						length2 += value2[i] * value2[i];
					}

					return MathF.Acos(Math.Min(MathF.Abs(dot) / MathF.Sqrt(length1 * length2), 1.0f)) * 2.0f;
				}

				var distance = 0.0f;

				for (int i = 0; i < value1.Length; ++i)
				{
					distance += (value2[i] - value1[i]) * (value2[i] - value1[i]);
				}

				return MathF.Sqrt(distance);
			}

			private float CalcBend(ReadOnlySpan<float> prevValue, ReadOnlySpan<float> value, ReadOnlySpan<float> nextValue)
			{
				var isRotation = Type == AnimationChannel.Rotation;
				var prevSign = isRotation ? GetSign(value, prevValue) : 1.0f;
				var nextSign = isRotation ? GetSign(value, nextValue) : 1.0f;
				var bend = 0.0f;

				for (int i = 0; i < value.Length; ++i)
				{
					var difference = (prevValue[i] * prevSign) - (2.0f * value[i]) + (nextValue[i] * nextSign);

					bend += difference * difference;
				}

				return MathF.Sqrt(bend) * (isRotation ? 2.0f : 1.0f);
			}

			private bool IsConstantCurve(int index)
			{
				var factors = Curves.GetFactors(index);

				for (int i = 0; i < factors.Length; ++i)
				{
					if (i % 4 != 3 && factors[i] != 0.0f)
					{
						return false;
					}
				}

				return true;
			}
		}

		public static List<int> Bake(Animation animation, IReadOnlySet<int> cutFrames)
		{
			var poseHolds = new List<int>();

			if (animation.FrameCount < 2 || animation.Tracks.Length == 0)
			{
				return poseHolds;
			}

			var stepCount = animation.FrameCount - 1;
			var tracks = new Channel[animation.Tracks.Length][];

			for (int i = 0; i < tracks.Length; ++i)
			{
				tracks[i] = new Channel[(int)AnimationChannel.Count];

				for (int j = 0; j < tracks[i].Length; ++j)
				{
					tracks[i][j] = new Channel(animation.Tracks[i].Channels[j], (AnimationChannel)j, animation.FrameCount);
				}
			}

			var holds = new bool[stepCount];
			var averageSteps = new float[stepCount];

			for (int i = 0; i < stepCount; ++i)
			{
				var jumpCount = 0;
				var positionJumpCount = 0;

				foreach (var track in tracks)
				{
					var position = track[(int)AnimationChannel.Position];

					if (position.Jumps[i])
					{
						positionJumpCount++;
					}
					else
					{
						averageSteps[i] += position.Steps[i];
					}

					if (track.Any(channel => channel.Jumps[i]))
					{
						jumpCount++;
					}
				}

				if (positionJumpCount < tracks.Length)
				{
					averageSteps[i] /= tracks.Length - positionJumpCount;
				}

				holds[i] = cutFrames.Contains(i) || jumpCount > tracks.Length * POSE_JUMP_RATIO;

				if (holds[i])
				{
					poseHolds.Add(i);
				}
			}

			var straightFrames = animation.SpaceMode == AnimationSpaceMode.Local ? FindStraightFrames(tracks, animation.FrameCount, holds) : null;

			foreach (var track in tracks)
			{
				foreach (var channel in track)
				{
					if (!channel.IsConstant)
					{
						BakeChannel(channel, animation, holds, averageSteps, straightFrames);
					}
				}
			}

			return poseHolds;
		}

		private static bool[] FindStraightFrames(Channel[][] tracks, int frameCount, bool[] holds)
		{
			var straightFrames = new bool[frameCount - 1];

			foreach (var channel in tracks.SelectMany(track => track).Where(channel => !channel.IsConstant))
			{
				bool IsJump(int frame)
				{
					return (channel.Jumps[frame] && channel.Steps[frame] > _localJumpMin[(int)channel.Type]) || (holds[frame] && channel.Steps[frame] > _holdStepMin[(int)channel.Type]);
				}

				for (int i = 0; i < channel.Curves.Count; ++i)
				{
					var start = channel.Curves.GetFrame(i);
					var end = channel.GetEndFrame(i, frameCount);
					var maxStep = 0.0f;
					var hasJump = false;

					for (int j = start; j < end; ++j)
					{
						maxStep = Math.Max(maxStep, channel.Steps[j]);
						hasJump |= IsJump(j);
					}

					for (int j = start; j < end; ++j)
					{
						var tolerance = hasJump ? CalcTolerance(channel, j, JUMP_TOLERANCE_SCALE) : Math.Max(CalcTolerance(channel, j, 1.0f), maxStep * MOTION_RATIO);

						straightFrames[j] |= IsJump(j) || IsStray(channel, i, j, tolerance);
					}
				}
			}

			return straightFrames;
		}

		private static void BakeChannel(Channel channel, Animation animation, bool[] holds, float[] averageSteps, bool[]? straightFrames)
		{
			bool IsHold(int frame)
			{
				if (channel.Steps[frame] <= _holdStepMin[(int)channel.Type])
				{
					return false;
				}

				if (holds[frame])
				{
					return true;
				}

				if (!channel.Jumps[frame])
				{
					return false;
				}

				if (animation.SpaceMode == AnimationSpaceMode.Local)
				{
					return channel.Steps[frame] > _localHoldMin[(int)channel.Type];
				}

				if (channel.Type == AnimationChannel.Position)
				{
					return averageSteps[frame] <= MOVING_STEP_MIN && channel.Steps[frame] > averageSteps[frame] * JUMP_RATIO;
				}

				return true;
			}

			bool IsStraight(int curveIndex, int frame, float toleranceScale)
			{
				if (straightFrames != null)
				{
					return straightFrames[frame] && IsStray(channel, curveIndex, frame, _tolerances[(int)channel.Type] * STRAIGHT_TOLERANCE_SCALE);
				}

				return IsStray(channel, curveIndex, frame, CalcTolerance(channel, frame, toleranceScale));
			}

			var builder = new CurveBuilder(channel.Curves.ComponentCount);
			var isModified = false;

			for (int i = 0; i < channel.Curves.Count; ++i)
			{
				var start = channel.Curves.GetFrame(i);
				var end = channel.GetEndFrame(i, animation.FrameCount);
				var toleranceScale = 1.0f;
				var isKept = true;

				for (int j = start; j < end; ++j)
				{
					if (channel.Jumps[j] || IsHold(j))
					{
						toleranceScale = JUMP_TOLERANCE_SCALE;
					}
				}

				for (int j = start; j < end; ++j)
				{
					isKept &= !IsHold(j) && !IsStraight(i, j, toleranceScale);
				}

				if (isKept)
				{
					builder.AddCubic(start, channel.Curves.GetFactors(i), 0);

					continue;
				}

				isModified = true;

				var isCubicOpen = false;

				for (int j = start; j < end; ++j)
				{
					if (IsHold(j))
					{
						builder.AddLinear(j, channel.GetValue(j), channel.GetValue(j), false);
						isCubicOpen = false;
					}
					else if (IsStraight(i, j, toleranceScale))
					{
						builder.AddLinear(j, channel.GetValue(j), channel.GetValue(j + 1), channel.Type == AnimationChannel.Rotation);
						isCubicOpen = false;
					}
					else if (!isCubicOpen)
					{
						builder.AddCubic(j, channel.Curves.GetFactors(i), j - start);
						isCubicOpen = true;
					}
				}
			}

			if (!isModified)
			{
				return;
			}

			var lastFrame = animation.FrameCount - 1;

			if (!builder.IsValueAt(lastFrame, channel.GetValue(lastFrame)))
			{
				builder.AddLinear(lastFrame, channel.GetValue(lastFrame), channel.GetValue(lastFrame), false);
			}

			channel.Curves.SetValues(builder.ToArray());
		}

		private static float CalcTolerance(Channel channel, int frame, float scale)
		{
			var bend = Math.Min(channel.Bends[frame], channel.Bends[frame + 1]);

			return Math.Max(_tolerances[(int)channel.Type] * scale, bend * BEND_RATIO);
		}

		private static bool IsStray(Channel channel, int curveIndex, int frame, float tolerance)
		{
			var componentCount = channel.Curves.ComponentCount;
			var value = channel.GetValue(frame);
			var nextValue = channel.GetValue(frame + 1);
			var sign = channel.Type == AnimationChannel.Rotation ? GetSign(value, nextValue) : 1.0f;

			Span<float> curveValue = stackalloc float[componentCount];
			Span<float> lineValue = stackalloc float[componentCount];

			for (int i = 1; i < 4; ++i)
			{
				var alpha = i / 4.0f;

				channel.Curves.Evaluate(curveIndex, frame + alpha - channel.Curves.GetFrame(curveIndex), curveValue);

				for (int j = 0; j < componentCount; ++j)
				{
					lineValue[j] = value[j] + (((nextValue[j] * sign) - value[j]) * alpha);
				}

				if (!(channel.CalcStep(curveValue, lineValue) <= tolerance))
				{
					return true;
				}
			}

			return false;
		}

		private static float GetSign(ReadOnlySpan<float> value1, ReadOnlySpan<float> value2)
		{
			var dot = 0.0f;

			for (int i = 0; i < value1.Length; ++i)
			{
				dot += value1[i] * value2[i];
			}

			return dot < 0.0f ? -1.0f : 1.0f;
		}

		public static float[] CalcWholeFrameError(Animation animation1, Animation animation2)
		{
			var errors = new float[(int)AnimationChannel.Count];

			if (animation1.FrameCount < 2)
			{
				return errors;
			}

			for (int i = 0; i < animation1.Tracks.Length; ++i)
			{
				for (int j = 0; j < errors.Length; ++j)
				{
					var curves1 = animation1.Tracks[i].Channels[j];
					var curves2 = animation2.Tracks[i].Channels[j];

					if (curves1.Values.AsSpan().SequenceEqual(curves2.Values))
					{
						continue;
					}

					var channel1 = new Channel(curves1, (AnimationChannel)j, animation1.FrameCount);
					var channel2 = new Channel(curves2, (AnimationChannel)j, animation2.FrameCount);

					for (int k = 0; k < animation1.FrameCount; ++k)
					{
						var value = channel1.GetValue(k);
						var magnitude = 0.0f;

						foreach (var component in value)
						{
							magnitude = Math.Max(magnitude, MathF.Abs(component));
						}

						errors[j] = Math.Max(errors[j], channel1.CalcStep(value, channel2.GetValue(k)) / Math.Max(magnitude / 1000.0f, 1.0f));
					}
				}
			}

			return errors;
		}

		private class CurveBuilder
		{
			private readonly int _componentCount;
			private readonly List<float> _values = [];
			private bool _isLastLinear;

			public CurveBuilder(int componentCount)
			{
				_componentCount = componentCount;
			}

			public float[] ToArray()
			{
				return [.. _values];
			}

			public bool IsValueAt(int frame, ReadOnlySpan<float> value)
			{
				var start = _values.Count - 1 - (_componentCount * 4);
				var delta = frame - _values[start];

				for (int i = 0; i < _componentCount; ++i)
				{
					var a = _values[start + 1 + (i * 4)];
					var b = _values[start + 2 + (i * 4)];
					var c = _values[start + 3 + (i * 4)];
					var d = _values[start + 4 + (i * 4)];

					if (MathF.Abs((a * delta * delta * delta) + (b * delta * delta) + (c * delta) + d - value[i]) > MERGE_TOLERANCE)
					{
						return false;
					}
				}

				return true;
			}

			public void AddCubic(int frame, ReadOnlySpan<float> factors, int offset)
			{
				_values.Add(frame);

				for (int i = 0; i < _componentCount; ++i)
				{
					double a = factors[(i * 4) + 0];
					double b = factors[(i * 4) + 1];
					double c = factors[(i * 4) + 2];
					double d = factors[(i * 4) + 3];

					_values.Add((float)a);
					_values.Add((float)((3.0 * a * offset) + b));
					_values.Add((float)((3.0 * a * offset * offset) + (2.0 * b * offset) + c));
					_values.Add((float)((a * offset * offset * offset) + (b * offset * offset) + (c * offset) + d));
				}

				_isLastLinear = false;
			}

			public void AddLinear(int frame, ReadOnlySpan<float> value, ReadOnlySpan<float> nextValue, bool isRotation)
			{
				var sign = isRotation ? GetSign(value, nextValue) : 1.0f;

				if (TryExtend(frame, value, nextValue, sign))
				{
					return;
				}

				_values.Add(frame);

				for (int i = 0; i < _componentCount; ++i)
				{
					_values.Add(0.0f);
					_values.Add(0.0f);
					_values.Add((nextValue[i] * sign) - value[i]);
					_values.Add(value[i]);
				}

				_isLastLinear = true;
			}

			private bool TryExtend(int frame, ReadOnlySpan<float> value, ReadOnlySpan<float> nextValue, float sign)
			{
				if (!_isLastLinear)
				{
					return false;
				}

				var start = _values.Count - 1 - (_componentCount * 4);
				var delta = frame - _values[start];

				for (int i = 0; i < _componentCount; ++i)
				{
					var slope = _values[start + 1 + (i * 4) + 2];
					var lineStart = _values[start + 1 + (i * 4) + 3];

					if (MathF.Abs(lineStart + (slope * delta) - value[i]) > MERGE_TOLERANCE)
					{
						return false;
					}

					if (MathF.Abs(lineStart + (slope * (delta + 1.0f)) - (nextValue[i] * sign)) > MERGE_TOLERANCE)
					{
						return false;
					}
				}

				return true;
			}
		}
	}
}
