#include "GfBgmTrackEvent.h"

#include "GfBgmTrackBossBattle.h"
#include "GfBgmTrackField.h"
#include "GfBgmTrackGimmick.h"
#include "GfFieldBgm.h"
#include "GfGameManager.h"
#include "GfGameScene.h"
#include "GfManager.h"

GfBgmTrackEvent::GfBgmTrackEvent()
	: GfBgmTrack(false)
{
}

GfBgmTrackEvent::~GfBgmTrackEvent()
{
}

void GfBgmTrackEvent::Update(const fw::UpdateInfo& InUpdateInfo)
{
	CheckStopByHandOver();

	if (IsPlaying())
	{
		UpdatePlaying(InUpdateInfo);
	}
	else
	{
		if (GfEventBgm::IsEnable() or GfEventBgm::GetPlayParams().bTakeOver)
		{
			BeginPlay();
		}
	}

	GfBgmTrack::Update(InUpdateInfo);
}

void GfBgmTrackEvent::BeginPlay()
{
	const GfEventBgmParams& PlayParams = GfEventBgm::GetPlayParams();

	ClearFaders();

	AddFader(GfBgmFaderStop, 1.0f, 20.0f, true);
	AddFader(GfBgmFaderLeaveGame, 1.0f, 99.0f, true);
	AddFader(GfBgmFaderDeadSequence, 2.0f, 99.0f, true);

	float EventFadeOutDuration = 0.5f;
	float EventFadeInDuration = 0.5f;

	if (PlayParams.bFadeOut)
	{
		EventFadeOutDuration = PlayParams.FadeOutDuration;
	}

	if (PlayParams.bFadeIn)
	{
		EventFadeInDuration = PlayParams.FadeInDuration;
	}

	AddFader(GfBgmFaderDisableEventBgm, EventFadeOutDuration, EventFadeInDuration, true);

	mm::Str64 PlayPath;

	if (PlayParams.bTakeOver)
	{
		if (GfBgmTrack* Track = GfFieldBgm::GetPlayingTrack())
		{
			if (Track != this)
			{
				Copy(*Track);

				Params = PlayParams;

				GetBgmPath(PlayPath);

				if (not PlayPath.IsEmpty())
				{
					BgmConditionId = 0;

					GfEventBgm::SetTakeOverPath(PlayPath);
				}
			}
		}
	}

	if (PlayPath.IsEmpty())
	{
		PlayPath = PlayParams.Path;
	}

	if (PlayParams.bVolume)
	{
		BaseVolume = PlayParams.Volume;
	}

	StartTime = PlayParams.StartTime;

	if (not PlayPath.IsEmpty())
	{
		if (Path == PlayPath)
		{
			return;
		}

		if (Params.OvertimeDuration < 0.0f)
		{
			GfEventBgm::SetFadeOutVolume();

			return;
		}

		Path = PlayPath;
	}

	if (GfGameManager::IsFullscreenMenu() and not GfManager::IsExecModeTheater())
	{
		Category = fw::SoundCategory_System;
	}
	else
	{
		Category = fw::SoundCategory_EventBgm;
	}

	Play(PlayPath);

	Params = PlayParams;
}

void GfBgmTrackEvent::UpdatePlaying(const fw::UpdateInfo& InUpdateInfo)
{
	const GfEventBgmParams& PlayParams = GfEventBgm::GetPlayParams();

	if (PlayParams.bVolume)
	{
		BaseVolume = PlayParams.Volume;
	}

	if (Params.Path == PlayParams.Path)
	{
		if (not bAnyPlaying and GfEventBgm::IsPlay())
		{
			GfEventBgm::SetFadeOutVolume();
		}
	}
	else
	{
		float FadeOutDuration;

		if (GfManager::IsExecModeTheater() and PlayParams.bFadeOut and PlayParams.bHandOver)
		{
			FadeOutDuration = 1.0f;
		}
		else if (Params.bFadeOut)
		{
			FadeOutDuration = Params.FadeOutDuration;
		}
		else
		{
			FadeOutDuration = 0.5f;
		}

		Stop(FadeOutDuration);
	}

	if (Params.OvertimeDuration > 0.0f and not GfGameManager::IsEvent(false))
	{
		Params.OvertimeDuration -= InUpdateInfo.ElapsedGameTime;

		if (Params.OvertimeDuration <= 0.0f)
		{
			Params.OvertimeDuration = 0.0f;

			GfEventBgm::SetFadeOutVolume();
		}
	}
}

void GfBgmTrackEvent::CancelOvertime()
{
	Params.OvertimeDuration = 0.0f;
}

void GfBgmTrackEvent::CheckStopByHandOver()
{
	if (not GfEventBgm::GetPlayParams().bHandOver)
	{
		return;
	}

	if (not IsPlaying())
	{
		return;
	}

	if (GfManager::IsExecModeTheater())
	{
		return;
	}

	uint32 FieldBgmConditionId;
	uint32 FieldBranchIndex;
	uint32 FieldBgmId;

	if (GfFieldBgm::GetFieldBgmInfo(Branches[0].Path, FieldBgmConditionId, FieldBranchIndex, FieldBgmId))
	{
		if (FieldBgmConditionId == GfFieldBgm::GetMapBgmConditionId())
		{
			GfBgmTrackField::Get().Copy(*this, FieldBgmConditionId, FieldBranchIndex, FieldBgmId);
			GfBgmTrackField::Get().SetCategoryApply(fw::SoundCategory_Bgm);

			return;
		}
		else if (FieldBgmConditionId == GfFieldBgm::GetGimmickBgmConditionId())
		{
			GfBgmTrackGimmick::Get().Copy(*this, FieldBgmConditionId, FieldBranchIndex, FieldBgmId);
			GfBgmTrackGimmick::Get().SetCategoryApply(fw::SoundCategory_Bgm);

			return;
		}
	}

	bool bWasSilent = IsSilentPlay(Branches[0]);

	GfBgmTrackBossBattle::Get().Copy(*this);
	GfBgmTrackBossBattle::Get().SetCategoryApply(fw::SoundCategory_Bgm);

	if (bWasSilent)
	{
		GfBgmTrackBossBattle::Get().Stop(0.0f);
	}
	else
	{
		GfGameScene::Get().SetForceBossBattleBgm(true);
	}
}

void GfBgmTrackEvent::Event_PlayEvent(GfEventType InType, uint32 InEventId)
{
	switch (InType)
	{
		case GfEventType_EventSequenceEnd:
		{
			Path.Clear();

			break;
		}
	}
}
