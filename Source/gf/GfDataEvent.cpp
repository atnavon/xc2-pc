#include "GfDataEvent.h"

#include "GfBdat_CHR_Bl.h"
#include "GfBdat_EVT_list.h"
#include "GfBdat_EVT_listBf.h"
#include "GfBdat_EVT_listBl.h"
#include "GfBdat_EVT_listFev01.h"
#include "GfBdat_EVT_listQst01.h"
#include "GfBdat_EVT_listTlk01.h"
#include "GfBdat_MNU_EventTheater.h"
#include "GfDataBlade.h"
#include "GfDataFlags.h"
#include "GfDataManager.h"
#include "GfDataMap.h"
#include "GfFlags.h"
#include "GfSaveData.h"

#include "bdat/Sheet.h"

static const bdat::Sheet* GetCategorySheet(uint32 InIndex)
{
	static const bdat::Sheet* CategorySheets[] =
	{
		EVT_listBf,
		EVT_listBl,
		EVT_listQst01,
		EVT_listFev01,
		EVT_listTlk01,
	};

	return CategorySheets[InIndex];
}

static const bdat::Sheet* GetEventSheetById(uint32 InEventId)
{
	for (uint32 i = 0; i < 5; ++i)
	{
		const bdat::Sheet* Sheet = GetCategorySheet(i);

		if (Sheet->IsValidRowId(InEventId))
		{
			return Sheet;
		}
	}

	return nullptr;
}

bool GfDataEvent::IsSaveScenarioEvent(uint32 InEventId)
{
	static constexpr uint16 SaveScenarioEventIds[] =
	{
		10001, 10003, 10007, 10008, 10009, 10011, 10012, 10013, 10015, 10018,
		10022, 10023, 10025, 10026, 10029, 10032, 10033, 10035, 10037, 10039,
		10043, 10044, 10049, 10051, 10052, 10055, 10058, 10062, 10064, 10067,
		10068, 10069, 10072, 10073, 10075, 10076, 10077, 10078, 10079, 10082,
		10085, 10086, 10090, 10091, 10092, 10093, 10094, 10095, 10096, 10097,
		10098, 10099, 10100, 10102, 10105, 10106, 10108, 10109, 10110, 10112,
		10113, 10114, 10116, 10119, 10125, 10128, 10130, 10131, 10139, 10140,
		10141, 10145, 10146, 10148, 10149, 10150, 10151, 10152, 10153, 10154,
		10156, 10157, 10159, 10162, 10163, 10164, 10165, 10168, 10172, 10173,
		10174, 10176, 10178, 10179, 10180, 10181, 10182, 10185, 10186, 10188,
		10189, 10191, 10195, 10200, 10201, 10202, 10204, 10205, 10206, 10211,
		10212, 10214, 10215, 10216, 10220, 10225, 10230, 10231, 10232, 10233,
		10235, 10236, 10237, 10239, 10240, 10242, 10246, 10252, 10253, 10256,
		10259, 10261, 10262, 10263, 10264, 10265, 10266, 10270, 10276, 10277,
		10278, 10279, 10280, 10286, 10287, 10289, 10290, 10295, 10297, 10300,
		10303, 10304, 10306, 10314, 10318, 10319, 10325, 10326, 10327, 10333,
		10334, 10335, 10336, 10344, 10345, 10348, 10350, 10355, 10360, 10361,
		10362, 10363, 10366, 10367, 10370, 10371, 10372, 10376, 10381, 10382,
		10384, 10386, 10391, 10392, 10395, 10397, 10399, 10400, 10404, 10405,
		10406, 10410, 10411, 10418, 10428, 10433, 10437, 10439, 10444, 10451,
		10456, 10458, 10461, 10463, 10464, 10465, 10468, 10471, 10473, 10485,
		10488, 10491, 10494,
	};

	for (uint32 i = 0; i < mm::CountOf(SaveScenarioEventIds); ++i)
	{
		if (SaveScenarioEventIds[i] == InEventId)
		{
			return true;
		}
	}

	return false;
}

bool GfDataEvent::IsBladeCreateEvent(uint32 InEventId)
{
	return mm::Math::IsWithin(InEventId, 19001, 19062);
}

bool GfDataEvent::IsBladeQuestEvent(uint32 InEventId)
{
	if (mm::Math::IsWithin(InEventId, 20707, 21211))
	{
		return true;
	}

	for (uint32 IterTheaterId : MNU_EventTheater)
	{
		if (MNU_EventTheater_event_id(IterTheaterId) == InEventId)
		{
			return MNU_EventTheater_category(IterTheaterId) == GfEventTheaterCategory_BladeQuest;
		}
	}

	return false;
}

bool GfDataEvent::IsScenarioEvent(uint32 InEventId)
{
	return mm::Math::IsWithin(InEventId, 10001, 10744);
}

