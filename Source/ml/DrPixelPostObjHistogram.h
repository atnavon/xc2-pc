#pragma once

#include "ml.h"

#include "DrPixelPostObj.h"

MM_NAMESPACE(ml)

class DrPixelPostObjHistogram : public ml::DrPixelPostObj
{
public:
	explicit DrPixelPostObjHistogram(ml::DrManager* InDrawManager, ml::DrPixelManager* InPixelManager, ml::DrPixelPostManager* InPixelPostManager);
	~DrPixelPostObjHistogram();
	void Update();
	void Render();
	void Reset(float InMaxLuminance);
	float GetLuminanceByWeight(float InWeight, bool bInPrev);

private:
	static constexpr uint32 BIN_COUNT = 11;

	ml::DrOccQuery* OcclusionQuery = nullptr;
	uint32 BinIndex = 0;
	float LuminanceBins[BIN_COUNT] = {};
	uint32 SamplePassedBins[BIN_COUNT] = {};
	float WeightBins[BIN_COUNT] = {};
	uint32 ResetFrameCounter = BIN_COUNT;
	bool bInRange = false;
	float SmoothedLuminanceMin = 0.0f;
	float SmoothedLuminanceMax = 100000.0f;
};

MM_NAMESPACE_END()
