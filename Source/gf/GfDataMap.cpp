#include "GfDataMap.h"

#include "GfBdat_FLD_maplist.h"
#include "GfBdat_FLD_TimeInfo.h"
#include "GfBdat_FLD_WeatherInfo.h"
#include "GfBdat_MSG_fld_mapinfo.h"
#include "GfBdat_SYS_MapJumpEvList.h"
#include "GfBdat_SYS_MapJumpList.h"
#include "GfDataFlags.h"
#include "GfDataManager.h"
#include "GfDataUtil.h"
#include "GfSaveData.h"

#include "bdat/Sheet.h"

static GfWeatherData LocalWeathers[64];

GfWeatherData& GfDataMap::GetWeatherData(uint32 InMapId)
{
	if (InMapId and FLD_maplist_resource(InMapId))
	{
		GfGameData& GameData = GfDataManager::GetGameData();

		for (GfWeatherData& WeatherData : GameData.Weathers)
		{
			if (WeatherData.MapId == InMapId)
			{
				return WeatherData;
			}
		}

		for (GfWeatherData& WeatherData : LocalWeathers)
		{
			if (WeatherData.MapId == InMapId)
			{
				return WeatherData;
			}
		}
	}

	static GfWeatherData FallbackWeatherData;

	return FallbackWeatherData;
}

GfWeatherData& GfDataMap::GetEmptyWeatherData()
{
	GfGameData& GameData = GfDataManager::GetGameData();

	for (GfWeatherData& WeatherData : GameData.Weathers)
	{
		if (not WeatherData.MapId)
		{
			return WeatherData;
		}
	}

	for (GfWeatherData& WeatherData : LocalWeathers)
	{
		if (not WeatherData.MapId)
		{
			return WeatherData;
		}
	}

	static GfWeatherData FallbackWeatherData;

	return FallbackWeatherData;
}

uint32 GfDataMap::GetMapId(uint32 InMapJumpId)
{
	if (not InMapJumpId)
	{
		return 0;
	}

	if (SYS_MapJumpList->IsValidRowId(InMapJumpId))
	{
		return SYS_MapJumpList_MapList(InMapJumpId);
	}

	if (SYS_MapJumpEvList->IsValidRowId(InMapJumpId))
	{
		return SYS_MapJumpEvList_MapList(InMapJumpId);
	}

	return 0;
}

uint32 GfDataMap::GetMapJumpId(uint32 InMapId)
{
	for (uint32 i = SYS_MapJumpList->GetFirstRowId(); i <= SYS_MapJumpList->GetLastRowId(); ++i)
	{
		if (SYS_MapJumpList_MapList(i) == InMapId)
		{
			return i;
		}
	}

	return 0;
}

uint32 GfDataMap::GetEventMapJumpId(uint32 InMapId)
{
	for (uint32 i = SYS_MapJumpEvList->GetFirstRowId(); i <= SYS_MapJumpEvList->GetLastRowId(); ++i)
	{
		if (SYS_MapJumpEvList_MapList(i) == InMapId)
		{
			return i;
		}
	}

	return 0;
}

uint32 GfDataMap::GetZoneId(uint32 InMapId)
{
	if (InMapId)
	{
		if (uint32 ZoneId = FLD_maplist_zone(InMapId))
		{
			if (InMapId == GfMapId_ElpisSpiritCave)
			{
				ZoneId = GfZoneId_ElpisSpiritCave;
			}

			return ZoneId;
		}
	}

	return 0;
}

uint32 GfDataMap::GetDevelopZoneId(uint32 InMapId)
{
	if (InMapId)
	{
		return FLD_maplist_zone(InMapId);
	}

	return 0;
}

const char* GfDataMap::GetMapResourceName(uint32 InMapJumpId)
{
	uint32 MapId = GetMapId(InMapJumpId);

	return GetMapResourceNameByMapId(MapId);
}

const char* GfDataMap::GetMapResourceNameByMapId(uint32 InMapId)
{
	if (not InMapId)
	{
		return "";
	}

	return FLD_maplist_resource(InMapId);
}

