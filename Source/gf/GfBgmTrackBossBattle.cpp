#include "GfBgmTrackBossBattle.h"

#include "GfFieldBgm.h"
#include "GfGameScene.h"

GfBgmTrackBossBattle::GfBgmTrackBossBattle()
	: GfBgmTrack(true)
{
	AddFader(GfBgmFaderStop, 1.0f, 1.0f, true);
	AddFader(GfBgmFaderBossCondition, 4.0f, 4.0f, true);
	AddFader(GfBgmFaderNotBattleBoss, 2.0f, 8.0f, false);
	AddFader(GfBgmFaderOCG, 2.0f, 2.0f, true);
	AddFader(GfBgmFaderNotBattle, 2.0f, 2.0f, true);
	AddFader(GfBgmFaderLeaveGame, 1.0f, 1.0f, true);
	AddFader(GfBgmFaderDeadSequence, 2.0f, 99.0f, true);
	AddFader(GfBgmFaderEnableEventBgm, 2.0f, 2.0f, true);

	Play(GfFieldBgm::GetBossBattleBgmConditionId());
}

GfBgmTrackBossBattle::~GfBgmTrackBossBattle()
{
}

void GfBgmTrackBossBattle::Update(const fw::UpdateInfo& InUpdateInfo)
{
	uint32 BossBattleBgmConditionId = GfFieldBgm::GetBossBattleBgmConditionId();

	if (BossBattleBgmConditionId)
	{
		if (BgmConditionId != BossBattleBgmConditionId)
		{
			if (BgmConditionId)
			{
				Stop(2.0f);
			}

			Play(BossBattleBgmConditionId);

			if (BossBattleBgmConditionId == 85)
			{
				GfGameScene::SetForceBossBattleBgm(false);
			}
		}
	}

	GfBgmTrack::Update(InUpdateInfo);

	if (GfGameScene::IsForceBossBattleBgm() and not IsPlaying())
	{
		GfGameScene::SetForceBossBattleBgm(false);
	}
}
