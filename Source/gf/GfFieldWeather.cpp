#include "GfFieldWeather.h"

#include "GfBdat_FLD_maplist.h"
#include "GfDataManager.h"
#include "GfDataMap.h"
#include "GfDataUtil.h"
#include "GfEventManager.h"
#include "GfFieldTime.h"
#include "GfFieldWeatherInfo.h"
#include "GfGameCondition.h"
#include "GfGameEnv.h"
#include "GfGameEvent.h"
#include "GfGameManager.h"
#include "GfGameUtilCloudSea.h"
#include "GfManager.h"
#include "GfMapManager.h"
#include "GfObjAcc.h"
#include "GfObjUtil.h"
#include "GfPauseManager.h"
#include "GfSaveData.h"

#include "bdat/Sheet.h"

static constexpr float DEFAULT_WEATHER_DURATION = 10800.0f;

void GfFieldWeather::Update(const fw::UpdateInfo& InUpdateInfo)
{
	UpdateEvent(InUpdateInfo);
	UpdateWeather(InUpdateInfo);
	UpdateCloudSea();
}

void GfFieldWeather::Event_Pause(GfPauseFlags InRemovedFlags, GfPauseFlags InAddedFlags)
{
	if (InAddedFlags & GfPauseFlag_Play)
	{
		for (GfFieldWeatherInfo* WeatherInfo : This->WeatherInfos)
		{
			WeatherInfo->SetPause(true);
		}
	}

	if (InRemovedFlags & GfPauseFlag_Play)
	{
		for (GfFieldWeatherInfo* WeatherInfo : This->WeatherInfos)
		{
			WeatherInfo->SetPause(false);
		}
	}
}

void GfFieldWeather::Event_MapJump(GfEventType InType, const GfMapJumpEventParams& InParams)
{
	This->MapJumpEvents.PushBack(InType);
	This->MapJumpParams = InParams;
}

void GfFieldWeather::UpdateEvent(const fw::UpdateInfo& InUpdateInfo)
{
	for (auto Iter = This->MapJumpEvents.Iter(); Iter; ++Iter)
	{
		switch (*Iter)
		{
			case GfEventType_MapJumpAfterCreate:
			{
				if (GfGameManager::IsGameStarting())
				{
					uint32 MapId = GfGameManager::GetMapId();

					GfWeatherData& WeatherData = GfDataMap::GetWeatherData(MapId);

					if (not WeatherData.Preset)
					{
						WeatherData.Preset = GfWeatherPreset_Default;
					}

					CreateWeather(WeatherData, DEFAULT_FADE_DURATION);
				}

				ApplyMapWeather(This->MapJumpParams.MapId, DEFAULT_FADE_DURATION);
				ChangeCloudSea(This->MapJumpParams.MapId);

				break;
			}
			case GfEventType_MapJumpFadeOut:
			{
				if (This->MapJumpParams.PrevMapId != This->MapJumpParams.MapId)
				{
					if (not GfManager::IsExecModeTheater())
					{
						EndCurrentWeather();
						UpdateWeather(InUpdateInfo);
					}
				}

				ChangeMapWeather(This->MapJumpParams.PrevMapId, This->MapJumpParams.MapId);

				This->bMapReady = true;

				break;
			}
			case GfEventType_MapJumpStart:
			{
				if (GfFieldWeatherInfo* WeatherInfo = GetCurrentWeatherInfo())
				{
					if (not GfGameEvent::IsMapWeatherEnable())
					{
						GfWeatherData& WeatherData = GfDataMap::GetWeatherData(This->MapJumpParams.PrevMapId);

						WeatherData.Type = WeatherInfo->GetType();
						WeatherData.Preset = WeatherInfo->GetPreset();
						WeatherData.Elapsed = WeatherInfo->GetElapsed();
						WeatherData.Duration = WeatherInfo->GetDuration();
					}

					if (WeatherInfo->GetType())
					{
						GfWeatherData& WeatherData = GfDataMap::GetWeatherData(This->MapJumpParams.MapId);

						WeatherData.Type = WeatherInfo->GetType();
						WeatherData.Preset = GfDataMap::GetWeatherPreset(This->MapJumpParams.MapId, WeatherInfo->GetType());
						WeatherData.Elapsed = WeatherInfo->GetElapsed();
						WeatherData.Duration = WeatherInfo->GetDuration();
					}
				}

				This->bMapReady = false;

				break;
			}
		}

		Iter.RemoveCurrent();
	}

	GfWeatherPreset NewTempWeatherPreset = GfGameEnv::GetTempWeatherPreset();
	GfWeatherPreset PrevTempWeatherPreset = This->TempWeatherPreset;

	if (NewTempWeatherPreset)
	{
		This->TempWeatherPreset = NewTempWeatherPreset;

		if (not PrevTempWeatherPreset)
		{
			SaveMapWeather(GfGameManager::GetMapId());
		}

		if (NewTempWeatherPreset != GetCurrentWeatherPreset())
		{
			SetWeatherPreset(NewTempWeatherPreset);
		}
	}
	else if (This->TempWeatherPreset)
	{
		This->TempWeatherPreset = GfWeatherPreset_None;

		ChangeMapWeather(This->MapJumpParams.PrevMapId, This->MapJumpParams.MapId);
	}
}

