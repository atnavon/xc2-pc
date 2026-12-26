#include "AudioDecoderAdpcm.h"

ssd::AudioDecoderAdpcm::AudioDecoderAdpcm()
{
}

ssd::AudioDecoderAdpcm::~AudioDecoderAdpcm()
{
	Finalize();
}

void ssd::AudioDecoderAdpcm::Initialize(const ssd::AdpcmHeader* InHeaders, uint32 InChannelCount)
{
	Headers = InHeaders;
	ChannelCount = InChannelCount;

	for (uint32 i = 0; i < InChannelCount; ++i)
	{
		Contexts[i] = Headers[i].Context;
	}
}

void ssd::AudioDecoderAdpcm::Finalize()
{
	Headers = nullptr;
}

void ssd::AudioDecoderAdpcm::Decode(int16* OutPcmData, uint32 InSampleCount, const void* InAdpcmData, const uint32* InChannelOffsets)
{
	uint32 PcmSampleCount = mm::Math::Min(InSampleCount, Headers[0].SampleCount);
	uint32 FrameIndex = 0;

	while (PcmSampleCount)
	{
		uint32 FrameSampleCount = mm::Math::Min(PcmSampleCount, ssd::ADPCM_FRAME_SAMPLE_COUNT);

		for (uint32 i = 0; i < ChannelCount; ++i)
		{
			DecodeFrame(OutPcmData, FrameSampleCount, mm::Mem::Offset<uint8>(InAdpcmData, InChannelOffsets[i] + FrameIndex * ssd::ADPCM_FRAME_SIZE), i);
		}

		OutPcmData += FrameSampleCount * ChannelCount;
		PcmSampleCount -= FrameSampleCount;
		FrameIndex++;
	}
}

void ssd::AudioDecoderAdpcm::DecodeFrame(int16* OutPcmData, uint32 InSampleCount, const uint8* InAdpcmFrameData, uint32 InChannelIndex)
{
	const ssd::AdpcmFrame* Frame = mm::PtrCast<ssd::AdpcmFrame>(InAdpcmFrameData);

	int8 AdpcmSamples[ssd::ADPCM_FRAME_SAMPLE_COUNT];

	AdpcmSamples[0] = Frame->Sample0;
	AdpcmSamples[1] = Frame->Sample1;
	AdpcmSamples[2] = Frame->Sample2;
	AdpcmSamples[3] = Frame->Sample3;
	AdpcmSamples[4] = Frame->Sample4;
	AdpcmSamples[5] = Frame->Sample5;
	AdpcmSamples[6] = Frame->Sample6;
	AdpcmSamples[7] = Frame->Sample7;
	AdpcmSamples[8] = Frame->Sample8;
	AdpcmSamples[9] = Frame->Sample9;
	AdpcmSamples[10] = Frame->Sample10;
	AdpcmSamples[11] = Frame->Sample11;
	AdpcmSamples[12] = Frame->Sample12;
	AdpcmSamples[13] = Frame->Sample13;

	int32 Scale = (1 << Frame->Scale) << 11;
	int32 Predictor = Frame->Predictor;
	int16 Coefficient0 = Headers[InChannelIndex].Parameter.Coefficients[Predictor * 2];
	int16 Coefficient1 = Headers[InChannelIndex].Parameter.Coefficients[Predictor * 2 + 1];

	for (uint32 i = 0; i < InSampleCount; ++i)
	{
		int32 Sample = (((AdpcmSamples[i] * Scale) + (Coefficient0 * Contexts[InChannelIndex].History[0] + Coefficient1 * Contexts[InChannelIndex].History[1])) + 1024) >> 11;

		Sample = mm::Math::Clamp(Sample, INT16_MIN, INT16_MAX);

		Contexts[InChannelIndex].History[1] = Contexts[InChannelIndex].History[0];
		Contexts[InChannelIndex].History[0] = Sample;

		OutPcmData[i * ChannelCount + InChannelIndex] = Sample;
	}
}
