#include "GfBgmTrackBattle.h"

#include "GfFieldBgm.h"

GfBgmTrackBattle::GfBgmTrackBattle()
	: GfBgmTrack(true)
{
	AddFader(GfBgmFaderStop, 1.0f, 1.0f, true);
	AddFader(GfBgmFaderCondition, 4.0f, 4.0f, true);
	AddFader(GfBgmFaderBattleBoss, 2.0f, 8.0f, false);
	AddFader(GfBgmFaderNotBattle, 2.0f, 2.0f, true);
	AddFader(GfBgmFaderLeaveGame, 1.0f, 1.0f, true);
	AddFader(GfBgmFaderDeadSequence, 2.0f, 99.0f, true);
	AddFader(GfBgmFaderEnableEventBgm, 2.0f, 2.0f, true);

	bKeepBgmConditionIdOnStop = true;

	Play(GfFieldBgm::GetBattleBgmConditionId());
}

GfBgmTrackBattle::~GfBgmTrackBattle()
{
}

void GfBgmTrackBattle::Update(const fw::UpdateInfo& InUpdateInfo)
{
	uint32 BattleBgmConditionId = GfFieldBgm::GetBattleBgmConditionId();

	if (BgmConditionId != BattleBgmConditionId)
	{
		Play(BattleBgmConditionId);
	}

	GfBgmTrack::Update(InUpdateInfo);
}