void GfFieldWeather::UpdateWeather(const fw::UpdateInfo& InUpdateInfo)
{
	if (not This->bMapReady)
	{
		return;
	}

	fw::UpdateInfo WeatherUpdateInfo = InUpdateInfo;

	if (GfPauseManager::IsPause(GfPauseFlag_Play))
	{
		WeatherUpdateInfo = fw::UpdateInfo(InUpdateInfo.ElapsedGameTime, GfGameManager::GetFieldSpeed(InUpdateInfo));
	}

	if (GfFieldWeatherInfo* FadeInWeatherInfo = GetFadeInWeatherInfo())
	{
		FadeInWeatherInfo->UpdateFadeIn(WeatherUpdateInfo);
	}

	if (GfFieldWeatherInfo* FadeOutWeatherInfo = GetFadeOutWeatherInfo())
	{
		if (FadeOutWeatherInfo->UpdateFadeOut(WeatherUpdateInfo))
		{
			DestroyFadeWeatherInfo();
			ApplyWeather(DEFAULT_FADE_DURATION);
		}
	}

	if (GfFieldWeatherInfo* WeatherInfo = GetNoFadeWeatherInfo())
	{
		WeatherInfo->Update(WeatherUpdateInfo, false, GfGameManager::IsBattleChallengeActive());

		uint32 MapId = WeatherInfo->GetMapId();
		GfWeatherPreset Preset = WeatherInfo->GetPreset();
		bool bTimeUp = false;

		if (WeatherInfo->IsTimeUp() and not This->bInfiniteTime)
		{
			ChangeWeather(MapId);

			bTimeUp = true;
		}

		if (not WeatherInfo->IsTimeRangeOk() and not This->bInfiniteTime)
		{
			ChangeWeather(MapId);
		}
		else if (Preset != GfWeatherPreset_Default
			and GfGameCondition::IsCondition(GfDataMap::GetWeatherForceOffCondition(MapId, Preset))
			and not GfGameEvent::IsMapWeatherEnable())
		{
			ChangeWeather(MapId);
		}
		else if (not bTimeUp)
		{
			for (GfWeatherPreset i = GfWeatherPreset_A; i <= GfWeatherPreset_D; ++i)
			{
				if (Preset != i and GfGameCondition::IsCondition(GfDataMap::GetWeatherForceOnCondition(MapId, i)) and not GfGameEvent::IsMapWeatherEnable())
				{
					ChangeWeather(MapId);

					break;
				}
			}
		}

		if (not GfGameManager::IsEvent(false) and GfGameManager::IsControlFree())
		{
			SaveMapWeather(GfGameManager::GetMapId());
		}
	}
}

