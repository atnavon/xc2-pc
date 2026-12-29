using System.Buffers.Binary;
using System.Runtime.InteropServices;

namespace BuildSetup
{
	public static class WwiseSound
	{
		private const uint RIFF_MAGIC = 0x46464952;
		private const uint FORMAT_MAGIC = 0x20746D66;
		private const uint LOOP_MAGIC = 0x6C706D73;
		private const uint SEEK_MAGIC = 0x6B656573;
		private const uint DATA_MAGIC = 0x61746164;

		private const ushort OPUS_FORMAT = 0x3041;
		private const ushort ADPCM_FORMAT = 0x8311;

		private const int CHANNEL_COUNT_OFFSET = 0x2;
		private const int SAMPLE_RATE_OFFSET = 0x4;
		private const int BLOCK_SIZE_OFFSET = 0xC;
		private const int ADPCM_SAMPLE_COUNT_OFFSET = 0x18;
		private const int LOOP_COUNT_OFFSET = 0x1C;
		private const int LOOP_START_OFFSET = 0x2C;
		private const int LOOP_END_OFFSET = 0x30;
		private const int OPUS_FRAME_SAMPLE_COUNT_OFFSET = 0x12;
		private const int OPUS_SAMPLE_COUNT_OFFSET = 0x18;
		private const int OPUS_SKIP_OFFSET = 0x20;

		private const uint OPUS_HEADER_ID = 0x80000001;
		private const uint OPUS_DATA_ID = 0x80000004;
		private const int OPUS_HEADER_SIZE = 0x28;
		private const int OPUS_FRAME_HEADER_SIZE = 8;

		private const int DATA_ALIGNMENT = 0x40;
		private const int ADPCM_BLOCK_SIZE = 0x10;
		private const int MAX_CHANNEL_COUNT = 2;

		private const int ADPCM_FRAME_HEADER_SIZE = 5;
		private const int ADPCM_STEP_INDEX_MAX = 11;

		private const int SILENCE_SAMPLE_RATE = 48000;
		private const int SILENCE_SAMPLE_COUNT = 480;

		private static readonly int[] _adpcmSteps = [1, 3, 5, 7, 10, 14, 20, 28];
		private static readonly int[] _adpcmStepIndexChanges = [-1, 0, 0, 0, 1, 1, 2, 2];

		public static byte[] Convert(byte[] data)
		{
			var sections = ReadSections(data);
			var format = sections[FORMAT_MAGIC];

			return Utils.Read<ushort>(format, 0) switch
			{
				OPUS_FORMAT => ConvertOpus(format, sections[SEEK_MAGIC], sections[DATA_MAGIC]),
				ADPCM_FORMAT => ConvertAdpcm(format, sections[DATA_MAGIC], ReadLoop(sections.GetValueOrDefault(LOOP_MAGIC))),
				var id => throw new NotSupportedException($"Sound format {id:X4} isn't supported"),
			};
		}

		private static (int Start, int End)? ReadLoop(byte[]? data)
		{
			if (data == null || Utils.Read<int>(data, LOOP_COUNT_OFFSET) == 0)
			{
				return null;
			}

			return (Utils.Read<int>(data, LOOP_START_OFFSET), Utils.Read<int>(data, LOOP_END_OFFSET) + 1);
		}

		private static Dictionary<uint, byte[]> ReadSections(byte[] data)
		{
			if (Utils.Read<uint>(data, 0) != RIFF_MAGIC)
			{
				throw new InvalidDataException("Not a sound file");
			}

			var sections = new Dictionary<uint, byte[]>();

			for (int offset = 12; offset + 8 <= data.Length;)
			{
				var size = Utils.Read<int>(data, offset + 4);

				sections[Utils.Read<uint>(data, offset)] = data.AsSpan(offset + 8, size).ToArray();
				offset += 8 + Utils.AlignUp(size, 2);
			}

			return sections;
		}

