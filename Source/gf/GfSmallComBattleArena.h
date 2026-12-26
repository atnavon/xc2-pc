#pragma once

#include "gf.h"

#include "GfSmallCom.h"

MM_NAMESPACE(gf)

enum GfSmallComBattleArenaType : uint8
{
	GfSmallComBattleArenaType_Win,
	GfSmallComBattleArenaType_Lose,
	GfSmallComBattleArenaType_LoseStart,
	GfSmallComBattleArenaType_GiveUp,
	GfSmallComBattleArenaType_Retry,
};

class GfSmallComBattleArena : public GfSmallCom
{
public:
	static GfSmallComHandle CreateWin();
	static GfSmallComHandle CreateLoseStart();
	static GfSmallComHandle CreateLose();
	static GfSmallComHandle CreateGiveUp();
	static GfSmallComHandle CreateRetry();
	static void PlayAfterVoice(uint32 InTreasureBoxCount);
	static GfVoiceHandle PlayReturnVoice(bool bInWin);

	explicit GfSmallComBattleArena(GfSmallComBattleArenaType InEventType);
	virtual bool Update(const fw::UpdateInfo& InUpdateInfo) override;

private:
	GfSmallComBattleArenaType EventType;
};

MM_NAMESPACE_END()
