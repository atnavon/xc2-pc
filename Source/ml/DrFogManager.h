#pragma once

#include "ml.h"

MM_NAMESPACE(ml)

class DrFogManager : public mm::NoCopy
{
public:
	explicit DrFogManager(ml::DrManager* InDrawManager);
	~DrFogManager();
	void BeginUpdateView();
	void EndUpdateView();
	void SetFog(ml::DrFogObj* InFogObj);
	bool IsFogEnable() const;
	bool IsGodRayEnable() const;
	mm::Col3 GetColor() const;
	mm::Col3 GetHorizonColor() const;
	mm::Col3 GetSunColor() const;
	float GetSkyIntensity() const;
	float GetHorizonFalloff() const;
	float GetSunFalloff() const;
	float GetStart() const;
	float GetRangeRcp() const;
	float GetFalloff() const;
	float GetDensity() const;
	float GetGodRayFalloff() const;
	float GetGodRayStrength() const;
	mm::Col3 GetGodRayColor() const;
	mm::Vec3 GetUpViewDir() const;
	mm::Vec3 GetSunViewDir() const;

private:
	ml::DrManager* DrawManager = nullptr;
	bool bFogEnable = false;
	mm::Col3 Color = mm::Col3::Gray;
	mm::Col3 HorizonColor = mm::Col3::Black;
	mm::Col3 SunColor = mm::Col3::Black;
	float SkyIntensity = 1.0f;
	float HorizonFalloff = 1.0f;
	float SunFalloff = 1.0f;
	float Near = 0.1f;
	float Far = 10000.0f;
	float Falloff = 1.0f;
	float Density = 1.0f;
	float GodRayFalloff = 1.0f;
	float GodRayStrength = 0.0f;
	mm::Col3 GodRayColor = mm::Col3::Black;
	mm::Vec3 UpViewDir = mm::Vec3::Zero;
	mm::Vec3 SunViewDir = mm::Vec3::Zero;
};

MM_NAMESPACE_END()
