#include "AudioDecoderOpus.h"

#include <opus.h>

ssd::AudioDecoderOpus::AudioDecoderOpus()
{
}

ssd::AudioDecoderOpus::~AudioDecoderOpus()
{
	Finalize();
}

void ssd::AudioDecoderOpus::Initialize(uint32 InChannelCount)
{
	if (ChannelCount != InChannelCount)
	{
		ChannelCount = InChannelCount;
		DecoderState = mm::Malloc(MM_TAG_ALLOC(ssd::Mem_Proc), opus_decoder_get_size(InChannelCount));
	}

	opus_decoder_init(mm::Cast<OpusDecoder>(DecoderState), 48000, InChannelCount);
}

void ssd::AudioDecoderOpus::Finalize()
{
	mm::SafeFree(ssd::Mem_Proc, DecoderState);

	ChannelCount = 0;
}

int32 ssd::AudioDecoderOpus::Decode(int16* OutPcmData, uint32 InSampleCount, const void* InOpusData, const uint32* InFrameOffsets, uint32 InFrameCount)
{
	uint32 PcmSampleCount = 0;

	for (uint32 i = 0; i < InFrameCount; ++i)
	{
		if (PcmSampleCount >= InSampleCount)
		{
			return -1;
		}

		const void* Frame = mm::Mem::Offset(InOpusData, InFrameOffsets[i]);
		uint32 FrameSize = InFrameOffsets[i + 1] - InFrameOffsets[i];

		int32 FrameSampleCount = DecodeFrame(OutPcmData, InSampleCount - PcmSampleCount, Frame, FrameSize);

		if (FrameSampleCount < 0)
		{
			return FrameSampleCount;
		}

		PcmSampleCount += FrameSampleCount;

		OutPcmData += FrameSampleCount * ChannelCount;
	}

	return PcmSampleCount;
}

int32 ssd::AudioDecoderOpus::DecodeFrame(int16* OutPcmData, uint32 InSampleCount, const void* InOpusFrameData, uint32 InOpusFrameSize)
{
	if (InOpusFrameSize < 8)
	{
		return -1;
	}

	uint32 PayloadSize = mm::Bit::SwapEndian(*mm::Cast<uint32>(InOpusFrameData));

	if (PayloadSize > InOpusFrameSize)
	{
		return -1;
	}

	const uint8* Payload = mm::Mem::Offset<uint8>(InOpusFrameData, 8);

	return opus_decode(mm::Cast<OpusDecoder>(DecoderState), Payload, PayloadSize, OutPcmData, InSampleCount, 0);
}
