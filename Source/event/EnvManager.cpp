#include "EnvManager.h"

#include "Manager.h"

#include "fw/EffectManager.h"

#include "gf/GfFieldGimmick.h"
#include "gf/GfFieldTime.h"
#include "gf/GfGameEvent.h"
#include "gf/GfInfo.h"

#include "ml/Scene.h"
#include "ml/SceneAccSystem.h"

event::EnvManager::EnvManager()
{
}

event::EnvManager::~EnvManager()
{
}

void event::EnvManager::IManager_OnMessage(event::MessageType InType)
{
	switch (InType)
	{
		case event::MessageType_Login:
		{
			Login();

			break;
		}
		case event::MessageType_InitLast:
		case event::MessageType_ClearFirst:
		{
			Clear();

			break;
		}
		case event::MessageType_Update:
		{
			Update();

			break;
		}
	}
}

void event::EnvManager::Login()
{
	TransferField.Clear();
	TransferField.Save();
}

void event::EnvManager::Clear()
{
	ClearWeatherType();
	SetAutoResetScene(false);
	EndGimmickPopWait();
	SetClockStop(false);
	SetCloudSea(event::EnvCloudSeaType_Default);
	SetColorFilter(event::EnvColorFilterType_None, NO_INDEX, NO_INDEX, 0.0f);
	StopVignette();
	SetMotionBlurDisable(false);
	SetTonemap(false, 0.0f);

	ClockHour = -1;
	ClockMinute = -1;
	CloudSeaType = event::EnvCloudSeaType_Default;
	ColorFilterType = event::EnvColorFilterType_None;
	ColorFilterNearId = NO_INDEX;
	ColorFilterFarId = NO_INDEX;
	ColorFilterDuration = 0.0f;
	ColorFilterElapsed = 0.0f;
	VignetteEffectHandle = fw::EffectHandle();
}

void event::EnvManager::Update()
{
	UpdateColorFilter();
	UpdateMotionBlur();
	UpdateTonemap();
}

void event::EnvManager::SetClock(float InClock)
{
	int32 Integral;
	float Fractional;

	mm::Math::Modf(InClock, Integral, Fractional);

	int32 Hour = Integral % 24;
	int32 Minute = mm::Math::Trunc(Fractional * 60.0f);

	if (ClockHour == Hour and ClockMinute == Minute)
	{
		return;
	}

	GfFieldTime::SetTime(Hour, Minute);

	ClockHour = Hour;
	ClockMinute = Minute;
}

void event::EnvManager::SetClock(const char* InClock)
{
	uint32 Length = mm::String::Length(InClock);
	int32 HourHigh = 0;
	int32 HourLow = 0;
	int32 MinuteHigh = 0;
	int32 MinuteLow = 0;

	if (Length > 0)
	{
		HourHigh = 10 * (InClock[0] - '0');
	}

	if (Length > 1)
	{
		HourLow = InClock[1] - '0';
	}

	if (Length > 2)
	{
		MinuteHigh = 10 * (InClock[2] - '0');
	}

	if (Length > 3)
	{
		MinuteLow = InClock[3] - '0';
	}

	int32 Hour = (HourLow + HourHigh) % 24;
	int32 Minute = (MinuteLow + MinuteHigh) % 60;

	if (ClockHour == Hour and ClockMinute == Minute)
	{
		return;
	}

	GfFieldTime::SetTime(Hour, Minute);

	ClockHour = Hour;
	ClockMinute = Minute;
}

void event::EnvManager::SetClockStop(bool bInClockStop)
{
	bool bClockStop = Flags.Test(event::EnvManagerFlag_ClockStop);

	if (bClockStop == bInClockStop)
	{
		return;
	}

	GfFieldTime::SetTimeStop(bInClockStop);

	if (bInClockStop)
	{
		Flags.Set(event::EnvManagerFlag_ClockStop);
	}
	else
	{
		Flags.Clear(event::EnvManagerFlag_ClockStop);
	}
}

