using System.Buffers.Binary;

namespace BuildSetup
{
	public static class AdpcmEncoder
	{
		public const int FRAME_SIZE = 8;
		public const int COEFFICIENT_COUNT = PREDICTOR_COUNT * 2;

		private const int FRAME_SAMPLE_COUNT = 14;
		private const int PREDICTOR_COUNT = 8;
		private const int COEFFICIENT_SHIFT = 11;
		private const int MAX_SCALE = 12;
		private const int MIN_VALUE = -8;
		private const int MAX_VALUE = 7;
		private const int CLUSTER_PASS_COUNT = 6;
		private const double CLUSTER_SPLIT = 0.02;
		private const double REGULARIZATION = 1e-6;

		private struct FrameStatistics
		{
			public double Energy;
			public double PreviousEnergy1;
			public double PreviousEnergy2;
			public double PreviousCorrelation;
			public double Correlation1;
			public double Correlation2;

			public void Add(in FrameStatistics other, double weight)
			{
				Energy += other.Energy * weight;
				PreviousEnergy1 += other.PreviousEnergy1 * weight;
				PreviousEnergy2 += other.PreviousEnergy2 * weight;
				PreviousCorrelation += other.PreviousCorrelation * weight;
				Correlation1 += other.Correlation1 * weight;
				Correlation2 += other.Correlation2 * weight;
			}

			public readonly double GetError(double coefficient1, double coefficient2)
			{
				return Energy + (coefficient1 * coefficient1 * PreviousEnergy1) + (coefficient2 * coefficient2 * PreviousEnergy2) + (2 * coefficient1 * coefficient2 * PreviousCorrelation) - (2 * coefficient1 * Correlation1) - (2 * coefficient2 * Correlation2);
			}

			public readonly (double, double) GetCoefficients()
			{
				var regularization = (PreviousEnergy1 + PreviousEnergy2) * REGULARIZATION;
				var energy1 = PreviousEnergy1 + regularization;
				var energy2 = PreviousEnergy2 + regularization;
				var determinant = (energy1 * energy2) - (PreviousCorrelation * PreviousCorrelation);

				if (determinant <= 0)
				{
					return (0, 0);
				}

				return (((Correlation1 * energy2) - (Correlation2 * PreviousCorrelation)) / determinant, ((Correlation2 * energy1) - (Correlation1 * PreviousCorrelation)) / determinant);
			}
		}

		public static int GetDataSize(int sampleCount)
		{
			var remainingCount = sampleCount % FRAME_SAMPLE_COUNT;

			return (sampleCount / FRAME_SAMPLE_COUNT * FRAME_SIZE) + (remainingCount == 0 ? 0 : 1 + ((remainingCount + 1) / 2));
		}

		public static (short[] Coefficients, byte[] Data) Encode(short[] samples)
		{
			var coefficients = FindCoefficients(samples);
			var frameCount = (samples.Length + FRAME_SAMPLE_COUNT - 1) / FRAME_SAMPLE_COUNT;
			var data = new byte[frameCount * FRAME_SIZE];
			var previous1 = 0;
			var previous2 = 0;
			Span<short> frame = stackalloc short[FRAME_SAMPLE_COUNT];

			for (int i = 0; i < frameCount; ++i)
			{
				var offset = i * FRAME_SAMPLE_COUNT;
				var count = Math.Min(FRAME_SAMPLE_COUNT, samples.Length - offset);

				frame.Clear();
				samples.AsSpan(offset, count).CopyTo(frame);

				BinaryPrimitives.WriteUInt64BigEndian(data.AsSpan(i * FRAME_SIZE), EncodeFrame(frame, coefficients, ref previous1, ref previous2));
			}

			return (coefficients, data);
		}

		private static ulong EncodeFrame(ReadOnlySpan<short> frame, short[] coefficients, ref int previous1, ref int previous2)
		{
			var bestError = long.MaxValue;
			var bestData = 0UL;
			var bestSample1 = 0;
			var bestSample2 = 0;

			for (int predictor = 0; predictor < PREDICTOR_COUNT; ++predictor)
			{
				var coefficient1 = (int)coefficients[predictor * 2];
				var coefficient2 = (int)coefficients[(predictor * 2) + 1];
				var firstScale = FindScale(frame, coefficient1, coefficient2, previous1, previous2);

				for (int scale = Math.Max(firstScale - 1, 0); scale <= Math.Min(firstScale + 1, MAX_SCALE); ++scale)
				{
					var data = (ulong)((predictor << 4) | scale);
					var error = 0L;
					var sample1 = previous1;
					var sample2 = previous2;
					var step = 1 << (scale + COEFFICIENT_SHIFT);

					for (int i = 0; i < frame.Length && error < bestError; ++i)
					{
						var prediction = (coefficient1 * sample1) + (coefficient2 * sample2);
						var value = Math.Clamp((int)Math.Round((((double)frame[i] * (1 << COEFFICIENT_SHIFT)) - prediction) / step), MIN_VALUE, MAX_VALUE);
						var sample = Math.Clamp((int)((((long)value * step) + prediction + (1 << (COEFFICIENT_SHIFT - 1))) >> COEFFICIENT_SHIFT), short.MinValue, short.MaxValue);
						var difference = frame[i] - sample;

						error += (long)difference * difference;
						data = (data << 4) | (uint)(value & 0xF);
						sample2 = sample1;
						sample1 = sample;
					}

					if (error < bestError)
					{
						bestError = error;
						bestData = data;
						bestSample1 = sample1;
						bestSample2 = sample2;
					}
				}
			}

			previous1 = bestSample1;
			previous2 = bestSample2;

			return bestData;
		}