GfDataEventType GfDataEvent::GetEventType(uint32 InEventId)
{
	if (InEventId)
	{
		if (const bdat::Sheet* EventListSheet = GetEventSheetById(InEventId))
		{
			return (GfDataEventType)EVT_list_category(InEventId, EventListSheet);
		}
	}

	return GfDataEventType_None;
}

uint32 GfDataEvent::GetEventScenario(uint32 InEventId)
{
	if (const bdat::Sheet* EventListSheet = GetEventSheetById(InEventId))
	{
		return EVT_list_scenarioFlag(InEventId, EventListSheet);
	}

	return 0;
}

uint32 GfDataEvent::GetEventId(const char* InName)
{
	for (uint32 i = 0; i < 5; ++i)
	{
		const bdat::Sheet* EventListSheet = GetCategorySheet(i);

		for (uint32 IterEventId : EventListSheet)
		{
			const char* Name = EVT_list_evtName(IterEventId, EventListSheet);

			if (mm::String::Equals(Name, InName))
			{
				return IterEventId;
			}
		}
	}

	return 0;
}

uint32 GfDataEvent::GetMapJumpId(uint32 InEventId)
{
	if (const bdat::Sheet* EventListSheet = GetEventSheetById(InEventId))
	{
		if (uint32 MapId = EVT_list_zoneID(InEventId, EventListSheet))
		{
			if (uint32 MapJumpId = GfDataMap::GetMapJumpId(MapId))
			{
				return MapJumpId;
			}

			if (uint32 EventMapJumpId = GfDataMap::GetEventMapJumpId(MapId))
			{
				return EventMapJumpId;
			}
		}
	}

	return 0;
}

uint32 GfDataEvent::GetCreateBladeId(uint32 InEventId)
{
	for (uint32 i = CHR_Bl->GetFirstRowId(); i <= CHR_Bl->GetLastRowId(); ++i)
	{
		if (CHR_Bl_CreateEventID(i) == InEventId)
		{
			return i;
		}
	}

	return 0;
}

uint32 GfDataEvent::GetEventAfterScriptStartId(uint32 InEventId)
{
	if (const bdat::Sheet* EventListSheet = GetEventSheetById(InEventId))
	{
		return EVT_list_scriptStartId(InEventId, EventListSheet);
	}

	return 0;
}

const char* GfDataEvent::GetEventAfterScriptName(uint32 InEventId)
{
	if (const bdat::Sheet* EventListSheet = GetEventSheetById(InEventId))
	{
		return EVT_list_scriptName(InEventId, EventListSheet);
	}

	return nullptr;
}

uint32 GfDataEvent::GetEventPlayFlagIndex(uint32 InEventId)
{
	if (not InEventId)
	{
		return NO_INDEX;
	}

	for (uint32 i = 0; i < 5; ++i)
	{
		const bdat::Sheet* Sheet = GetCategorySheet(i);

		if (Sheet->IsValidRowId(InEventId))
		{
			if (Sheet->GetRowCount() >= 100)
			{
				return NO_INDEX;
			}

			int32 FlagIndex = Sheet->GetFirstRowId() - InEventId + i * 100;

			if (FlagIndex >= 2000)
			{
				return NO_INDEX;
			}

			return FlagIndex;
		}
	}

	return NO_INDEX;
}

uint32 GfDataEvent::GetEventZone(mm::Vec3& OutPosition, uint32 InEventId)
{
	if (const bdat::Sheet* EventListSheet = GetEventSheetById(InEventId))
	{
		if (uint32 ZoneId = EVT_list_zoneID(InEventId, EventListSheet))
		{
			OutPosition.X = EVT_list_zoneX(InEventId, EventListSheet);
			OutPosition.Y = EVT_list_zoneY(InEventId, EventListSheet);
			OutPosition.Z = EVT_list_zoneZ(InEventId, EventListSheet);

			return ZoneId;
		}
	}

	return 0;
}

bool GfDataEvent::GetMapJumpPosition(mm::Vec3& OutPosition, float& OutRotation, uint32 InEventId)
{
	if (const bdat::Sheet* EventListSheet = GetEventSheetById(InEventId))
	{
		OutPosition.X = EVT_list_zoneX(InEventId, EventListSheet);
		OutPosition.Y = EVT_list_zoneY(InEventId, EventListSheet);
		OutPosition.Z = EVT_list_zoneZ(InEventId, EventListSheet);
		OutRotation = mm::Math::DegToRad(EVT_list_zoneR(InEventId, EventListSheet));

		return true;
	}

	return false;
}

bool GfDataEvent::IsInvalidMelefRetarget(uint32 InEventId)
{
	if (const bdat::Sheet* EventListSheet = GetEventSheetById(InEventId))
	{
		return EVT_list_noRetarget(InEventId, EventListSheet) != 0;
	}

	return false;
}