void event::EnvManager::SetWeatherPreset(GfWeatherPreset InPreset, float InFadeDuration)
{
	GfGameEvent::SetMapWeather(InPreset);

	ml::SceneAccSystem SystemAcc(event::Manager::Get().GetScene()->GetRenderer(), 0);

	SystemAcc.SetWeatherFadeDuration(InFadeDuration);
}

void event::EnvManager::SetWeatherType(GfWeatherType InType)
{
	GfGameEvent::SetWeatherType(InType);

	Flags.Set(event::EnvManagerFlag_WeatherType);
}

void event::EnvManager::ClearWeatherType()
{
	GfGameEvent::ResetWeatherType();

	Flags.Clear(event::EnvManagerFlag_WeatherType);
}

void event::EnvManager::StartGimmickPopWait()
{
	GfFieldGimmick::StartGmkPopWait();

	Flags.Set(event::EnvManagerFlag_GimmickPopWait);
}

void event::EnvManager::EndGimmickPopWait()
{
	if (Flags.Test(event::EnvManagerFlag_GimmickPopWait))
	{
		GfFieldGimmick::EndGmkPopWait();

		Flags.Clear(event::EnvManagerFlag_GimmickPopWait);
	}
}

void event::EnvManager::SetAutoResetScene(bool bInEnable)
{
	ml::SceneAccSystem SystemAcc(event::Manager::Get().GetScene()->GetRenderer(), 0);

	SystemAcc.SetAutoResetScene(bInEnable);

	if (bInEnable)
	{
		Flags.Set(event::EnvManagerFlag_AutoResetScene);
	}
	else
	{
		Flags.Clear(event::EnvManagerFlag_AutoResetScene);
	}
}

void event::EnvManager::ResetScene()
{
	ml::SceneAccSystem SystemAcc(event::Manager::Get().GetScene()->GetRenderer(), 0);

	SystemAcc.ResetScene();
}

void event::EnvManager::SetTonemap(bool bInEnable, float InStrength)
{
	if (not Flags.Set(event::EnvManagerFlag_Tonemap, bInEnable))
	{
		return;
	}

	TonemapStrength = InStrength;

	if (bInEnable)
	{
		ml::SceneAccSystem SystemAcc(event::Manager::Get().GetScene()->GetRenderer(), 0);

		SystemAcc.SetTonemapOverride(TonemapStrength);
	}
}

void event::EnvManager::UpdateTonemap()
{
	if (Flags.Test(event::EnvManagerFlag_Tonemap))
	{
		ml::SceneAccSystem SystemAcc(event::Manager::Get().GetScene()->GetRenderer(), 0);

		SystemAcc.SetTonemapOverride(TonemapStrength);
	}
}

void event::EnvManager::SetMotionBlurDisable(bool bInDisable)
{
	if (not Flags.Set(event::EnvManagerFlag_MotionBlurDisable, bInDisable))
	{
		return;
	}

	ml::SceneAccSystem SystemAcc(event::Manager::Get().GetScene()->GetRenderer(), 0);

	SystemAcc.SetMotionBlurOverride(true);
	SystemAcc.SetMotionBlurEnable(not bInDisable);
}

void event::EnvManager::UpdateMotionBlur()
{
	if (Flags.Test(event::EnvManagerFlag_MotionBlurDisable))
	{
		ml::SceneAccSystem SystemAcc(event::Manager::Get().GetScene()->GetRenderer(), 0);

		SystemAcc.SetMotionBlurOverride(true);
		SystemAcc.SetMotionBlurEnable(false);
	}
}

void event::EnvManager::SetCloudSea(event::EnvCloudSeaType InType)
{
	if (CloudSeaType == InType)
	{
		return;
	}

	switch (InType)
	{
		case event::EnvCloudSeaType_Default:
		{
			GfGameEvent::SetCloudSea(false, GfCloudSeaType_Low);

			break;
		}
		case event::EnvCloudSeaType_High:
		{
			GfGameEvent::SetCloudSea(true, GfCloudSeaType_High);

			break;
		}
		case event::EnvCloudSeaType_Low:
		{
			GfGameEvent::SetCloudSea(true, GfCloudSeaType_Low);

			break;
		}
	}

	CloudSeaType = InType;
}

