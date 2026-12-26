#pragma once

#include "ml.h"

MM_NAMESPACE(ml)

enum DrMdoAfterImageFlag : uint8
{
	DrMdoAfterImageFlag_PendingReleaseEven,
	DrMdoAfterImageFlag_PendingReleaseOdd,
	DrMdoAfterImageFlag_COUNT,
};

MM_ENUM_BITMAP(DrMdoAfterImageFlag, DrMdoAfterImageFlags);

class DrMdoAfterImage : public mm::NoCopy
{
public:
	explicit DrMdoAfterImage(ml::DrMdoCtlNom* InModel, const ml::DrMdoAfterImageParams& InParams);
	~DrMdoAfterImage();
	void Finalize();
	void Update(float InDeltaTime);
	void Capture();
	void Release();
	bool IsRelease() const;

private:
	ml::DrMdoAfterImageFlags Flags;
	uint32 CaptureCount = 0;
	uint32 CaptureIndex = 0;
	ml::DrMdoAfterImageCapture* Captures = nullptr;
	ml::DrMdoCtlNom* Model = nullptr;
	float ElapsedTime = 0.0f;
	float Duration = 0.0f;
	float FadeOutStartTime = 0.0f;
	float CaptureInterval = 0.0f;
	mm::Col3 RimBloomColorStart = mm::Col3::Black;
	float RimBloomPowerStart = 0.0f;
	float RimBloomBlackRatioStart = 0.0f;
	float RimBloomEmissiveStart = 0.0f;
	mm::Col3 RimBloomColorEnd = mm::Col3::Black;
	float RimBloomPowerEnd = 0.0f;
	float RimBloomBlackRatioEnd = 0.0f;
	float RimBloomEmissiveEnd = 0.0f;
};

struct DrMdoAfterImageCapture
{
	ml::DrMdoCtlNom* Model = nullptr;
	float ElapsedTime = 0.0f;
};

struct DrMdoAfterImageParams
{
	float CaptureInterval = 0.0f;
	float Duration = 0.0f;
	float FadeOutStart = 0.0f;
	mm::Col3 RimBloomColorStart = mm::Col3::Orange;
	float RimBloomPowerStart = 0.3f;
	float RimBloomBlackRatioStart = 0.0f;
	float RimBloomEmissiveStart = 0.0f;
	mm::Col3 RimBloomColorEnd = mm::Col3::Orange;
	float RimBloomPowerEnd = 0.3f;
	float RimBloomBlackRatioEnd = 0.0f;
	float RimBloomEmissiveEnd = 0.0f;
};

MM_NAMESPACE_END()
