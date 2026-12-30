#pragma once

#include "gf.h"

MM_NAMESPACE(gf)

enum GfEventType : uint32
{
	GfEventType_MapJumpStart,
	GfEventType_MapJumpFadeOut,
	GfEventType_MapJumpDestroy,
	GfEventType_MapJumpBeforeCreate,
	GfEventType_MapJumpAfterCreate,
	GfEventType_MapJumpFadeIn,
	GfEventType_MapJumpEnd,
	GfEventType_EventClear,
	GfEventType_EventInit,
	GfEventType_EventPlayStart,
	GfEventType_EventPlayEnd,
	GfEventType_EventSequenceStart,
	GfEventType_EventSequenceEnd,
	GfEventType_EventStartFrame,
	GfEventType_PlayerControlOn,
	GfEventType_PlayerControlOff,
};

struct GfMapJumpEventParams
{
	uint32 MapJumpId = 0;
	uint32 MapId = 0;
	uint32 PrevMapId = 0;
	GfMapJumpType MapJumpType;
	bool bWithSaveData = false;
};

class IGfEvent
{
public:
	virtual ~IGfEvent() = default;

	virtual void IGfEvent_OpenMainMenu()
	{
	}

	virtual void IGfEvent_OpenPortal()
	{
	}

	virtual void IGfEvent_ChangeGameDifficulty()
	{
	}

	virtual void IGfEvent_PartyMover(GfObjHandle InObjHandle, bool bInEnable)
	{
	}

	virtual void IGfEvent_Buy(uint32 InItemId, uint32 InCount, uint32 InShopId)
	{
	}

	virtual void IGfEvent_ReleaseDriverArts(uint32 InDriverId, uint32 InArtsId, bool bInPopup)
	{
	}

	virtual void IGfEvent_HikariCurrent(bool bInEnable)
	{
	}

	virtual void IGfEvent_PartyReturnFieldState(uint32 InPartyIndex)
	{
	}

	virtual void IGfEvent_PlayerControl(GfEventType InType)
	{
	}

	virtual void IGfEvent_GameState(GfGameStateType InPrevState, GfGameStateType InState)
	{
	}

	virtual void IGfEvent_PartyLeaderChange(GfObjHandle InObjHandle)
	{
	}

	virtual void IGfEvent_SwapFormation(uint32 InFormationIndex1, uint32 InFormationIndex2)
	{
	}

	virtual void IGfEvent_PartyMemberOk(bool bInOk, uint32 InPartyIndex)
	{
	}

	virtual void IGfEvent_PartyMembersOk(bool bInOk)
	{
	}

	virtual void IGfEvent_ItemAdd(uint32 InItemId, int32 InCount)
	{
	}

	virtual void IGfEvent_EquipDriverAccessory(uint32 InDriverId, uint32 InSlotIndex)
	{
	}

	virtual void IGfEvent_EquipBladeOrb(uint32 InBladeId, uint32 InSlotIndex)
	{
	}

	virtual void IGfEvent_EquipHanaSkill(uint32 InBladeId, uint32 InSlotIndex, bool bInEx)
	{
	}

	virtual void IGfEvent_EquipDriverOutfit(uint32 InDriverId)
	{
	}

	virtual void IGfEvent_EquipBladeOutfit(uint32 InBladeId)
	{
	}

	virtual void IGfEvent_MercenariesMissionState(uint32 InMissionId, GfMercenariesMissionState InState, GfMercenariesMissionState InPrevState)
	{
	}

	virtual void IGfEvent_DriverLevel(uint32 InDriverId, uint32 InLevel, uint32 InPrevLevel)
	{
	}

	virtual void IGfEvent_DriverActivate(uint32 InDriverId, GfActivateType InPrevType, GfActivateType InType)
	{
	}

	virtual void IGfEvent_BladeActivate(uint32 InBladeId, GfActivateType InPrevType, GfActivateType InType)
	{
	}

	virtual void IGfEvent_BladeUnselect(uint32 InBladeId, bool bInEnable)
	{
	}

	virtual void IGfEvent_BladeEnable(uint32 InBladeId)
	{
	}

	virtual void IGfEvent_GameObjEnter(GfObjHandle InObjHandle)
	{
	}

	virtual void IGfEvent_GameObjLeave(GfObjHandle InObjHandle)
	{
	}

	virtual void IGfEvent_PartyChange()
	{
	}

	virtual void IGfEvent_BladeChange(GfObjHandle InObjHandle, uint32 InPrevIndex, uint32 InIndex)
	{
	}

	virtual void IGfEvent_PlayEvent(GfEventType InType, uint32 InEventId)
	{
	}

	virtual void IGfEvent_Pause(GfPauseFlags InRemovedFlags, GfPauseFlags InAddedFlags)
	{
	};

	virtual void IGfEvent_LayerPause(GfObjLayer InLayer, bool bInPause)
	{
	}

	virtual void IGfEvent_CameraControl(bool bInTargetLock)
	{
	}

	virtual void IGfEvent_TargetChange(GfObjHandle InObjHandle)
	{
	}

	virtual void IGfEvent_TargetAccess(GfObjHandle InObjHandle)
	{
	}

	virtual void IGfEvent_MapJump(GfEventType InType, const GfMapJumpEventParams& InParams)
	{
	}

	virtual void IGfEvent_BattleStart()
	{
	}

	virtual void IGfEvent_BattleEnd()
	{
	}

	virtual void IGfEvent_ScenarioFlagChange(uint32 InValue, uint32 InPrevValue)
	{
	}

	virtual void IGfEvent_SalvageStateChange(GfSalvageStateType InType)
	{
	}

	virtual void IGfEvent_GameMapModel(GfObjHandle InObjHandle, bool bInCreate)
	{
	}

	virtual void IGfEvent_WeatherChange(GfWeatherType InWeatherType, GfWeatherType InPrevWeatherType)
	{
	}

	virtual void IGfEvent_TimeRangeChange(GfTimeRange InTimeRange)
	{
	}

	virtual void IGfEvent_ExecState(GfExecState InState)
	{
	}
};

MM_NAMESPACE_END()
