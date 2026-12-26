#include "DrFogManager.h"

#include "DrCalcManager.h"
#include "DrCalcViewManager.h"
#include "DrFogObj.h"
#include "DrLightManager.h"
#include "DrManager.h"
#include "DrPixelManager.h"

ml::DrFogManager::DrFogManager(ml::DrManager* InDrawManager)
{
	DrawManager = InDrawManager;
}

ml::DrFogManager::~DrFogManager()
{
}

void ml::DrFogManager::BeginUpdateView()
{
	bFogEnable = false;

	Color = mm::Col3::Black;
	HorizonColor = mm::Col3::Black;
	SunColor = mm::Col3::Black;
	SkyIntensity = 1.0f;
	HorizonFalloff = 1.0f;
	SunFalloff = 1.0f;
	Near = 10000.0f;
	Far = 1000000.0f;
	Falloff = 1.0f;
	Density = 1.0f;
	GodRayFalloff = 1.0f;
	GodRayStrength = 0.0f;
	GodRayColor = mm::Col3::Black;
	UpViewDir = mm::Vec3::UnitY;
	SunViewDir = mm::Vec3::UnitY;
}

void ml::DrFogManager::EndUpdateView()
{
	float Gamma = DrawManager->GetPixelManager().GetGamma();

	GodRayColor = SunColor * mm::Col3(GodRayStrength);
	Color = mm::Col3::Pow(Color, Gamma);
	HorizonColor = mm::Col3::Pow(HorizonColor, Gamma);
	SunColor = mm::Col3::Pow(SunColor, Gamma);

	const ml::DrCalcViewManager& ViewManager = DrawManager->GetCalcManager().GetViewManager();

	UpViewDir = mm::Vec3::Normalize(mm::Mat44::TransformDir(ViewManager.GetViewMatrix(), mm::Vec3::UnitY));
	SunViewDir = mm::Mat44::TransformDir(ViewManager.GetViewMatrix(), -DrawManager->GetLightManager().GetSunDirection());

	ml::DrDrawWorkInfo& WorkInfo = DrawManager->GetWorkInfo();

	WorkInfo.FogColor = Color;
	WorkInfo.FogHorizonColor = HorizonColor;
	WorkInfo.FogSunColor = SunColor;
	WorkInfo.FogSkyIntensity = SkyIntensity;
	WorkInfo.FogHorizonFalloff = HorizonFalloff;
	WorkInfo.FogSunFalloff = SunFalloff;
	WorkInfo.FogNear = Near;
	WorkInfo.FogFar = Far;
	WorkInfo.FogFalloff = Falloff;
	WorkInfo.FogDensity = Density;
	WorkInfo.FogUpViewDir = UpViewDir;
	WorkInfo.FogSunViewDir = SunViewDir;
	WorkInfo.GodRayColor = GodRayColor;
	WorkInfo.GodRayFalloff = GodRayFalloff;
}

void ml::DrFogManager::SetFog(ml::DrFogObj* InFogObj)
{
	Color = InFogObj->GetColor();
	HorizonColor = InFogObj->GetHorizonColor();
	SunColor = InFogObj->GetSunColor();
	SkyIntensity = InFogObj->GetSkyIntensity();
	HorizonFalloff = InFogObj->GetHorizonFalloff();
	SunFalloff = InFogObj->GetSunFalloff();
	Near = InFogObj->GetNear();
	Far = InFogObj->GetFar();
	Falloff = InFogObj->GetFalloff();
	Density = InFogObj->GetDensity();
	GodRayFalloff = InFogObj->GetGodRayFalloff();
	GodRayStrength = InFogObj->GetGodRayStrength();

	bFogEnable = true;
}

bool ml::DrFogManager::IsFogEnable() const
{
	return bFogEnable;
}

bool ml::DrFogManager::IsGodRayEnable() const
{
	return bFogEnable and (GodRayColor.R > 0.0f or GodRayColor.G > 0.0f or GodRayColor.B > 0.0f);
}

mm::Col3 ml::DrFogManager::GetColor() const
{
	return Color;
}

mm::Col3 ml::DrFogManager::GetHorizonColor() const
{
	return HorizonColor;
}

mm::Col3 ml::DrFogManager::GetSunColor() const
{
	return SunColor;
}

float ml::DrFogManager::GetSkyIntensity() const
{
	return SkyIntensity;
}

float ml::DrFogManager::GetHorizonFalloff() const
{
	return HorizonFalloff;
}

float ml::DrFogManager::GetSunFalloff() const
{
	return SunFalloff;
}

float ml::DrFogManager::GetStart() const
{
	return Near;
}

float ml::DrFogManager::GetRangeRcp() const
{
	return 1.0f / (Far - Near);
}

float ml::DrFogManager::GetFalloff() const
{
	return Falloff;
}

float ml::DrFogManager::GetDensity() const
{
	return Density;
}

float ml::DrFogManager::GetGodRayFalloff() const
{
	return GodRayFalloff;
}

float ml::DrFogManager::GetGodRayStrength() const
{
	return GodRayStrength;
}

mm::Col3 ml::DrFogManager::GetGodRayColor() const
{
	return GodRayColor;
}

mm::Vec3 ml::DrFogManager::GetUpViewDir() const
{
	return UpViewDir;
}

mm::Vec3 ml::DrFogManager::GetSunViewDir() const
{
	return SunViewDir;
}
