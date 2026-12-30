#include "GfEventManager.h"

#include "IGfEvent.h"

void GfEventManager::AddListener(IGfEvent* InListener)
{
	This->Listeners.Add(InListener);
}

void GfEventManager::RemoveListener(IGfEvent* InListener)
{
	This->Listeners.Remove(InListener);
}

void GfEventManager::CallOpenMainMenu()
{
	for (uint32 i = 0; i < This->Listeners.GetSize(); ++i)
	{
		This->Listeners[i]->IGfEvent_OpenMainMenu();
	}
}

void GfEventManager::CallOpenPortal()
{
	for (uint32 i = 0; i < This->Listeners.GetSize(); ++i)
	{
		This->Listeners[i]->IGfEvent_OpenPortal();
	}
}

void GfEventManager::CallChangeGameDifficulty()
{
	for (uint32 i = 0; i < This->Listeners.GetSize(); ++i)
	{
		This->Listeners[i]->IGfEvent_ChangeGameDifficulty();
	}
}

void GfEventManager::CallPartyMover(GfObjHandle InObjHandle, bool bInEnable)
{
	for (uint32 i = 0; i < This->Listeners.GetSize(); ++i)
	{
		This->Listeners[i]->IGfEvent_PartyMover(InObjHandle, bInEnable);
	}
}

void GfEventManager::CallBuy(uint32 InItemId, uint32 InCount, uint32 InShopId)
{
	for (uint32 i = 0; i < This->Listeners.GetSize(); ++i)
	{
		This->Listeners[i]->IGfEvent_Buy(InItemId, InCount, InShopId);
	}
}

void GfEventManager::CallReleaseDriverArts(uint32 InDriverId, uint32 InArtsId, bool bInPopup)
{
	for (uint32 i = 0; i < This->Listeners.GetSize(); ++i)
	{
		This->Listeners[i]->IGfEvent_ReleaseDriverArts(InDriverId, InArtsId, bInPopup);
	}
}

void GfEventManager::CallHikariCurrent(bool bInEnable)
{
	for (uint32 i = 0; i < This->Listeners.GetSize(); ++i)
	{
		This->Listeners[i]->IGfEvent_HikariCurrent(bInEnable);
	}
}

void GfEventManager::CallPartyReturnFieldState(uint32 InPartyIndex)
{
	for (uint32 i = 0; i < This->Listeners.GetSize(); ++i)
	{
		This->Listeners[i]->IGfEvent_PartyReturnFieldState(InPartyIndex);
	}
}

void GfEventManager::CallPlayerControl(GfEventType InType)
{
	for (uint32 i = 0; i < This->Listeners.GetSize(); ++i)
	{
		This->Listeners[i]->IGfEvent_PlayerControl(InType);
	}
}

void GfEventManager::CallGameState(GfGameStateType InPrevState, GfGameStateType InState)
{
	for (uint32 i = 0; i < This->Listeners.GetSize(); ++i)
	{
		This->Listeners[i]->IGfEvent_GameState(InPrevState, InState);
	}
}

void GfEventManager::CallPartyLeaderChange(GfObjHandle InObjHandle)
{
	for (uint32 i = 0; i < This->Listeners.GetSize(); ++i)
	{
		This->Listeners[i]->IGfEvent_PartyLeaderChange(InObjHandle);
	}
}

void GfEventManager::CallSwapFormation(uint32 InFormationIndex1, uint32 InFormationIndex2)
{
	for (uint32 i = 0; i < This->Listeners.GetSize(); ++i)
	{
		This->Listeners[i]->IGfEvent_SwapFormation(InFormationIndex1, InFormationIndex2);
	}
}

void GfEventManager::CallPartyMemberOk(bool bInOk, uint32 InPartyIndex)
{
	for (uint32 i = 0; i < This->Listeners.GetSize(); ++i)
	{
		This->Listeners[i]->IGfEvent_PartyMemberOk(bInOk, InPartyIndex);
	}
}

void GfEventManager::CallPartyMembersOk(bool bInOk)
{
	for (uint32 i = 0; i < This->Listeners.GetSize(); ++i)
	{
		This->Listeners[i]->IGfEvent_PartyMembersOk(bInOk);
	}
}

void GfEventManager::CallItemAdd(uint32 InItemId, int32 InCount)
{
	for (uint32 i = 0; i < This->Listeners.GetSize(); ++i)
	{
		This->Listeners[i]->IGfEvent_ItemAdd(InItemId, InCount);
	}
}

