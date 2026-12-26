#pragma once

#include "ml.h"

#include "mm/Lock.h"

MM_NAMESPACE(ml)

struct VibrationValue
{
	float AmplitudeLow = 0.0f;
	float FrequencyLow = 160.0f;
	float AmplitudeHigh = 0.0f;
	float FrequencyHigh = 320.0f;
};

struct VibrationPlayer : mm::NoCopy
{
	bool Load(const void* InBinData, uint32 InSize);
	void Unload();
	void Play();
	void Stop();
	void SetLoop(bool bInLoop);
	void Update(ml::VibrationValue& OutValue);
	bool IsLoaded() const;
	bool IsPlaying() const;

private:
	int32 SampleCount = 0;
	int32 LoopStartPosition = 0;
	int32 LoopEndPosition = 0;
	int32 LoopInterval = 0;
	int32 Position = 0;
	int32 NextPosition = 0;
	bool bLoaded = false;
	bool bPlaying = false;
	bool bLoop = false;
	const ml::bin::VibrationSample* BinSamples = nullptr;
};

MM_NAMESPACE_END()
