#pragma once

#include "ssd.h"

MM_NAMESPACE(ssd)

inline constexpr uint32 ADPCM_FRAME_SIZE = 8;
inline constexpr uint32 ADPCM_FRAME_SAMPLE_COUNT = 14;

struct AdpcmParameter
{
	int16 Coefficients[16];
};

struct AdpcmContext
{
	int16 PredictionScale;
	int16 History[2];
};

struct AdpcmHeader
{
	alignas(64) ssd::AdpcmParameter Parameter;
	alignas(64) ssd::AdpcmContext Context;
	uint32 SampleCount;
	uint32 SampleRate;
	uint8 Loop;
	uint32 LoopBeginSamplePosition;
	uint32 LoopEndSamplePosition;
};

struct AdpcmFrame
{
	uint8 Scale : 4;
	uint8 Predictor : 4;
	int8 Sample1 : 4;
	int8 Sample0 : 4;
	int8 Sample3 : 4;
	int8 Sample2 : 4;
	int8 Sample5 : 4;
	int8 Sample4 : 4;
	int8 Sample7 : 4;
	int8 Sample6 : 4;
	int8 Sample9 : 4;
	int8 Sample8 : 4;
	int8 Sample11 : 4;
	int8 Sample10 : 4;
	int8 Sample13 : 4;
	int8 Sample12 : 4;
};

class AudioDecoderAdpcm : public mm::NoCopy
{
public:
	AudioDecoderAdpcm();
	~AudioDecoderAdpcm();
	void Initialize(const ssd::AdpcmHeader* InHeaders, uint32 InChannelCount);
	void Finalize();
	void Decode(int16* OutPcmData, uint32 InSampleCount, const void* InAdpcmData, const uint32* InChannelOffsets);
	void DecodeFrame(int16* OutPcmData, uint32 InSampleCount, const uint8* InAdpcmFrameData, uint32 InChannelIndex);

private:
	const ssd::AdpcmHeader* Headers = nullptr;
	uint32 ChannelCount = 0;
	ssd::AdpcmContext Contexts[2];
};

MM_NAMESPACE_END()
