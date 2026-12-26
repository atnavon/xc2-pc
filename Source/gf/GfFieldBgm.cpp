#include "GfFieldBgm.h"

#include "GfBdat_FLD_maplist.h"
#include "GfBdat_RSC_BgmCondition.h"
#include "GfBdat_RSC_BgmList.h"
#include "GfBgmTrackBattle.h"
#include "GfBgmTrackBossBattle.h"
#include "GfBgmTrackEvent.h"
#include "GfBgmTrackField.h"
#include "GfBgmTrackGimmick.h"
#include "GfGameManager.h"
#include "GfPauseManager.h"
#include "IGfEvent.h"

#include "bdat/Sheet.h"

#include "mm/Path.h"

void GfFieldBgm::Clear()
{
	for (GfBgmTrack* Track : This->Tracks)
	{
		Track->Destroy();
	}
}

void GfFieldBgm::Update(const fw::UpdateInfo& InUpdateInfo)
{
	UpdateBattle(InUpdateInfo);
	UpdateGimmick(InUpdateInfo);

	if (not This->bMapJump)
	{
		for (GfBgmTrack* Track : This->Tracks)
		{
			Track->Update(InUpdateInfo);
		}
	}
}

void GfFieldBgm::Event_Pause(GfPauseFlags InRemovedFlags, GfPauseFlags InAddedFlags)
{
	if (not (InRemovedFlags & GfPauseFlag_EventSe) and (InAddedFlags & GfPauseFlag_EventSe))
	{
		for (GfBgmTrack* Track : This->Tracks)
		{
			Track->SetPause(true);
		}
	}
	else if ((InRemovedFlags & GfPauseFlag_EventSe) and not (InAddedFlags & GfPauseFlag_EventSe))
	{
		for (GfBgmTrack* Track : This->Tracks)
		{
			Track->SetPause(false);
		}
	}
}

void GfFieldBgm::UpdateBattle(const fw::UpdateInfo& InUpdateInfo)
{
	if (This->BossBattleBgmConditionId
		and This->BossBattleBgmConditionId != UINT8_MAX
		and not GfBgmTrackBossBattle::Get().IsPlaying()
		and not GfPauseManager::IsPause(GfPauseFlag_Play | GfPauseFlag_GameSe | GfPauseFlag_Time | GfPauseFlag_Menu))
	{
		This->BossBattleBgmElapsed += ml::TimeToFrame(InUpdateInfo.ElapsedRealTime);

		if (This->BossBattleBgmElapsed >= 299.0f)
		{
			This->BossBattleBgmConditionId = 0;
			This->BossBattleBgmElapsed = 0.0f;
		}
	}
}

void GfFieldBgm::UpdateGimmick(const fw::UpdateInfo& InUpdateInfo)
{
	This->PendingGimmickBgmRemaining -= ml::TimeToFrame(InUpdateInfo.ElapsedRealTime);

	if (This->PendingGimmickBgmRemaining <= 0.0f and This->PendingGimmickBgmConditionId != NO_INDEX)
	{
		This->GimmickBgmConditionId = This->PendingGimmickBgmConditionId;
		This->PendingGimmickBgmConditionId = NO_INDEX;
	}
}

void GfFieldBgm::PlayForEventTheater(const char* InPath)
{
	GfBgmTrackField::Get().PlayForEventTheater(InPath);
}

void GfFieldBgm::SetPause(bool bInPause)
{
	for (GfBgmTrack* Track : This->Tracks)
	{
		Track->SetPause(bInPause);
	}
}

void GfFieldBgm::SetForceStop(bool bInEnable)
{
	This->bForceStop = bInEnable;
}

void GfFieldBgm::SetBattleBgm(uint32 InBgmConditionId)
{
	if (not InBgmConditionId)
	{
		This->BattleBgmConditionId = 0;
		This->BossBattleBgmConditionId = 0;
	}
	else if (RSC_BgmCondition_Priority(InBgmConditionId) > 1)
	{
		if (GfBgmTrackBattle::Get().GetBgmConditionId() == InBgmConditionId)
		{
			This->BossBattleBgmConditionId = 0;
		}
		else
		{
			This->BossBattleBgmConditionId = InBgmConditionId;
			This->BossBattleBgmElapsed = 0.0f;
		}
	}
	else
	{
		This->BattleBgmConditionId = InBgmConditionId;
		This->BossBattleBgmConditionId = 0;
	}
}

void GfFieldBgm::SetGimmickBgm(uint32 InBgmConditionId)
{
	if (not InBgmConditionId and This->PendingGimmickBgmConditionId)
	{
		This->PendingGimmickBgmRemaining = 30.0f;
	}

	This->PendingGimmickBgmConditionId = InBgmConditionId;
}

