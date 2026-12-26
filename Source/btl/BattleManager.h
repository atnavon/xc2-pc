#pragma once

#include "btl.h"

#include "gf/GfSingleton.h"
#include "gf/IGfEvent.h"

MM_NAMESPACE(btl)

class BattleManager : public GfSingleton<btl::BattleManager>, public IGfEvent
{
public:
	static void Update(const fw::UpdateInfo& InUpdateInfo);
	static void PostUpdate(const fw::UpdateInfo& InUpdateInfo);
	static void PreUpdate(const fw::UpdateInfo& InUpdateInfo);
	static bool CheckGameOver(const fw::UpdateInfo& InUpdateInfo);
	static void CheckBattle();
	static void CheckInBattle();
	static void CheckInBattleCharacter(GfObjHandle InObjHandle, bool bInIgnoreLanding);
	static void CheckTargetMode();
	static void NotifyQuestTask(uint32 InTaskId);

	BattleManager();
	virtual ~BattleManager() override;
	virtual void IGfEvent_MapJump(GfEventType InType, const GfMapJumpEventParams& InParams) override;

private:
	bool bMapJumpClear = true;
	bool bEnemyWinVoicePlay = false;
	bool bPendingDeadSequence = false;
	float RescueGameOverElapsed = 0.0f;
};

MM_NAMESPACE_END()