void GfEventManager::CallEquipDriverAccessory(uint32 InDriverId, uint32 InSlotIndex)
{
	for (uint32 i = 0; i < This->Listeners.GetSize(); ++i)
	{
		This->Listeners[i]->IGfEvent_EquipDriverAccessory(InDriverId, InSlotIndex);
	}
}

void GfEventManager::CallEquipBladeOrb(uint32 InBladeId, uint32 InSlotIndex)
{
	for (uint32 i = 0; i < This->Listeners.GetSize(); ++i)
	{
		This->Listeners[i]->IGfEvent_EquipBladeOrb(InBladeId, InSlotIndex);
	}
}

void GfEventManager::CallEquipHanaSkill(uint32 InBladeId, uint32 InSlotIndex, bool bInEx)
{
	for (uint32 i = 0; i < This->Listeners.GetSize(); ++i)
	{
		This->Listeners[i]->IGfEvent_EquipHanaSkill(InBladeId, InSlotIndex, bInEx);
	}
}

void GfEventManager::CallEquipDriverOutfit(uint32 InDriverId)
{
	for (uint32 i = 0; i < This->Listeners.GetSize(); ++i)
	{
		This->Listeners[i]->IGfEvent_EquipDriverOutfit(InDriverId);
	}
}

void GfEventManager::CallEquipBladeOutfit(uint32 InBladeId)
{
	for (uint32 i = 0; i < This->Listeners.GetSize(); ++i)
	{
		This->Listeners[i]->IGfEvent_EquipBladeOutfit(InBladeId);
	}
}

void GfEventManager::CallMercenariesMissionState(uint32 InMissionId, GfMercenariesMissionState InState, GfMercenariesMissionState InPrevState)
{
	for (uint32 i = 0; i < This->Listeners.GetSize(); ++i)
	{
		This->Listeners[i]->IGfEvent_MercenariesMissionState(InMissionId, InState, InPrevState);
	}
}

void GfEventManager::CallDriverLevel(uint32 InDriverId, uint32 InLevel, uint32 InPrevLevel)
{
	for (uint32 i = 0; i < This->Listeners.GetSize(); ++i)
	{
		This->Listeners[i]->IGfEvent_DriverLevel(InDriverId, InLevel, InPrevLevel);
	}
}

void GfEventManager::CallDriverActivate(uint32 InDriverId, GfActivateType InPrevType, GfActivateType InType)
{
	for (uint32 i = 0; i < This->Listeners.GetSize(); ++i)
	{
		This->Listeners[i]->IGfEvent_DriverActivate(InDriverId, InPrevType, InType);
	}
}

void GfEventManager::CallBladeActivate(uint32 InBladeId, GfActivateType InPrevType, GfActivateType InType)
{
	for (uint32 i = 0; i < This->Listeners.GetSize(); ++i)
	{
		This->Listeners[i]->IGfEvent_BladeActivate(InBladeId, InPrevType, InType);
	}
}

void GfEventManager::CallBladeUnselect(uint32 InBladeId, bool bInEnable)
{
	for (uint32 i = 0; i < This->Listeners.GetSize(); ++i)
	{
		This->Listeners[i]->IGfEvent_BladeUnselect(InBladeId, bInEnable);
	}
}

void GfEventManager::CallBladeEnable(uint32 InBladeId)
{
	for (uint32 i = 0; i < This->Listeners.GetSize(); ++i)
	{
		This->Listeners[i]->IGfEvent_BladeEnable(InBladeId);
	}
}

void GfEventManager::CallGameObjEnter(GfObjHandle InObjHandle)
{
	for (uint32 i = 0; i < This->Listeners.GetSize(); ++i)
	{
		This->Listeners[i]->IGfEvent_GameObjEnter(InObjHandle);
	}
}

void GfEventManager::CallGameObjLeave(GfObjHandle InObjHandle)
{
	for (uint32 i = 0; i < This->Listeners.GetSize(); ++i)
	{
		This->Listeners[i]->IGfEvent_GameObjLeave(InObjHandle);
	}
}

void GfEventManager::CallPartyChange()
{
	for (uint32 i = 0; i < This->Listeners.GetSize(); ++i)
	{
		This->Listeners[i]->IGfEvent_PartyChange();
	}
}

