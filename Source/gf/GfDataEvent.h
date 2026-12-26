#pragma once

#include "gf.h"

MM_NAMESPACE(gf)

enum GfDataEventType : uint32
{
	GfDataEventType_None,
	GfDataEventType_Talk,
	GfDataEventType_Field,
	GfDataEventType_Story,
	GfDataEventType_Cutscene,
	GfDataEventType_Movie,
};

class GfDataEvent : public mm::NoInstance
{
public:
	static bool IsSaveScenarioEvent(uint32 InEventId);
	static bool IsBladeCreateEvent(uint32 InEventId);
	static bool IsBladeQuestEvent(uint32 InEventId);
	static bool IsScenarioEvent(uint32 InEventId);
	static GfDataEventType GetEventType(uint32 InEventId);
	static uint32 GetEventScenario(uint32 InEventId);
	static uint32 GetEventId(const char* InName);
	static uint32 GetMapJumpId(uint32 InEventId);
	static uint32 GetCreateBladeId(uint32 InEventId);
	static uint32 GetEventAfterScriptStartId(uint32 InEventId);
	static const char* GetEventAfterScriptName(uint32 InEventId);
	static uint32 GetEventPlayFlagIndex(uint32 InEventId);
	static uint32 GetEventZone(mm::Vec3& OutPosition, uint32 InEventId);
	static bool GetMapJumpPosition(mm::Vec3& OutPosition, float& OutRotation, uint32 InEventId);
	static bool IsInvalidMelefRetarget(uint32 InEventId);
	static bool IsWatchedEvent(uint32 InEventId);
	static bool IsWatchedEvent(const GfGameData& InGameData, uint32 InEventId);
	static bool GetWatchedEventFlag(GfFlag1& OutBaseFlag, uint32& OutIndex, const GfGameData& InGameData, uint32 InEventId);
	static void SetWatchedEventFlag(uint32 InEventId);
	static void SetWatchedEventFlag(GfGameData& InGameData, uint32 InEventId);
	static bool IsSavedEvent(uint32 InEventId, const GfGameData& InGameData);
	static uint32 GetBladeQuestBlade(uint32 InEventId);
	static uint32 GetBladeQuestDriver(uint32 InEventId);
};

MM_NAMESPACE_END()
