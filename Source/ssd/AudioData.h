#pragma once

#include "ssd.h"

MM_NAMESPACE(ssd)

enum AudioDataType : uint8
{
	AudioDataType_None,
	AudioDataType_PCM,
	AudioDataType_ADPCM,
	AudioDataType_OPUS,
};

struct AudioDataInfo
{
	uint32 FileSize = 0;
	uint32 DataOffset = 0;
	uint32 DataSize = 0;
	uint32 StreamType = 0;
	float SampleRate = 48000.0f;
	uint32 SampleCount = 0;
	ssd::AudioDataType DataType = ssd::AudioDataType_None;
	uint8 ChannelCount = 0;
	uint32 BytesPerSample = 0;
	uint32 BytesPerBlock = 0;
	uint32 LoopStartSample = 0;
	uint32 LoopEndSample = 0;
	bool bLoop = false;
	uint32 OpusFrameTableOffset = 0;
	uint32 OpusFrameTableSize = 0;
	uint32 SamplesPerFrame = 0;
	uint32 LoopStartFrame = 0;
	uint32 LoopEndFrame = 0;
	uint32 FrameCount = 0;
	uint32 FrameSize = 0;
};

MM_NAMESPACE_END()