void GfEventManager::CallBladeChange(GfObjHandle InObjHandle, uint32 InPrevIndex, uint32 InIndex)
{
	for (uint32 i = 0; i < This->Listeners.GetSize(); ++i)
	{
		This->Listeners[i]->IGfEvent_BladeChange(InObjHandle, InPrevIndex, InIndex);
	}
}

void GfEventManager::CallPlayEvent(GfEventType InType, uint32 InEventId)
{
	for (uint32 i = 0; i < This->Listeners.GetSize(); ++i)
	{
		This->Listeners[i]->IGfEvent_PlayEvent(InType, InEventId);
	}
}

void GfEventManager::CallPause(GfPauseFlags InRemovedFlags, GfPauseFlags InAddedFlags)
{
	for (uint32 i = 0; i < This->Listeners.GetSize(); ++i)
	{
		This->Listeners[i]->IGfEvent_Pause(InRemovedFlags, InAddedFlags);
	}
}

void GfEventManager::CallLayerPause(GfObjLayer InLayer, bool bInPause)
{
	for (uint32 i = 0; i < This->Listeners.GetSize(); ++i)
	{
		This->Listeners[i]->IGfEvent_LayerPause(InLayer, bInPause);
	}
}

void GfEventManager::CallCameraControl(bool bInTargetLock)
{
	for (uint32 i = 0; i < This->Listeners.GetSize(); ++i)
	{
		This->Listeners[i]->IGfEvent_CameraControl(bInTargetLock);
	}
}

void GfEventManager::CallTargetChange(GfObjHandle InObjHandle)
{
	for (uint32 i = 0; i < This->Listeners.GetSize(); ++i)
	{
		This->Listeners[i]->IGfEvent_TargetChange(InObjHandle);
	}
}

void GfEventManager::CallTargetAccess(GfObjHandle InObjHandle)
{
	for (uint32 i = 0; i < This->Listeners.GetSize(); ++i)
	{
		This->Listeners[i]->IGfEvent_TargetAccess(InObjHandle);
	}
}

void GfEventManager::CallMapJump(GfEventType InType, const GfMapJumpEventParams& InParams)
{
	for (uint32 i = 0; i < This->Listeners.GetSize(); ++i)
	{
		This->Listeners[i]->IGfEvent_MapJump(InType, InParams);
	}
}

void GfEventManager::CallBattleStart()
{
	for (uint32 i = 0; i < This->Listeners.GetSize(); ++i)
	{
		This->Listeners[i]->IGfEvent_BattleStart();
	}
}

void GfEventManager::CallBattleEnd()
{
	for (uint32 i = 0; i < This->Listeners.GetSize(); ++i)
	{
		This->Listeners[i]->IGfEvent_BattleEnd();
	}
}

void GfEventManager::CallScenarioFlagChange(uint32 InValue, uint32 InPrevValue)
{
	for (uint32 i = 0; i < This->Listeners.GetSize(); ++i)
	{
		This->Listeners[i]->IGfEvent_ScenarioFlagChange(InValue, InPrevValue);
	}
}

void GfEventManager::CallSalvageStateChange(GfSalvageStateType InType)
{
	for (uint32 i = 0; i < This->Listeners.GetSize(); ++i)
	{
		This->Listeners[i]->IGfEvent_SalvageStateChange(InType);
	}
}

void GfEventManager::CallGameMapModel(GfObjHandle InObjHandle, bool bInCreate)
{
	for (uint32 i = 0; i < This->Listeners.GetSize(); ++i)
	{
		This->Listeners[i]->IGfEvent_GameMapModel(InObjHandle, bInCreate);
	}
}

void GfEventManager::CallWeatherChange(GfWeatherType InWeatherType, GfWeatherType InPrevWeatherType)
{
	for (uint32 i = 0; i < This->Listeners.GetSize(); ++i)
	{
		This->Listeners[i]->IGfEvent_WeatherChange(InWeatherType, InPrevWeatherType);
	}
}

void GfEventManager::CallTimeRangeChange(GfTimeRange InTimeRange)
{
	for (uint32 i = 0; i < This->Listeners.GetSize(); ++i)
	{
		This->Listeners[i]->IGfEvent_TimeRangeChange(InTimeRange);
	}
}

void GfEventManager::CallExecState(GfExecState InState)
{
	for (uint32 i = 0; i < This->Listeners.GetSize(); ++i)
	{
		This->Listeners[i]->IGfEvent_ExecState(InState);
	}
}

GfEventManager::GfEventManager()
{
}

GfEventManager::~GfEventManager()
{
}
