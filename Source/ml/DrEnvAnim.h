#pragma once

#include "ml.h"

MM_NAMESPACE(ml)

class DrEnvAnim : public mm::NoCopy
{
public:
	void Initialize(const void* InBinBase, const ml::bin::DrEnvAnimData* InBinData, float* InAnimationTimes);
	float GetAnimationTimeMax() const;
	void UpdateAnimationTime(uint32 InAnimationIndex, float InDeltaTime);
	void UpdateAmbientLight(ml::DrLightObjAmbient* InLightObj, const ml::bin::DrEnvLight* InBinLight, float InIntensity);
	void UpdateDirectionalLight(ml::DrLightObjDirectional* InLightObj, const ml::bin::DrEnvLight* InBinLight, float InIntensity);
	void UpdatePointLight(ml::DrLightObjPoint* InLightObj, const ml::bin::DrEnvLight* InBinLight, float InIntensity);
	void UpdateSpotLight(ml::DrLightObjSpot* InLightObj, const ml::bin::DrEnvLight* InBinLight, float InIntensity);
	void UpdatePositionPointLight(ml::DrLightObjPoint* InLightObj, const ml::bin::DrEnvLight* InBinLight, const mm::Vec3& InOffsetPos);
	void UpdatePositionSpotLight(ml::DrLightObjSpot* InLightObj, const ml::bin::DrEnvLight* InBinLight, const mm::Vec3& InOffsetPos);
	void UpdateFog(ml::DrFogObj* InFogObj, const ml::bin::DrEnvFog* InBinFog);
	float EvalHermite(const ml::bin::DrEnvAnimChannel* InBinChannel, float InTime);

private:
	const void* BinBase = nullptr;
	const ml::bin::DrEnvAnimData* BinData = nullptr;
	const ml::bin::DrEnvAnim* BinAnimations = nullptr;
	const ml::bin::DrEnvAnimChannel* BinChannels = nullptr;
	const ml::bin::DrEnvAnimKeyFrame* BinKeyFrames = nullptr;
	const float* BinConstants = nullptr;
	float* AnimationTimes = nullptr;
	uint32 AnimationCount = 0;
};

MM_NAMESPACE_END()