void GfFieldWeather::UpdateCloudSea()
{
	uint32 MapId = GfGameManager::GetMapId();

	if (MapId and GfGameCondition::IsCondition(FLD_maplist_ebb_ON_cndID(MapId)))
	{
		if (not This->ConditionCloudSeaHandle)
		{
			CreateCloudSeaCondition();

			GfGameUtilCloudSea::SetType(GfCloudSeaType_High);
		}
	}
	else
	{
		if (This->ConditionCloudSeaHandle)
		{
			DestroyCloudSeaCondition();

			GfGameUtilCloudSea::SetType(GfCloudSeaType_Low);
		}

		if (This->DefaultCloudSeaType)
		{
			GfGameEnv::SetCloudSea(This->DefaultCloudSeaHandle, (GfCloudSeaType)(This->DefaultCloudSeaType - 1));

			This->DefaultCloudSeaType = 0;
		}
	}
}

void GfFieldWeather::SetupGame()
{
	for (uint32 i = FLD_maplist->GetFirstRowId(); i <= FLD_maplist->GetLastRowId(); ++i)
	{
		if (not GfDataMap::GetWeatherData(i).MapId)
		{
			GfWeatherData& WeatherData = GfDataMap::GetEmptyWeatherData();

			mm::String::Copy(WeatherData.MapName, mm::CountOf(WeatherData.MapName), FLD_maplist_resource(i));

			WeatherData.MapId = i;
		}
	}

	SetCloudSea(GfDataMap::GetCloudSeaType(GfDataMap::GetMapId(GfDataUtil::GetSkipTravelMapJumpId())));
}

void GfFieldWeather::Clear()
{
	ClearWeatherList();

	GfMapManager::SetEnvWeather(GfWeatherType_None, DEFAULT_FADE_DURATION);

	DestroyCloudSeaCondition();
}

void GfFieldWeather::ClearWeatherList()
{
	for (GfFieldWeatherInfo* WeatherInfo : This->WeatherInfos)
	{
		mm::Delete(GfMem_Program, WeatherInfo);
	}

	This->WeatherInfos.Clear();
}

void GfFieldWeather::SetDispWeather(bool bInEnable)
{
	This->bDispWeather = bInEnable;
}

void GfFieldWeather::SetWeatherPreset(GfWeatherPreset InPreset)
{
	SaveMapWeather(GfGameManager::GetMapId());
	CreateWeather(GfGameManager::GetMapId(), InPreset, DEFAULT_FADE_DURATION);
}

void GfFieldWeather::SetWeatherType(GfWeatherType InType, bool bTimed)
{
	if (InType == GfWeatherType_None)
	{
		This->bInfiniteTime = not bTimed;

		SetWeatherPreset(GfWeatherPreset_Default);
	}

	for (GfWeatherPreset i = GfWeatherPreset_A; i <= GfWeatherPreset_D; ++i)
	{
		if (GfDataMap::GetWeatherType(GfGameManager::GetMapId(), i) == InType)
		{
			This->bInfiniteTime = not bTimed;

			SetWeatherPreset(i);

			break;
		}
	}
}

void GfFieldWeather::SetWeatherTypeForEvent(GfWeatherType InType, const char* InEffectName)
{
	CreateWeatherForce(InType, DEFAULT_FADE_DURATION, InEffectName);
}

