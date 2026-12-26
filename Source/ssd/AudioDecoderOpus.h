#pragma once

#include "ssd.h"

MM_NAMESPACE(ssd)

inline constexpr uint32 OPUS_FRAME_SIZE_MAX = 1508;

class AudioDecoderOpus : public mm::NoCopy
{
public:
	AudioDecoderOpus();
	~AudioDecoderOpus();
	void Initialize(uint32 InChannelCount);
	void Finalize();
	int32 Decode(int16* OutPcmData, uint32 InSampleCount, const void* InOpusData, const uint32* InFrameOffsets, uint32 InFrameCount);
	int32 DecodeFrame(int16* OutPcmData, uint32 InSampleCount, const void* InOpusFrameData, uint32 InOpusFrameSize);

private:
	void* DecoderState = nullptr;
	uint32 ChannelCount = 0;
};

MM_NAMESPACE_END()