		private static int FindScale(ReadOnlySpan<short> frame, int coefficient1, int coefficient2, int previous1, int previous2)
		{
			var maxDifference = 0;

			foreach (var sample in frame)
			{
				maxDifference = Math.Max(maxDifference, Math.Abs(sample - (((coefficient1 * previous1) + (coefficient2 * previous2)) >> COEFFICIENT_SHIFT)));
				previous2 = previous1;
				previous1 = sample;
			}

			var scale = 0;

			while (scale < MAX_SCALE && maxDifference > MAX_VALUE << scale)
			{
				++scale;
			}

			return scale;
		}

		private static short[] FindCoefficients(short[] samples)
		{
			var frames = ReadStatistics(samples);
			var clusters = new List<(double Coefficient1, double Coefficient2)> { FindCluster(frames) };

			while (clusters.Count < PREDICTOR_COUNT)
			{
				clusters = [.. clusters.SelectMany(cluster => new[] { (cluster.Coefficient1 + CLUSTER_SPLIT, cluster.Coefficient2 - CLUSTER_SPLIT), (cluster.Coefficient1 - CLUSTER_SPLIT, cluster.Coefficient2 + CLUSTER_SPLIT) })];

				for (int i = 0; i < CLUSTER_PASS_COUNT; ++i)
				{
					UpdateClusters(frames, clusters);
				}
			}

			return [.. clusters.SelectMany(cluster => new[] { ToFixedPoint(cluster.Coefficient1), ToFixedPoint(cluster.Coefficient2) })];
		}

		private static short ToFixedPoint(double coefficient)
		{
			return (short)Math.Clamp(Math.Round(coefficient * (1 << COEFFICIENT_SHIFT)), short.MinValue, short.MaxValue);
		}

		private static FrameStatistics[] ReadStatistics(short[] samples)
		{
			var frames = new List<FrameStatistics>();

			for (int i = 0; i < samples.Length; i += FRAME_SAMPLE_COUNT)
			{
				var frame = new FrameStatistics();

				for (int j = i; j < Math.Min(i + FRAME_SAMPLE_COUNT, samples.Length); ++j)
				{
					var sample = (double)samples[j];
					var previous1 = j > 0 ? (double)samples[j - 1] : 0;
					var previous2 = j > 1 ? (double)samples[j - 2] : 0;

					frame.Energy += sample * sample;
					frame.PreviousEnergy1 += previous1 * previous1;
					frame.PreviousEnergy2 += previous2 * previous2;
					frame.PreviousCorrelation += previous1 * previous2;
					frame.Correlation1 += sample * previous1;
					frame.Correlation2 += sample * previous2;
				}

				if (frame.Energy > 0)
				{
					frames.Add(frame);
				}
			}

			return [.. frames];
		}

		private static (double, double) FindCluster(FrameStatistics[] frames)
		{
			var sum = new FrameStatistics();

			foreach (var frame in frames)
			{
				sum.Add(frame, 1 / frame.Energy);
			}

			return sum.GetCoefficients();
		}

		private static void UpdateClusters(FrameStatistics[] frames, List<(double Coefficient1, double Coefficient2)> clusters)
		{
			var sums = new FrameStatistics[clusters.Count];

			foreach (var frame in frames)
			{
				var bestIndex = 0;
				var bestError = double.MaxValue;

				for (int i = 0; i < clusters.Count; ++i)
				{
					var error = frame.GetError(clusters[i].Coefficient1, clusters[i].Coefficient2);

					if (error < bestError)
					{
						bestIndex = i;
						bestError = error;
					}
				}

				sums[bestIndex].Add(frame, 1 / frame.Energy);
			}

			for (int i = 0; i < clusters.Count; ++i)
			{
				if (sums[i].Energy > 0)
				{
					clusters[i] = sums[i].GetCoefficients();
				}
			}
		}
	}
}