void GfFieldWeather::CreateWeather(const GfWeatherData& InData, float InFadeDuration)
{
	if (not InData.Preset)
	{
		return;
	}

	CreateWeather(InData.MapId, InData.Preset, InFadeDuration);

	if (GfFieldWeatherInfo* WeatherInfo = GetCurrentWeatherInfo())
	{
		if (not WeatherInfo->GetPreset() or WeatherInfo->GetPreset() != InData.Preset or WeatherInfo->GetMapId() == InData.MapId)
		{
			WeatherInfo->SetElapsed(InData.Elapsed);

			if (InData.Duration > 0.0f)
			{
				WeatherInfo->SetDuration(InData.Duration);
			}
		}

		if (mm::String::IsEmpty(WeatherInfo->GetMapName()))
		{
			WeatherInfo->SetMapName(InData.MapName);
		}

		WeatherInfo->UpdateFadeAlpha();
	}
}

void GfFieldWeather::CreateWeather(uint32 InMapId, GfWeatherPreset InPreset, float InFadeDuration)
{
	if (not InMapId)
	{
		return;
	}

	GfWeatherType PrevWeatherType = GetCurrentWeatherType();
	GfWeatherType WeatherType = GfWeatherType_None;

	if (InPreset != GfWeatherPreset_Default)
	{
		WeatherType = GfDataMap::GetWeatherType(InMapId, InPreset);
	}

	if (WeatherType == PrevWeatherType)
	{
		if (GetCurrentWeatherMapId() == InMapId and not IsCurrentWeatherEnd())
		{
			return;
		}
	}

	float Duration = CalcWeatherDuration(InMapId, InPreset);

	DestroyFadeWeatherInfo();

	if (GfFieldWeatherInfo* WeatherInfo = GetSingleWeatherInfo())
	{
		if (WeatherInfo->GetType() == WeatherType and WeatherInfo->GetMapId() == InMapId)
		{
			WeatherInfo->Reset(0.001f, Duration, InFadeDuration);

			return;
		}
	}

	GfFieldWeatherInfo* WeatherInfo = mm::New<GfFieldWeatherInfo>(MM_TAG_ALLOC(GfMem_Program), WeatherType, InMapId, InPreset, 0.001f, Duration, InFadeDuration);

	This->WeatherInfos.Add(WeatherInfo);

	if (GfFieldWeatherInfo* FadeOutWeatherInfo = GetFadeOutWeatherInfo())
	{
		FadeOutWeatherInfo->FadeOut(InFadeDuration);
	}

	ApplyMapWeather(InMapId, InFadeDuration);

	if (GetCurrentWeatherType() != PrevWeatherType)
	{
		GfEventManager::CallWeatherChange(GetCurrentWeatherType(), PrevWeatherType);
	}
}

void GfFieldWeather::CreateWeatherForce(GfWeatherType InType, float InFadeDuration, const char* InEffectName)
{
	GfWeatherType PrevWeatherType = GetCurrentWeatherType();

	if (not InEffectName)
	{
		if (InType == PrevWeatherType)
		{
			return;
		}
	}

	DestroyFadeWeatherInfo();

	if (not InEffectName)
	{
		if (GfFieldWeatherInfo* CurrentWeatherInfo = GetSingleWeatherInfo())
		{
			if (CurrentWeatherInfo->GetType() == InType)
			{
				CurrentWeatherInfo->Reset(0.001f, 0.001f, InFadeDuration);

				return;
			}
		}
	}

	uint32 MapId = GfGameManager::GetMapId();

	if (not MapId)
	{
		return;
	}

	GfWeatherPreset WeatherPreset = GfDataMap::GetWeatherPreset(MapId, InType);
	GfFieldWeatherInfo* WeatherInfo = mm::New<GfFieldWeatherInfo>(MM_TAG_ALLOC(GfMem_Program), InType, MapId, WeatherPreset, 0.001f, DEFAULT_WEATHER_DURATION, InFadeDuration);

	WeatherInfo->SetForceEffect(InEffectName);

	This->WeatherInfos.Add(WeatherInfo);

	if (GfFieldWeatherInfo* FadeOutWeatherInfo = GetFadeOutWeatherInfo())
	{
		FadeOutWeatherInfo->FadeOut(InFadeDuration);
	}

	ApplyWeather(InFadeDuration);

	if (GetCurrentWeatherType() != PrevWeatherType)
	{
		GfEventManager::CallWeatherChange(GetCurrentWeatherType(), PrevWeatherType);
	}
}

