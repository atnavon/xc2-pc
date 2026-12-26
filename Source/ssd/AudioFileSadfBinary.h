#pragma once

#include "ssd.h"

MM_NAMESPACE(ssd)
MM_NAMESPACE(bin)

inline constexpr uint32 SADF_MAGIC = 'fdas';
inline constexpr uint32 SADF_FORMAT_PCM = 'mcpi';
inline constexpr uint32 SADF_FORMAT_ADPCM = 'mcpd';
inline constexpr uint32 SADF_FORMAT_OPUS = 'supo';

enum SadfFlags : uint8
{
	SadfFlag_None = 0x0,
	SadfFlag_Loop = 0x2,
};

struct SadfHeader
{
	uint32 Magic;
	uint32 FileSize;
	uint32 DataFormat;
	MM_UNUSED_FIELD(uint32);
	uint32 HeaderFormat;
	uint32 HeaderSize;
	uint8 ChannelCount;
	SadfFlags Flags;
	uint32 DataOffset;
	uint32 DataSize;
	uint32 SampleRate;
	uint32 SampleCount;
	uint32 LoopStartSample;
	uint32 LoopEndSample;
	uint32 AdpcmDataSize;
	uint32 StreamType;
	MM_UNUSED_FIELD(uint32);
	uint32 StreamBitrate;
	uint32 StreamBlockSize;
	uint32 StreamLoopStartBlock;
	uint32 StreamLoopEndBlock;
	uint32 StreamBlockCount;
	uint32 OpusFrameTableOffset;
	uint32 OpusFrameTableSize;
	MM_UNUSED_FIELD(uint32);
	uint32 AdpcmChannelOffsets[8];
};

MM_NAMESPACE_END()
MM_NAMESPACE_END()