bool GfFieldBgm::GetFieldBgmInfo(const char* InPath, uint32& OutBgmConditionId, uint32& OutConditionIndex, uint32& OutBgmId)
{
	OutBgmConditionId = 0;

	mm::Str64 FileName = mm::Path::FindFileName(InPath);

	FileName.Append(".wav");

	for (uint32 IterBgmConditionId : RSC_BgmCondition)
	{
		for (uint32 i = 0; i < GF_BGM_TRACK_BRANCH_MAX; ++i)
		{
			if (uint32 BgmId = RSC_BgmCondition_BgmID(IterBgmConditionId, i))
			{
				if (mm::String::Equals(FileName, RSC_BgmList_filename(BgmId)))
				{
					OutBgmConditionId = IterBgmConditionId;
					OutConditionIndex = i;
					OutBgmId = BgmId;

					goto end;
				}
			}
		}
	}

end:
	if (not OutBgmConditionId)
	{
		return false;
	}

	static constexpr uint32 FieldBgmConditionIds[] =
	{
		2, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 45, 46, 47, 48, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61,
	};

	return mm::Algo::IndexOf(FieldBgmConditionIds, OutBgmConditionId) != NO_INDEX;
}

void GfFieldBgm::Event_PlayEvent(GfEventType InType, uint32 InEventId)
{
	if (GfBgmTrackEvent* EventTrack = GfBgmTrackEvent::GetPtr())
	{
		EventTrack->Event_PlayEvent(InType, InEventId);
	}
}

void GfFieldBgm::Event_MapJump(GfEventType InType, const GfMapJumpEventParams& InParams)
{
	switch (InType)
	{
		case GfEventType_MapJumpStart:
		{
			if (InParams.MapJumpType == GfMapJumpType_PlayerDead)
			{
				This->bPlayerDeadMapJump = true;
			}

			This->bMapJump = true;

			break;
		}
		case GfEventType_MapJumpFadeIn:
		{
			if (InParams.MapJumpType == GfMapJumpType_PlayerDead)
			{
				This->bPlayerDeadMapJump = false;
			}

			This->bMapJump = false;

			break;
		}
	}
}

void GfFieldBgm::Event_BattleEnd()
{
	This->BossBattleBgmConditionId = 0;
	This->BattleBgmConditionId = 0;
}

GfBgmTrack* GfFieldBgm::GetPlayingTrack()
{
	GfBgmTrack* BestTrack = nullptr;
	float BestVolume = 0.0f;

	for (GfBgmTrack* Track : This->Tracks)
	{
		if (Track->IsPlaying())
		{
			float Volume = Track->GetVolume();

			if (BestVolume < Volume)
			{
				BestTrack = Track;
				BestVolume = Volume;
			}
		}
	}

	return BestTrack;
}

uint32 GfFieldBgm::GetMapBgmConditionId()
{
	if (uint32 MapId = GfGameManager::GetMapId())
	{
		return FLD_maplist_bgm_cndID(MapId);
	}

	return 0;
}

uint32 GfFieldBgm::GetGimmickBgmConditionId()
{
	return This->GimmickBgmConditionId;
}

uint32 GfFieldBgm::GetBattleBgmConditionId()
{
	return This->BattleBgmConditionId;
}

uint32 GfFieldBgm::GetBossBattleBgmConditionId()
{
	return This->BossBattleBgmConditionId;
}

bool GfFieldBgm::IsForceStop()
{
	return This->bForceStop;
}

bool GfFieldBgm::IsPlayerDeadMapJump()
{
	return This->bPlayerDeadMapJump;
}

bool GfFieldBgm::IsBossBgmCopy()
{
	return GfBgmTrackBossBattle::Get().IsCopy();
}

GfFieldBgm::GfFieldBgm()
{
	Tracks.Add(mm::New<GfBgmTrackField>(MM_TAG_ALLOC(GfMem_Initial)));
	Tracks.Add(mm::New<GfBgmTrackBattle>(MM_TAG_ALLOC(GfMem_Initial)));
	Tracks.Add(mm::New<GfBgmTrackBossBattle>(MM_TAG_ALLOC(GfMem_Initial)));
	Tracks.Add(mm::New<GfBgmTrackGimmick>(MM_TAG_ALLOC(GfMem_Initial)));
	Tracks.Add(mm::New<GfBgmTrackEvent>(MM_TAG_ALLOC(GfMem_Initial)));
}

GfFieldBgm::~GfFieldBgm()
{
	for (GfBgmTrack* Track : Tracks)
	{
		mm::Delete(GfMem_Initial, Track);
	}
}