void GfFieldWeather::ChangeMapWeather(uint32 InPrevMapId, uint32 InMapId)
{
	if (GfGameManager::IsGameStarting())
	{
		return;
	}

	SetupGame();
	ChangeWeather(InMapId);
	ChangeCloudSea(InMapId);

	if (InMapId != InPrevMapId)
	{
		if (not GfManager::IsExecModeTheater())
		{
			EndCurrentWeather();
		}
	}
}

void GfFieldWeather::ChangeWeather(uint32 InMapId)
{
	ChangeWeather(GfDataMap::GetWeatherData(InMapId));
}

void GfFieldWeather::ChangeWeather(const GfWeatherData& InWeatherData)
{
	This->bInfiniteTime = false;

	uint32 MapId = InWeatherData.MapId;

	if (not MapId)
	{
		return;
	}

	for (GfWeatherPreset i = GfWeatherPreset_D; i >= GfWeatherPreset_A; --i)
	{
		if (GfGameCondition::IsCondition(GfDataMap::GetWeatherForceOnCondition(MapId, i)) and not GfGameEvent::IsMapWeatherEnable())
		{
			CreateWeather(MapId, i, DEFAULT_FADE_DURATION);

			return;
		}
	}

	bool bForceOff = false;

	for (GfWeatherPreset i = GfWeatherPreset_D; i >= GfWeatherPreset_A; --i)
	{
		if (GfGameCondition::IsCondition(GfDataMap::GetWeatherForceOffCondition(MapId, i)) and not GfGameEvent::IsMapWeatherEnable())
		{
			if (i == GetCurrentWeatherPreset())
			{
				bForceOff = true;

				break;
			}
		}
	}

	if (not bForceOff)
	{
		if (GfFieldWeatherInfo* WeatherInfo = GetNoFadeWeatherInfo())
		{
			if (InWeatherData.Type and InWeatherData.Type == WeatherInfo->GetType())
			{
				if (not IsCurrentWeatherEnd())
				{
					if (WeatherInfo->GetPreset() == GfWeatherPreset_None
						or WeatherInfo->GetPreset() != InWeatherData.Preset
						or WeatherInfo->GetMapId() == InWeatherData.MapId)
					{
						WeatherInfo->SetElapsed(InWeatherData.Elapsed);

						if (InWeatherData.Duration > 0.0f)
						{
							WeatherInfo->SetDuration(InWeatherData.Duration);
						}

						if (mm::String::IsEmpty(WeatherInfo->GetMapName()))
						{
							WeatherInfo->SetMapName(InWeatherData.MapName);
						}

						WeatherInfo->UpdateFadeAlpha();

						return;
					}
				}
			}
		}
	}

	if ((not IsCurrentWeatherEnd() and not bForceOff and InWeatherData.Preset != GfWeatherPreset_None)
		or GfGameManager::IsBattleChallengeActive())
	{
		GfWeatherData WeatherData = InWeatherData;

		if (GfGameManager::IsBattleChallengeActive()
			and WeatherData.Type == GfWeatherType_None
			and WeatherData.Preset == GfWeatherPreset_None)
		{
			WeatherData.Preset = GfWeatherPreset_Default;
		}

		CreateWeather(WeatherData, DEFAULT_FADE_DURATION);

		return;
	}

	float FadeDuration = DEFAULT_FADE_DURATION;

	if (MapId == GfMapId_Ira and InWeatherData.Type == GfWeatherType_Overcast2)
	{
		GfObjAcc ControlMoverObjAcc(GfGameManager::GetControlMover());

		if (ControlMoverObjAcc and ControlMoverObjAcc.GetWorldTransform().Position.Z < 560.0f)
		{
			FadeDuration = 20.0f;
		}
	}

	for (GfWeatherPreset i = GfWeatherPreset_D; i >= GfWeatherPreset_A; --i)
	{
		if (not GfGameCondition::IsCondition(GfDataMap::GetWeatherForceOffCondition(MapId, i)))
		{
			GfTimeRangeFlags TimeBonus = GfDataMap::GetWeatherTimeBonus(MapId, i);

			if ((TimeBonus & GfTimeRangeFlag_Rare) and mm::ThreadRand::IntExc(100) < 3)
			{
				CreateWeather(MapId, i, FadeDuration);

				return;
			}

			if (GfDataMap::GetWeatherType(MapId, i) != GfWeatherType_None)
			{
				int32 PopRate = mm::Math::Min(GfDataMap::GetWeatherPopRate(MapId, i) + GetWeatherPopRateTimeBonus(TimeBonus), 100);

				if (mm::ThreadRand::IntExc(100) < PopRate)
				{
					CreateWeather(MapId, i, FadeDuration);

					return;
				}
			}
		}
	}

	GfWeatherPreset Preset;

	if (IsCloud2Condition(MapId))
	{
		Preset = GfDataMap::GetWeatherPreset(MapId, GfWeatherType_Overcast2);
	}
	else
	{
		Preset = GfWeatherPreset_Default;
	}

	CreateWeather(MapId, Preset, FadeDuration);
}

