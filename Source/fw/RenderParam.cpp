#include "RenderParam.h"

#include "Framework.h"

#include "idcoli/Manager.h"

#include "ml/DeviceGraphics.h"
#include "ml/Scene.h"
#include "ml/SceneAccEnvVolume.h"
#include "ml/SceneAccSystem.h"

void fw::RenderParam::ResetScene(uint8 InViewIndex)
{
	ml::SceneAccSystem SystemAcc(fw::Framework::Get().GetScene()->GetRenderer(), InViewIndex);

	SystemAcc.ResetScene();
}

void fw::RenderParam::SetGlobalWindPower(const mm::Vec3& InPower, uint8 InViewIndex)
{
	ml::SceneAccSystem SystemAcc(fw::Framework::Get().GetScene()->GetRenderer(), InViewIndex);

	SystemAcc.SetGlobalWindPower(InPower);
}

void fw::RenderParam::SetTime(uint32 InHour, uint32 InMinute, uint8 InViewIndex)
{
	ml::SceneAccSystem SystemAcc(fw::Framework::Get().GetScene()->GetRenderer(), InViewIndex);

	SystemAcc.SetDayTime((InHour * 60 + InMinute) / 1440.0f);
}

void fw::RenderParam::SetWeather(uint32 InIndex, float InFadeDuration, uint8 InViewIndex)
{
	ml::SceneAccSystem SystemAcc(fw::Framework::Get().GetScene()->GetRenderer(), InViewIndex);

	SystemAcc.SetWeather(InIndex);
	SystemAcc.SetWeatherFadeDuration(ml::TimeToFrame(InFadeDuration));
}

void fw::RenderParam::SetCloudSea(uint32 InIndex, uint8 InViewIndex)
{
	ml::SceneAccSystem SystemAcc(fw::Framework::Get().GetScene()->GetRenderer(), InViewIndex);

	SystemAcc.SetCloudPreset(InIndex);

	idcoli::Manager::Get().SetSubTreeConditionId(InIndex);
}

void fw::RenderParam::SetMotionBlur(bool bInEnable, uint8 InViewIndex)
{
	ml::SceneAccSystem SystemAcc(fw::Framework::Get().GetScene()->GetRenderer(), InViewIndex);

	SystemAcc.SetMotionBlurDefault(bInEnable);
}

void fw::RenderParam::SetColorFilter(uint32 InNearId, uint32 InFarId, float InDuration, uint8 InViewIndex)
{
	ml::SceneAccSystem SystemAcc(fw::Framework::Get().GetScene()->GetRenderer(), InViewIndex);

	SystemAcc.SetColorFilterOverride(true);
	SystemAcc.SetColorFilterNear(InNearId);
	SystemAcc.SetColorFilterFar(InFarId);
	SystemAcc.SetColorFilterDuration(InDuration * ml::FRAME_RATE);
}

void fw::RenderParam::EndWeatherFade(uint8 InViewIndex)
{
	ml::SceneAccSystem SystemAcc(fw::Framework::Get().GetScene()->GetRenderer(), InViewIndex);

	SystemAcc.EndWeatherFade();
}

bool fw::RenderParam::IsSeamMapRead()
{
	ml::SceneAccSystem SystemAcc(fw::Framework::Get().GetScene()->GetRenderer(), 0);

	return SystemAcc.IsSeamRead();
}

bool fw::RenderParam::IsShadowCacheRender()
{
	ml::SceneAccSystem SystemAcc(fw::Framework::Get().GetScene()->GetRenderer(), 0);

	return SystemAcc.IsShadowCacheRender();
}

bool fw::RenderParam::IsRoom(const mm::Vec3& InPosition, uint8 InViewIndex)
{
	ml::SceneAccEnvVolume EnvVolumeAcc(InViewIndex);

	if (not EnvVolumeAcc.Test(InPosition, 0.5f))
	{
		return false;
	}

	return EnvVolumeAcc.IsRoom();
}

uint32 fw::RenderParam::GetWindIndex(uint8 InViewIndex)
{
	ml::SceneAccEnvVolume EnvVolumeAcc(InViewIndex);

	return EnvVolumeAcc.GetWindId();
}
