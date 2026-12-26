#pragma once

#include "ml.h"

MM_NAMESPACE(ml)
MM_NAMESPACE(bin)

struct VibrationHeader
{
	uint32 HeaderSize;
	uint16 Version;
	uint16 SampleRate;
	uint32 LoopStart;
	uint32 LoopEnd;
	uint32 LoopWait;
};

struct VibrationSample
{
	uint8 AmplitudeLow;
	uint8 FrequencyLow;
	uint8 AmplitudeHigh;
	uint8 FrequencyHigh;
};

MM_NAMESPACE_END()
MM_NAMESPACE_END()