void GfFieldWeather::ChangeCloudSea(uint32 InMapId)
{
	SetCloudSea(GfDataMap::GetCloudSeaType(InMapId));
}

void GfFieldWeather::ApplyMapWeather(uint32 InMapId, float InFadeDuration)
{
	if (GfGameManager::GetMapId() != InMapId)
	{
		return;
	}

	ApplyWeather(InFadeDuration);
}

void GfFieldWeather::ApplyWeather(float InFadeDuration)
{
	if (not mm::String::Equals(GetCurrentWeatherName(), "Unknown"))
	{
		GfMapManager::SetEnvWeather(GetCurrentWeatherType(), InFadeDuration);
	}
}

void GfFieldWeather::SaveMapWeather(uint32 InMapId)
{
	GfFieldWeatherInfo* WeatherInfo = nullptr;
	float NewDuration = 0.0f;

	if (GfFieldWeatherInfo* NoFadeWeatherInfo = GetNoFadeWeatherInfo())
	{
		WeatherInfo = NoFadeWeatherInfo;
		NewDuration = CalcWeatherDuration(InMapId, NoFadeWeatherInfo->GetPreset());
	}
	else if (GfFieldWeatherInfo* FadeInWeatherInfo = GetFadeInWeatherInfo())
	{
		WeatherInfo = FadeInWeatherInfo;
	}

	if (WeatherInfo)
	{
		GfWeatherData& WeatherData = GfDataMap::GetWeatherData(InMapId);

		WeatherData.Preset = WeatherInfo->GetPreset();
		WeatherData.Type = WeatherInfo->GetType();

		if (NewDuration > 0.0f)
		{
			WeatherData.Elapsed = 0.0f;
			WeatherData.Duration = NewDuration;
		}
		else
		{
			WeatherData.Elapsed = WeatherInfo->GetElapsed();
			WeatherData.Duration = WeatherInfo->GetDuration();
		}
	}
}

void GfFieldWeather::CreateCloudSeaCondition()
{
	DestroyCloudSeaCondition();

	This->ConditionCloudSeaHandle = GfGameEnv::CreateCloudSea(GfCloudSeaType_High, 1);
}

void GfFieldWeather::DestroyCloudSeaCondition()
{
	GfGameEnv::DestroyCloudSea(This->ConditionCloudSeaHandle);

	This->ConditionCloudSeaHandle = 0;
}

void GfFieldWeather::CreateCloudSeaDefault()
{
	DestroyCloudSeaDefault();

	This->DefaultCloudSeaHandle = GfGameEnv::CreateCloudSea(GfCloudSeaType_Low, 0);
}