bool GfDataEvent::IsWatchedEvent(uint32 InEventId)
{
	return IsWatchedEvent(GfDataManager::GetGameData(), InEventId);
}

bool GfDataEvent::IsWatchedEvent(const GfGameData& InGameData, uint32 InEventId)
{
	GfFlag1 BaseFlag;
	uint32 Index;

	if (not GetWatchedEventFlag(BaseFlag, Index, InGameData, InEventId))
	{
		return false;
	}

	return GfDataFlags::Get(InGameData.Flags, BaseFlag, Index);
}

bool GfDataEvent::GetWatchedEventFlag(GfFlag1& OutBaseFlag, uint32& OutIndex, const GfGameData& InGameData, uint32 InEventId)
{
	if (IsBladeCreateEvent(InEventId))
	{
		OutBaseFlag = GfFlag1_BladeCreateEventWatched_Start;
	}
	else if (IsBladeQuestEvent(InEventId))
	{
		OutBaseFlag = GfFlag1_BladeQuestEventWatched_Start;
	}
	else
	{
		return false;
	}

	for (uint32 IterTheaterId : MNU_EventTheater)
	{
		if (MNU_EventTheater_event_id(IterTheaterId) == InEventId)
		{
			uint32 FlagIndex = MNU_EventTheater_flag_index(IterTheaterId);

			if (FlagIndex != 0)
			{
				OutIndex = FlagIndex;

				return true;
			}

			break;
		}
	}

	return false;
}

void GfDataEvent::SetWatchedEventFlag(uint32 InEventId)
{
	SetWatchedEventFlag(GfDataManager::GetGameData(), InEventId);
}

void GfDataEvent::SetWatchedEventFlag(GfGameData& InGameData, uint32 InEventId)
{
	if (InEventId == 21601)
	{
		InEventId = 21602;
	}

	GfFlag1 BaseFlag;
	uint32 Index;

	if (GetWatchedEventFlag(BaseFlag, Index, InGameData, InEventId))
	{
		GfDataFlags::Set(InGameData.Flags, BaseFlag, Index, true);
	}
}

bool GfDataEvent::IsSavedEvent(uint32 InEventId, const GfGameData& InGameData)
{
	for (uint32 i = 0; i < InGameData.EventCount; ++i)
	{
		if (InGameData.Events[i].EventId == InEventId)
		{
			return true;
		}
	}

	return false;
}

uint32 GfDataEvent::GetBladeQuestBlade(uint32 InEventId)
{
	static constexpr uint32 BladeIds[] =
	{
		GfBladeId_HanaJD,
		GfBladeId_Guren,
		GfBladeId_Djikarao,
		GfBladeId_Vasara,
		GfBladeId_Yuuou,
		GfBladeId_Kubira,
		GfBladeId_Idaten,
		GfBladeId_Hotaru,
		GfBladeId_Kasane,
		0,
		GfBladeId_Mikumari,
		GfBladeId_Seori,
		GfBladeId_Tokiha,
		GfBladeId_Zakuro,
		GfBladeId_Azami,
		GfBladeId_Nanakoori,
		GfBladeId_Nyuutsu,
		GfBladeId_Uka,
		GfBladeId_Rinne,
		GfBladeId_Musubi,
		GfBladeId_Shiki,
		GfBladeId_Raiko,
		GfBladeId_Yaegiri,
		GfBladeId_Ibuki,
		GfBladeId_KOS_MOS,
		GfBladeId_Teni,
		GfBladeId_Mei,
		GfBladeId_Menou,
		GfBladeId_Tsuki,
		GfBladeId_T_Elos,
		0,
		0,
		0,
		GfBladeId_Kamuya,
		GfBladeId_Hibana,
		0,
		GfBladeId_Momo,
	};

	for (uint32 IterTheaterId : MNU_EventTheater)
	{
		if (MNU_EventTheater_event_id(IterTheaterId) == InEventId)
		{
			uint32 BladeId = MNU_EventTheater_blade_id(IterTheaterId);

			if (GfDataBlade::IsValidId(BladeId))
			{
				return BladeId;
			}

			uint32 MainCastIndex = MNU_EventTheater_maincast(IterTheaterId) - 1;

			if (MainCastIndex < mm::CountOf(BladeIds))
			{
				return BladeIds[MainCastIndex];
			}

			break;
		}
	}

	return 0;
}

uint32 GfDataEvent::GetBladeQuestDriver(uint32 InEventId)
{
	uint32 BladeId = GetBladeQuestBlade(InEventId);

	if (not BladeId)
	{
		return 0;
	}

	return GfDataBlade::GetCreatorDriverId(BladeId);
}