		private static byte[] ConvertOpus(byte[] format, byte[] seekTable, byte[] data)
		{
			var channelCount = Utils.Read<ushort>(format, CHANNEL_COUNT_OFFSET);
			var sampleRate = Utils.Read<int>(format, SAMPLE_RATE_OFFSET);
			var frameSampleCount = Utils.Read<ushort>(format, OPUS_FRAME_SAMPLE_COUNT_OFFSET);
			var skipSampleCount = Utils.Read<ushort>(format, OPUS_SKIP_OFFSET);
			var frameSizes = MemoryMarshal.Cast<byte, ushort>(seekTable).ToArray();
			var frameCount = frameSizes.Length;
			var sampleCount = Utils.Read<int>(format, OPUS_SAMPLE_COUNT_OFFSET);

			var frameOffsets = new int[frameCount + 1];
			var frames = new byte[data.Length + (frameCount * OPUS_FRAME_HEADER_SIZE)];
			var sourceOffset = 0;
			var frameOffset = 0;

			for (int i = 0; i < frameCount; ++i)
			{
				BinaryPrimitives.WriteInt32BigEndian(frames.AsSpan(frameOffset), frameSizes[i]);
				data.AsSpan(sourceOffset, frameSizes[i]).CopyTo(frames.AsSpan(frameOffset + OPUS_FRAME_HEADER_SIZE));

				frameOffsets[i] = OPUS_HEADER_SIZE + frameOffset;
				sourceOffset += frameSizes[i];
				frameOffset += OPUS_FRAME_HEADER_SIZE + frameSizes[i];
			}

			frameOffsets[frameCount] = OPUS_HEADER_SIZE + frameOffset;

			if (sourceOffset != data.Length)
			{
				throw new InvalidDataException("The frame sizes don't match the sound data");
			}

			var tableSize = Utils.AlignUp(frameOffsets.Length * sizeof(int), DATA_ALIGNMENT);
			var frameDuration = (int)((long)frameSampleCount * 1000000 / sampleRate);

			var header = new SadfHeader
			{
				DataFormat = SadfHeader.OPUS_FORMAT,
				ChannelCount = (byte)channelCount,
				DataOffset = Marshal.SizeOf<SadfHeader>() + tableSize,
				DataSize = OPUS_HEADER_SIZE + frameOffset,
				SampleRate = sampleRate,
				SampleCount = sampleCount,
				LoopEndSample = sampleCount,
				EncodedDataSize = OPUS_HEADER_SIZE + frameOffset,
				BlockSize = frameDuration,
				LoopEndBlock = frameCount,
				BlockCount = frameCount,
				FrameTableOffset = Marshal.SizeOf<SadfHeader>(),
				FrameTableSize = tableSize,
			};

			var writer = new StructWriter();

			writer.Write<SadfHeader>([header]);
			writer.Write<int>(frameOffsets);
			writer.Align(DATA_ALIGNMENT);
			writer.Write<uint>([OPUS_HEADER_ID, 0x18, (uint)channelCount << 8, (uint)sampleRate, 0x20, 0, 0, skipSampleCount, OPUS_DATA_ID, (uint)frameOffset]);
			writer.Write<byte>(frames);

			return Finish(writer);
		}

		private static byte[] ConvertAdpcm(byte[] format, byte[] data, (int Start, int End)? loop)
		{
			var channelCount = Utils.Read<ushort>(format, CHANNEL_COUNT_OFFSET);
			var sampleCount = Utils.Read<int>(format, ADPCM_SAMPLE_COUNT_OFFSET);
			var frameSize = Utils.Read<ushort>(format, BLOCK_SIZE_OFFSET) / channelCount;
			var channels = Enumerable.Range(0, channelCount).Select(_ => new short[sampleCount]).ToArray();

			for (int offset = 0, sampleOffset = 0; offset + frameSize <= data.Length; offset += frameSize)
			{
				var channel = offset / frameSize % channelCount;
				var frame = DecodeAdpcmFrame(data.AsSpan(offset, frameSize));

				for (int i = 0; i < frame.Length && sampleOffset + i < sampleCount; ++i)
				{
					channels[channel][sampleOffset + i] = frame[i];
				}

				if (channel == channelCount - 1)
				{
					sampleOffset += frame.Length;
				}
			}

			return CreateAdpcm(channels, Utils.Read<int>(format, SAMPLE_RATE_OFFSET), loop);
		}

