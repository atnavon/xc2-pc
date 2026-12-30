#pragma once

#include "gf.h"

#include "GfSingleton.h"

#include "mm/InlineVector.h"

MM_NAMESPACE(gf)

class GfEventManager : public GfSingleton<GfEventManager>
{
public:
	static void AddListener(IGfEvent* InListener);
	static void RemoveListener(IGfEvent* InListener);
	static void CallOpenMainMenu();
	static void CallOpenPortal();
	static void CallChangeGameDifficulty();
	static void CallPartyMover(GfObjHandle InObjHandle, bool bInEnable);
	static void CallBuy(uint32 InItemId, uint32 InCount, uint32 InShopId);
	static void CallReleaseDriverArts(uint32 InDriverId, uint32 InArtsId, bool bInPopup);
	static void CallHikariCurrent(bool bInEnable);
	static void CallPartyReturnFieldState(uint32 InPartyIndex);
	static void CallPlayerControl(GfEventType InType);
	static void CallGameState(GfGameStateType InPrevState, GfGameStateType InState);
	static void CallPartyLeaderChange(GfObjHandle InObjHandle);
	static void CallSwapFormation(uint32 InFormationIndex1, uint32 InFormationIndex2);
	static void CallPartyMemberOk(bool bInOk, uint32 InPartyIndex);
	static void CallPartyMembersOk(bool bInOk);
	static void CallItemAdd(uint32 InItemId, int32 InCount);
	static void CallEquipDriverAccessory(uint32 InDriverId, uint32 InSlotIndex);
	static void CallEquipBladeOrb(uint32 InBladeId, uint32 InSlotIndex);
	static void CallEquipHanaSkill(uint32 InBladeId, uint32 InSlotIndex, bool bInEx);
	static void CallEquipDriverOutfit(uint32 InDriverId);
	static void CallEquipBladeOutfit(uint32 InBladeId);
	static void CallMercenariesMissionState(uint32 InMissionId, GfMercenariesMissionState InState, GfMercenariesMissionState InPrevState);
	static void CallDriverLevel(uint32 InDriverId, uint32 InLevel, uint32 InPrevLevel);
	static void CallDriverActivate(uint32 InDriverId, GfActivateType InPrevType, GfActivateType InType);
	static void CallBladeActivate(uint32 InBladeId, GfActivateType InPrevType, GfActivateType InType);
	static void CallBladeUnselect(uint32 InBladeId, bool bInEnable);
	static void CallBladeEnable(uint32 InBladeId);
	static void CallGameObjEnter(GfObjHandle InObjHandle);
	static void CallGameObjLeave(GfObjHandle InObjHandle);
	static void CallPartyChange();
	static void CallBladeChange(GfObjHandle InObjHandle, uint32 InPrevIndex, uint32 InIndex);
	static void CallPlayEvent(GfEventType InType, uint32 InEventId);
	static void CallPause(GfPauseFlags InRemovedFlags, GfPauseFlags InAddedFlags);
	static void CallLayerPause(GfObjLayer InLayer, bool bInPause);
	static void CallCameraControl(bool bInTargetLock);
	static void CallTargetChange(GfObjHandle InObjHandle);
	static void CallTargetAccess(GfObjHandle InObjHandle);
	static void CallMapJump(GfEventType InType, const GfMapJumpEventParams& InParams);
	static void CallBattleStart();
	static void CallBattleEnd();
	static void CallScenarioFlagChange(uint32 InValue, uint32 InPrevValue);
	static void CallSalvageStateChange(GfSalvageStateType InType);
	static void CallGameMapModel(GfObjHandle InObjHandle, bool bInCreate);
	static void CallWeatherChange(GfWeatherType InWeatherType, GfWeatherType InPrevWeatherType);
	static void CallTimeRangeChange(GfTimeRange InTimeRange);
	static void CallExecState(GfExecState InState);

	GfEventManager();
	virtual ~GfEventManager() override;

private:
	mm::InlineVector<IGfEvent*, 32> Listeners;
};

MM_NAMESPACE_END()