const char* GfDataMap::GetWeatherName(GfWeatherType InWeatherType)
{
	if (mm::OneOf(InWeatherType, GfWeatherType_None, GfWeatherType_COUNT))
	{
		return "Default";
	}

	const char* Name = nullptr;

	if (uint32 NameId = FLD_WeatherInfo_msg(InWeatherType))
	{
		Name = fld_mapinfo_name(NameId);
	}

	return Name ? Name : "";
}

const char* GfDataMap::GetWeatherEffectName(GfWeatherType InWeatherType)
{
	if (mm::OneOf(InWeatherType, GfWeatherType_None, GfWeatherType_COUNT))
	{
		return "";
	}

	return FLD_WeatherInfo_eff(InWeatherType);
}

const char* GfDataMap::GetWeatherSoundName(GfWeatherType InWeatherType)
{
	if (mm::OneOf(InWeatherType, GfWeatherType_None, GfWeatherType_COUNT))
	{
		return "";
	}

	return FLD_WeatherInfo_snd(InWeatherType);
}

const char* GfDataMap::GetWeatherSoundBeginName(GfWeatherType InWeatherType)
{
	if (mm::OneOf(InWeatherType, GfWeatherType_None, GfWeatherType_COUNT))
	{
		return "";
	}

	return FLD_WeatherInfo_sndBegin(InWeatherType);
}

GfWeatherPreset GfDataMap::GetWeatherPreset(uint32 InMapId, GfWeatherType InWeatherType)
{
	for (GfWeatherPreset i = GfWeatherPreset_A; i <= GfWeatherPreset_D; ++i)
	{
		if (GetWeatherType(InMapId, i) == InWeatherType)
		{
			return i;
		}
	}

	return GfWeatherPreset_Default;
}

GfWeatherType GfDataMap::GetWeatherType(uint32 InMapId, GfWeatherPreset InPreset)
{
	if (InPreset < GfWeatherPreset_A or InPreset > GfWeatherPreset_D)
	{
		return GfWeatherType_COUNT;
	}

	return (GfWeatherType)FLD_maplist_w_type(InMapId, InPreset - 1);
}

uint32 GfDataMap::GetWeatherPopRate(uint32 InMapId, GfWeatherPreset InPreset)
{
	return FLD_maplist_w_pop_rate(InMapId, InPreset - 1);
}

uint32 GfDataMap::GetWeatherTimeEnd(uint32 InMapId, GfWeatherPreset InPreset)
{
	return FLD_maplist_w_end_time(InMapId, InPreset - 1);
}

GfTimeRangeFlags GfDataMap::GetWeatherTimeBonus(uint32 InMapId, GfWeatherPreset InPreset)
{
	return (GfTimeRangeFlags)FLD_maplist_w_time_BNS(InMapId, InPreset - 1);
}

uint32 GfDataMap::GetWeatherForceOnCondition(uint32 InMapId, GfWeatherPreset InPreset)
{
	return FLD_maplist_w_ON_cndID(InMapId, InPreset - 1);
}

uint32 GfDataMap::GetWeatherForceOffCondition(uint32 InMapId, GfWeatherPreset InPreset)
{
	return FLD_maplist_w_OFF_cndID(InMapId, InPreset - 1);
}

GfCloudSeaType GfDataMap::GetCloudSeaType(uint32 InMapId)
{
	return GetWeatherData(InMapId).CloudSeaType;
}

void GfDataMap::SetCloudSeaType(uint32 InMapId, GfCloudSeaType InType)
{
	GetWeatherData(InMapId).CloudSeaType = InType;
}

ui::Str GfDataMap::GetName(uint32 InMapId)
{
	return ui::Str(fld_mapinfo, FLD_maplist_nameID(InMapId));
}

bool GfDataMap::IsArcadiaDestroy()
{
	return GfDataUtil::GetScenario() > GF_SCENARIO(8, 36);
}

bool GfDataMap::IsMapComplete(uint32 InMapId)
{
	return GfDataFlags::Get(GfFlag1_MapComplete_Start, InMapId) != 0;
}

void GfDataMap::SetMapComplete(uint32 InMapId)
{
	GfDataFlags::Set(GfFlag1_MapComplete_Start, InMapId, true);
}
