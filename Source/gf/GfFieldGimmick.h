#pragma once

#include "gf.h"

#include "GfGmkLocatorAtlas.h"
#include "GfMobSlotManager.h"
#include "GfSingleton.h"
#include "IGfEvent.h"

#include "gmk/AccManager.h"
#include "gmk/DmgPhantomManager.h"
#include "gmk/DoorPhantomManager.h"
#include "gmk/Manager.h"
#include "gmk/SeManager.h"

MM_NAMESPACE(gf)

class GfFieldGimmick : public GfSingleton<GfFieldGimmick>, public IGfEvent
{
public:
	static void Update(const fw::UpdateInfo& InUpdateInfo);
	static void CreateGmkSet(uint32 InMapId);
	static void DisposeGmkSet(uint32 InMapId);
	static void StartGmkPopWait();
	static void EndGmkPopWait();
	static uint32 GetGmkSetId(uint32 InMapId);
	static bool IsGmkSetReady();
	static bool IsGmkPopWaitEnable();
	static bool IsGmkPopWaiting();
	static bool IsMapJumpWithSaveData();
	static bool IsPointSavable();
	static GfGmkLocatorAtlas& GetLocatorAtlas();
	static GfMobSlotManager& GetMobSlotManager();
	static void GetVillageUnpopBladeIds(GfBladeIdList& InOutBladeIds);
	static uint32 SelectVillageUnpopBladeId(GfBladeIdList& InOutBladeIds);
	static uint32 GetActiveAntiBladeAreaId();
	static bool IsObjInsideDmgPhantom(GfObjHandle InObjHandle);

	GfFieldGimmick();
	virtual ~GfFieldGimmick() override;
	virtual void IGfEvent_BladeActivate(uint32 InBladeId, GfActivateType InPrevType, GfActivateType InType) override;
	virtual void IGfEvent_PlayEvent(GfEventType InType, uint32 InEventId) override;
	virtual void IGfEvent_MapJump(GfEventType InType, const GfMapJumpEventParams& InParams) override;

private:
	bool bDispNpc = true;
	bool bDispBattleChallengeReward = true;
	bool bPopWait = false;
	bool bPopWaitUpdated = false;
	bool bPopWaitCompleted = false;
	bool bMapJumpWithSaveData = false;
	bool bPointSavable = true;
	float PopWaitElapsed = 0.0f;
	gmk::Manager GmkManager;
	gmk::AccManager GmkAccManager;
	gmk::DoorPhantomManager GmkDoorPhantomManager;
	gmk::DmgPhantomManager GmkDmgPhantomManager;
	gmk::SeManager GmkSeManager;
	GfGmkLocatorAtlas GmkLocatorAtlas;
	GfMobSlotManager MobSlotManager;
};

MM_NAMESPACE_END()
