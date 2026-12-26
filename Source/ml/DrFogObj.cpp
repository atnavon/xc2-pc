#include "DrFogObj.h"

void ml::DrFogObj::SetColor(const mm::Col3& InColor)
{
	Color = InColor;
}

void ml::DrFogObj::SetHorizonColor(const mm::Col3& InColor)
{
	HorizonColor = InColor;
}

void ml::DrFogObj::SetSunColor(const mm::Col3& InColor)
{
	SunColor = InColor;
}

void ml::DrFogObj::SetSkyIntensity(float InIntensity)
{
	SkyIntensity = InIntensity;
}

void ml::DrFogObj::SetHorizonFalloff(float InFalloff)
{
	HorizonFalloff = InFalloff;
}

void ml::DrFogObj::SetSunFalloff(float InFalloff)
{
	SunFalloff = InFalloff;
}

void ml::DrFogObj::SetNear(float InNear)
{
	Near = InNear;
}

void ml::DrFogObj::SetFar(float InFar)
{
	Far = InFar;
}

void ml::DrFogObj::SetFalloff(float InFalloff)
{
	Falloff = InFalloff;
}

void ml::DrFogObj::SetDensity(float InDensity)
{
	Density = InDensity;
}

void ml::DrFogObj::SetGodRayFalloff(float InFalloff)
{
	GodRayFalloff = InFalloff;
}

void ml::DrFogObj::SetGodRayStrength(float InStrength)
{
	GodRayStrength = InStrength;
}

mm::Col3 ml::DrFogObj::GetColor() const
{
	return Color;
}

mm::Col3 ml::DrFogObj::GetHorizonColor() const
{
	return HorizonColor;
}

mm::Col3 ml::DrFogObj::GetSunColor() const
{
	return SunColor;
}

float ml::DrFogObj::GetSkyIntensity()
{
	return SkyIntensity;
}

float ml::DrFogObj::GetHorizonFalloff()
{
	return HorizonFalloff;
}

float ml::DrFogObj::GetSunFalloff() const
{
	return SunFalloff;
}

float ml::DrFogObj::GetNear() const
{
	return Near;
}

float ml::DrFogObj::GetFar() const
{
	return Far;
}

float ml::DrFogObj::GetFalloff() const
{
	return Falloff;
}

float ml::DrFogObj::GetDensity() const
{
	return Density;
}

float ml::DrFogObj::GetGodRayFalloff() const
{
	return GodRayFalloff;
}

float ml::DrFogObj::GetGodRayStrength() const
{
	return GodRayStrength;
}
