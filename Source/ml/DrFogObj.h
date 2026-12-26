#pragma once

#include "ml.h"

MM_NAMESPACE(ml)

class DrFogObj : public mm::NoCopy
{
public:
	void SetColor(const mm::Col3& InColor);
	void SetHorizonColor(const mm::Col3& InColor);
	void SetSunColor(const mm::Col3& InColor);
	void SetSkyIntensity(float InIntensity);
	void SetHorizonFalloff(float InFalloff);
	void SetSunFalloff(float InFalloff);
	void SetNear(float InNear);
	void SetFar(float InFar);
	void SetFalloff(float InFalloff);
	void SetDensity(float InDensity);
	void SetGodRayFalloff(float InFalloff);
	void SetGodRayStrength(float InStrength);
	mm::Col3 GetColor() const;
	mm::Col3 GetHorizonColor() const;
	mm::Col3 GetSunColor() const;
	float GetSkyIntensity();
	float GetHorizonFalloff();
	float GetSunFalloff() const;
	float GetNear() const;
	float GetFar() const;
	float GetFalloff() const;
	float GetDensity() const;
	float GetGodRayFalloff() const;
	float GetGodRayStrength() const;

private:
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
};

MM_NAMESPACE_END()