void event::EnvManager::SetColorFilter(event::EnvColorFilterType InType, uint32 InNearId, uint32 InFarId, float InDuration)
{
	if (InType == event::EnvColorFilterType_None)
	{
		if (ColorFilterType != event::EnvColorFilterType_None)
		{
			GfGameEvent::SetColorFilter(false, NO_INDEX, NO_INDEX, ml::FrameToTime(InDuration));

			ColorFilterType = InType;
			ColorFilterDuration = InDuration;

			StopVignette();
		}
	}
	else if (InType == event::EnvColorFilterType_FadeIn)
	{
		if (ColorFilterType != event::EnvColorFilterType_FadeIn
			or ColorFilterNearId != InNearId
			or ColorFilterFarId != InFarId
			or ColorFilterDuration != InDuration)
		{
			GfGameEvent::SetColorFilter(true, InNearId, InFarId, ml::FrameToTime(InDuration));

			ColorFilterType = InType;
			ColorFilterNearId = InNearId;
			ColorFilterFarId = InFarId;
			ColorFilterDuration = InDuration;

			PlayVignette(InNearId, InFarId);
		}
	}
	else if (InType == event::EnvColorFilterType_FadeOut)
	{
		if (ColorFilterType == event::EnvColorFilterType_FadeIn)
		{
			GfGameEvent::SetColorFilter(true, NO_INDEX, NO_INDEX, ml::FrameToTime(InDuration));

			ColorFilterType = InType;
			ColorFilterDuration = InDuration;
			ColorFilterElapsed = 0.0f;

			StopVignette();
		}
		else
		{
			ColorFilterDuration = InDuration;
		}
	}
}

void event::EnvManager::UpdateColorFilter()
{
	if (ColorFilterType == event::EnvColorFilterType_FadeOut)
	{
		ColorFilterElapsed += ml::TimeToFrame(GfInfo::GetFrameTime());

		if (ColorFilterElapsed >= ColorFilterDuration)
		{
			SetColorFilter(event::EnvColorFilterType_None, NO_INDEX, NO_INDEX, 0.0f);
		}
	}
}

void event::EnvManager::PlayVignette(int32 InNearId, int32 InFarId)
{
	StopVignette();

	const char* EffectName = nullptr;

	if (InNearId == 5000 or InFarId == 5000)
	{
		EffectName = "cmn_205_000";
	}
	else if (InNearId == 5001 or InFarId == 5001)
	{
		EffectName = "cmn_205_001";
	}

	if (not EffectName)
	{
		return;
	}

	fw::EffectManager& EffectManager = fw::EffectManager::Get();

	VignetteEffectHandle = EffectManager.Create(EffectName);

	if (VignetteEffectHandle)
	{
		EffectManager.SetViewIndex(VignetteEffectHandle, 0);
		EffectManager.SetSpeed(VignetteEffectHandle, 1.0f);
	}
}

void event::EnvManager::StopVignette()
{
	if (VignetteEffectHandle)
	{
		fw::EffectManager::Get().Dead(VignetteEffectHandle);

		VignetteEffectHandle = fw::EffectHandle();
	}
}

void event::EnvManager::SaveTransferEnvironment(uint32 InEventId)
{
	TransferEvent.Save(InEventId);
}

bool event::EnvManager::HasTransferEnvironment(uint32 InEventId) const
{
	return TransferEvent.Has(InEventId);
}

void event::EnvManager::LoadTransferEnvironment(uint32 InEventId)
{
	TransferEvent.Load(InEventId);
}

void event::EnvManager::LoadFieldEnvironment()
{
	TransferField.Load();
}

bool event::EnvManager::IsGimmickPopWaiting() const
{
	if (not Flags.Test(event::EnvManagerFlag_GimmickPopWait))
	{
		return false;
	}

	return GfFieldGimmick::IsGmkPopWaiting();
}
