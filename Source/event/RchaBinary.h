#pragma once

#include "event.h"

MM_NAMESPACE(event)
MM_NAMESPACE(bin)

inline constexpr uint32 RCHA_MAGIC = '\0bam';

enum RchaTrackFlags : uint32
{
	RchaTrackFlag_None = 0x0,
	RchaTrackFlag_Constant = 0x1,
	RchaTrackFlag_VariableFrameRate = 0x2,
};

struct RchaHeader
{
	uint32 Magic;
	char Path[64];
	MM_UNUSED_FIELD(uint32);
	uint16 TrackCount;
	uint16 FrameCount;
	uint16 FrameMin;
	uint16 FrameMax;
	uint32 Endian;
};

MM_NAMESPACE_END()
MM_NAMESPACE_END()