		public static byte[] CreateSilence()
		{
			return CreateAdpcm([new short[SILENCE_SAMPLE_COUNT]], SILENCE_SAMPLE_RATE, null);
		}

		private static byte[] CreateAdpcm(short[][] channels, int sampleRate, (int Start, int End)? loop)
		{
			if (channels.Length > MAX_CHANNEL_COUNT)
			{
				throw new NotSupportedException($"A sound with {channels.Length} channels isn't supported");
			}

			var sampleCount = channels[0].Length;
			var dataSize = AdpcmEncoder.GetDataSize(sampleCount);
			var channelSize = Utils.AlignUp(dataSize, DATA_ALIGNMENT);
			var blockCount = Utils.AlignUp(dataSize, ADPCM_BLOCK_SIZE) / ADPCM_BLOCK_SIZE;
			var (loopStart, loopEnd) = loop ?? (0, sampleCount - 1);
			var writer = new StructWriter();

			writer.Skip<SadfHeader>(1);

			var encodedChannels = channels.Select(AdpcmEncoder.Encode).ToArray();

			foreach (var (coefficients, _) in encodedChannels)
			{
				writer.Write<short>(coefficients);
				writer.Align(DATA_ALIGNMENT);
				writer.Write<AdpcmHeader>([new AdpcmHeader { SampleCount = sampleCount, SampleRate = sampleRate, IsLoop = (byte)(loop != null ? 1 : 0), LoopStartSample = loopStart, LoopEndSample = loopEnd }]);
			}

			var dataOffset = writer.Size;

			foreach (var (_, data) in encodedChannels)
			{
				writer.Write<byte>(data);
				writer.Align(DATA_ALIGNMENT);
			}

			writer.WriteAt<SadfHeader>(
			[
				new SadfHeader
				{
					DataFormat = SadfHeader.ADPCM_FORMAT,
					ChannelCount = (byte)channels.Length,
					Flags = loop != null ? SadfHeader.LOOP_FLAG : (byte)0,
					DataOffset = dataOffset,
					DataSize = channelSize * channels.Length,
					SampleRate = sampleRate,
					SampleCount = sampleCount,
					LoopStartSample = loopStart,
					LoopEndSample = loopEnd,
					EncodedDataSize = dataSize,
					BlockSize = ADPCM_BLOCK_SIZE,
					LoopEndBlock = blockCount,
					BlockCount = blockCount,
					SecondChannelOffset = channels.Length > 1 ? channelSize : 0,
				},
			], 0);

			return Finish(writer);
		}

		private static short[] DecodeAdpcmFrame(ReadOnlySpan<byte> frame)
		{
			var samples = new short[2 + ((frame.Length - ADPCM_FRAME_HEADER_SIZE) * 2)];

			samples[0] = Utils.Read<short>(frame, 0);
			samples[1] = Utils.Read<short>(frame, 2);

			var stepIndex = Math.Min((int)frame[4], ADPCM_STEP_INDEX_MAX);

			for (int i = 2; i < samples.Length; ++i)
			{
				var value = (frame[ADPCM_FRAME_HEADER_SIZE + ((i - 2) / 2)] >> (i % 2 * 4)) & 0xF;
				var isNegative = value < 8;
				var index = isNegative ? 7 - value : value - 8;
				var step = (_adpcmSteps[index] << stepIndex) >> 1;

				samples[i] = (short)Math.Clamp((2 * samples[i - 1]) - samples[i - 2] + (isNegative ? -step : step), short.MinValue, short.MaxValue);
				stepIndex = Math.Clamp(stepIndex + _adpcmStepIndexChanges[index], 0, ADPCM_STEP_INDEX_MAX);
			}

			return samples;
		}

		private static byte[] Finish(StructWriter writer)
		{
			writer.Align(DATA_ALIGNMENT);

			var data = writer.ToArray();

			BinaryPrimitives.WriteInt32LittleEndian(data.AsSpan(4), data.Length);

			return data;
		}
	}
}
