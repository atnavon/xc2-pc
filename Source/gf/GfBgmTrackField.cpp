#include "GfBgmTrackField.h"

#include "GfFieldBgm.h"

GfBgmTrackField::GfBgmTrackField()
	: GfBgmTrack(false)
{
	AddFader(GfBgmFaderTitle, 1.0f, 1.0f, true);
	AddFader(GfBgmFaderStop, 1.0f, 1.0f, true);
	AddFader(GfBgmFaderCondition, 4.0f, 4.0f, true);
	AddFader(GfBgmFaderMapMatch, 4.0f, 4.0f, true);
	AddFader(GfBgmFaderBattle, 2.0f, 2.0f, false);
	AddFader(GfBgmFaderLeaveGame, 1.0f, 1.0f, true);
	AddFader(GfBgmFaderGimmick, 1.0f, 1.0f, true);
	AddFader(GfBgmFaderEnableEventBgm, 2.0f, 2.0f, true);
	AddFader(GfBgmFaderBattleDead, 2.0f, 2.0f, true);
	AddFader(GfBgmFaderBattleEvent, 2.0f, 2.0f, true);
}

GfBgmTrackField::~GfBgmTrackField()
{
}

void GfBgmTrackField::Update(const fw::UpdateInfo& InUpdateInfo)
{
	uint32 MapBgmConditionId = GfFieldBgm::GetMapBgmConditionId();

	if (BgmConditionId != MapBgmConditionId)
	{
		PlayWithFadeOut(MapBgmConditionId);
	}

	GfBgmTrack::Update(InUpdateInfo);
}