void GfFieldWeather::DestroyCloudSeaDefault()
{
	GfGameEnv::DestroyCloudSea(This->DefaultCloudSeaHandle);

	This->DefaultCloudSeaHandle = 0;
}

void GfFieldWeather::SetCloudSea(GfCloudSeaType InType)
{
	This->DefaultCloudSeaType = InType + 1;
}

float GfFieldWeather::CalcWeatherDuration(uint32 InMapId, GfWeatherPreset InPreset)
{
	if (InPreset == GfWeatherPreset_Default)
	{
		return DEFAULT_WEATHER_DURATION;
	}

	float DurationMax = GfDataMap::GetWeatherTimeEnd(InMapId, InPreset) * 10.0f * 60.0f * 0.5f;

	return mm::ThreadRand::Float(DurationMax * 0.5f, DurationMax);
}

uint32 GfFieldWeather::GetWeatherPopRateTimeBonus(GfTimeRangeFlags InTimeRangeMask)
{
	GfTimeRangeFlags TimeRangeFlags = GfFieldTime::GetTimeRangeFlags();

	switch (InTimeRangeMask)
	{
		case GfTimeRangeFlag_Daytime:
		case GfTimeRangeFlag_Nighttime:
		{
			return (TimeRangeFlags & InTimeRangeMask) ? 10 : 0;
		}
		case GfTimeRangeFlag_Any:
		{
			return 0;
		}
	}

	float TimeBonus = 0;

	for (uint32 i = GfTimeRange_Morning; i <= GfTimeRange_Dawn; ++i)
	{
		if (mm::Bit::Test(InTimeRangeMask, i) and (mm::Bit::Test(TimeRangeFlags, i)))
		{
			TimeBonus = 10;
		}
	}

	if ((InTimeRangeMask & GfTimeRangeFlag_Night) and (TimeRangeFlags & GfTimeRangeFlag_Night))
	{
		TimeBonus += 30;
	}

	return TimeBonus;
}

GfFieldWeatherInfo* GfFieldWeather::GetNoFadeWeatherInfo()
{
	if (This->WeatherInfos.GetSize() != 1)
	{
		return nullptr;
	}

	GfFieldWeatherInfo* WeatherInfo = This->WeatherInfos.GetTail();

	if (WeatherInfo->GetFadeAlpha() < 1.0f)
	{
		return nullptr;
	}

	return WeatherInfo;
}

GfFieldWeatherInfo* GfFieldWeather::GetFadeInWeatherInfo()
{
	if (This->WeatherInfos.IsEmpty())
	{
		return nullptr;
	}

	GfFieldWeatherInfo* WeatherInfo = This->WeatherInfos.GetTail();

	if (This->WeatherInfos.GetSize() == 1 and WeatherInfo->GetFadeAlpha() >= 1.0f)
	{
		return nullptr;
	}

	return WeatherInfo;
}

GfFieldWeatherInfo* GfFieldWeather::GetFadeOutWeatherInfo()
{
	if (This->WeatherInfos.GetSize() <= 1)
	{
		return nullptr;
	}

	return This->WeatherInfos.GetHead();
}

GfFieldWeatherInfo* GfFieldWeather::GetCurrentWeatherInfo()
{
	if (This->WeatherInfos.IsEmpty())
	{
		return nullptr;
	}

	return This->WeatherInfos.GetTail();
}

GfFieldWeatherInfo* GfFieldWeather::GetSingleWeatherInfo()
{
	if (This->WeatherInfos.GetSize() != 1)
	{
		return nullptr;
	}

	return This->WeatherInfos.GetHead();
}

GfWeatherType GfFieldWeather::GetCurrentWeatherType()
{
	if (GfFieldWeatherInfo* WeatherInfo = GetCurrentWeatherInfo())
	{
		return WeatherInfo->GetType();
	}
	else
	{
		return GfWeatherType_COUNT;
	}
}

