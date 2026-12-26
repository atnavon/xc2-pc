#pragma once

#include "gf.h"

#include "GfSingleton.h"
#include "IGfEvent.h"
#include "IGfObjListener.h"

MM_NAMESPACE(gf)

class GfFieldManager : public GfSingleton<GfFieldManager>, public IGfEvent
{
public:
	static void Update(const fw::UpdateInfo& InUpdateInfo);
	static void Clear();
	static void SetupGame();
	static void DestroyObj();
	static bool ExecMapScript();
	static void DestroyMapScript();
	static void SetLandmarkPoint(uint32 InMapJumpId, const mm::Vec3& InPosition, float InRotation);
	static fw::EffectPack* GetEffectPack();
	static ui::Str GetMapName();
	static ui::Str GetLandmarkName();
	static uint32 GetLandmarkMapJumpId();
	static const mm::Vec3& GetLandmarkPosition();
	static float GetLandmarkRotation();
	static float GetEnemyBalloonRadius();
	static bool IsExecMapScriptBusy();
	static bool IsDestroyMapScriptBusy();
	static bool IsExistDestroyObj();

	GfFieldManager();
	virtual ~GfFieldManager() override;
	virtual void IGfEvent_PlayEvent(GfEventType InType, uint32 InEventId) override;
	virtual void IGfEvent_Pause(GfPauseFlags InRemovedFlags, GfPauseFlags InAddedFlags) override;
	virtual void IGfEvent_MapJump(GfEventType InType, const GfMapJumpEventParams& InParams) override;
	virtual void IGfEvent_BattleEnd() override;
	virtual void IGfEvent_GameMapModel(GfObjHandle InObjHandle, bool bInCreate) override;

private:
	float EnemyBalloonRadius = 0.0f;
};

MM_NAMESPACE_END()
