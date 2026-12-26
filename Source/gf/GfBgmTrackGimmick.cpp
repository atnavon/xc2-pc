#include "GfBgmTrackGimmick.h"

#include "GfFieldBgm.h"

GfBgmTrackGimmick::GfBgmTrackGimmick()
	: GfBgmTrack(false)
{
	AddFader(GfBgmFaderTitle, 1.0f, 1.0f, true);
	AddFader(GfBgmFaderStop, 1.0f, 1.0f, true);
	AddFader(GfBgmFaderCondition, 4.0f, 4.0f, true);
	AddFader(GfBgmFaderGimmickMatch, 4.0f, 4.0f, true);
	AddFader(GfBgmFaderBattle, 2.0f, 2.0f, false);
	AddFader(GfBgmFaderLeaveGame, 1.0f, 1.0f, true);
	AddFader(GfBgmFaderEnableEventBgm, 2.0f, 2.0f, true);
	AddFader(GfBgmFaderBattleDead, 2.0f, 2.0f, true);
	AddFader(GfBgmFaderBattleEvent, 2.0f, 2.0f, true);
}

GfBgmTrackGimmick::~GfBgmTrackGimmick()
{
}

void GfBgmTrackGimmick::Update(const fw::UpdateInfo& InUpdateInfo)
{
	uint32 GimmickBgmConditionId = GfFieldBgm::GetGimmickBgmConditionId();

	if (BgmConditionId != GimmickBgmConditionId)
	{
		PlayWithFadeOut(GimmickBgmConditionId);
	}

	GfBgmTrack::Update(InUpdateInfo);
}