const char* GfFieldWeather::GetCurrentWeatherName()
{
	return GfDataMap::GetWeatherName(GetCurrentWeatherType());
}

GfWeatherPreset GfFieldWeather::GetCurrentWeatherPreset()
{
	if (GfFieldWeatherInfo* WeatherInfo = GetCurrentWeatherInfo())
	{
		return WeatherInfo->GetPreset();
	}
	else
	{
		return GfWeatherPreset_Default;
	}
}

uint32 GfFieldWeather::GetCurrentWeatherMapId()
{
	if (GfFieldWeatherInfo* WeatherInfo = GetCurrentWeatherInfo())
	{
		return WeatherInfo->GetMapId();
	}
	else
	{
		return 0;
	}
}

GfWeatherPresetFlags GfFieldWeather::GetCurrentWeatherPresetFlags()
{
	if (GfFieldWeatherInfo* WeatherInfo = GetCurrentWeatherInfo())
	{
		return GfWeatherPresetFlags(1U << (WeatherInfo->GetPreset() - 1));
	}
	else
	{
		return GfWeatherPresetFlag_Default;
	}
}

void GfFieldWeather::EndCurrentWeather()
{
	if (This->WeatherInfos.GetSize() == 1)
	{
		GfFieldWeatherInfo* WeatherInfo = This->WeatherInfos.GetHead();

		WeatherInfo->End();
	}
}

bool GfFieldWeather::IsCurrentWeatherEnd()
{
	if (not This->WeatherInfos.IsEmpty())
	{
		if (GfFieldWeatherInfo* WeatherInfo = This->WeatherInfos.GetHead())
		{
			return WeatherInfo->IsTimeEnd() or not WeatherInfo->IsTimeRangeOk();
		}
	}

	return true;
}

void GfFieldWeather::DestroyFadeWeatherInfo()
{
	if (This->WeatherInfos.GetSize() > 1)
	{
		GfFieldWeatherInfo* WeatherInfo = This->WeatherInfos.PopFront();

		mm::Delete(GfMem_Program, WeatherInfo);
	}
}

bool GfFieldWeather::IsDispWeather()
{
	return This->bDispWeather;
}

bool GfFieldWeather::IsWeatherSe()
{
	if (GfFieldWeatherInfo* WeatherInfo = GetCurrentWeatherInfo())
	{
		return WeatherInfo->IsPlaySe();
	}
	else
	{
		return false;
	}
}

GfCloudSeaType GfFieldWeather::GetCurrentCloudSea()
{
	return GfGameEnv::GetCurrentCloudSea();
}

GfCloudSeaType GfFieldWeather::GetCloudSea(uint32 InMapId)
{
	if (InMapId)
	{
		return GfDataMap::GetWeatherData(InMapId).CloudSeaType;
	}
	else
	{
		return GetCurrentCloudSea();
	}
}

bool GfFieldWeather::IsCloud2Condition(uint32 InMapId)
{
	return IsCloud2Condition(InMapId, GfDataUtil::GetScenario());
}

bool GfFieldWeather::IsCloud2Condition(uint32 InMapId, uint32 InScenario)
{
	uint32 Attribute = FLD_maplist_weatherATR(InMapId);

	switch (Attribute)
	{
		case 1:
			return mm::Math::IsWithin(InScenario, GF_SCENARIO(9, 10), GF_SCENARIO(10, 47));
		case 2:
			return mm::Math::IsWithin(InScenario, GF_SCENARIO(9, 15), GF_SCENARIO(10, 47));
	}

	return false;
}

GfFieldWeather::GfFieldWeather()
{
	ClearWeatherList();
	CreateCloudSeaDefault();
}

GfFieldWeather::~GfFieldWeather()
{
	DestroyCloudSeaDefault();
	DestroyCloudSeaCondition();
	ClearWeatherList();
}
