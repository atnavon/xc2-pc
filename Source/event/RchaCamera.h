#pragma once

#include "event.h"

#include "RchaNode.h"

MM_NAMESPACE(event)

enum RchaCameraTrack : uint32
{
	RchaCameraTrack_TranslateX,
	RchaCameraTrack_TranslateY,
	RchaCameraTrack_TranslateZ,
	RchaCameraTrack_RotateX,
	RchaCameraTrack_RotateY,
	RchaCameraTrack_RotateZ,
	RchaCameraTrack_RotateOrder,
	RchaCameraTrack_Near,
	RchaCameraTrack_Far,
	RchaCameraTrack_Fov,
	RchaCameraTrack_DepthOfField,
	RchaCameraTrack_DepthOfFieldDistance,
	RchaCameraTrack_DepthOfFieldRange,
	RchaCameraTrack_DepthOfFieldPixel,
	RchaCameraTrack_DepthOfFieldLens,
	RchaCameraTrack_DepthOfFieldStrength,
	RchaCameraTrack_DepthOfFieldBlend,
	RchaCameraTrack_DepthOfFieldPixelLv,
	RchaCameraTrack_DepthOfFieldHlv,
	RchaCameraTrack_MotionBlur,
	RchaCameraTrack_MotionBlurStrength,
	RchaCameraTrack_MotionBlurThreshold,
	RchaCameraTrack_ShadowMap,
	RchaCameraTrack_Clock,
	RchaCameraTrack_ClockHour,
	RchaCameraTrack_Weather,
	RchaCameraTrack_WeatherType,
	RchaCameraTrack_WeatherFade,
	RchaCameraTrack_CameraLight,
	RchaCameraTrack_NearFar,
	RchaCameraTrack_COUNT,
};

class RchaCamera : public event::RchaNode
{
public:
	RchaCamera();
	virtual ~RchaCamera() override;
	virtual bool Initialize(const void* InBinData) override;
	float GetValue(event::RchaCameraTrack InTrack, float InFrame, float InDefaultValue, event::RchaNodeSampleFlags InFlags = event::RchaNodeSampleFlag_None) const;
	int32 GetValueInt(event::RchaCameraTrack InTrack, float InFrame, int32 InDefaultValue, event::RchaNodeSampleFlags InFlags = event::RchaNodeSampleFlag_None) const;
	bool GetValueBool(event::RchaCameraTrack InTrack, float InFrame, bool bInDefaultValue, event::RchaNodeSampleFlags InFlags = event::RchaNodeSampleFlag_None) const;
	mm::Vec3 GetPosition(float InFrame) const;
	mm::Vec3 GetRotation(float InFrame) const;
	mm::Mat44 GetRotationMatrix(float InFrame) const;
	uint32 GetRotationOrder(float InFrame) const;
	float GetFov(float InFrame) const;
	bool IsEnableDepthOfField(float InFrame) const;
	float GetDepthOfFieldDistance(float InFrame) const;
	float GetDepthOfFieldRange(float InFrame) const;
	float GetDepthOfFieldPixelRatio(float InFrame) const;
	float GetDepthOfFieldAperture(float InFrame) const;
	float GetDepthOfFieldStrength(float InFrame) const;
	float GetDepthOfFieldBlend(float InFrame) const;
	int32 GetDepthOfFieldScaleLevel(float InFrame) const;
	bool IsDepthOfFieldHighQuality(float InFrame) const;
	bool IsEnableMotionBlur(float InFrame) const;
	float GetMotionBlurStrength(float InFrame) const;
	float GetMotionBlurThreshold(float InFrame) const;
	bool IsEnableTime(float InFrame) const;
	float GetTime(float InFrame) const;
	bool IsEnableWeather(float InFrame) const;
	uint32 GetWeatherIndex(float InFrame) const;
	uint32 GetWeatherFadeDuration(float InFrame) const;
	uint32 GetNearFarId(float InFrame) const;

private:
	uint32 TrackIndices[event::RchaCameraTrack_COUNT];
	bool bAnyTracks = false;
};

MM_NAMESPACE_END()
