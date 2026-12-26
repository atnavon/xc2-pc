#include "GfBgmTrack.h"

#include "GfBdat_RSC_BgmCondition.h"
#include "GfBdat_RSC_BgmList.h"
#include "GfBgmTrackBossBattle.h"
#include "GfEventBgm.h"
#include "GfFieldBgm.h"
#include "GfGameCondition.h"
#include "GfGameManager.h"
#include "GfGameScene.h"
#include "GfManager.h"
#include "GfSoundManager.h"

#include "bdat/Sheet.h"

#include "event/SkipManager.h"

#include "mm/Path.h"

GfBgmTrack::GfBgmTrack(bool bInStartMaxVolume)
{
	bStartMaxVolume = bInStartMaxVolume;

	for (uint32 i = 0; i < GF_BGM_TRACK_BRANCH_MAX; ++i)
	{
		Branches[i].Index = i;
	}
}

GfBgmTrack::~GfBgmTrack()
{
}

void GfBgmTrack::Update(const fw::UpdateInfo& InUpdateInfo)
{
	if (CopyFadeVolume < 1.0f)
	{
		CopyFadeVolume = mm::Math::Min(CopyFadeVolume + InUpdateInfo.ElapsedGameTime / 5.0f, 1.0f);
	}

	bool bPlaying = false;
	float PlayVolume = 0.0f;

	for (GfBgmTrackBranch& Branch : Branches)
	{
		bool bStop = GetPlayVolume(PlayVolume, Branch, InUpdateInfo, bPlaying);

		if (Branch.SoundHandle)
		{
			if (StreamIsPlay(Branch))
			{
				if (PlayVolume > 0.0f and PlayVolume >= Branch.Volume)
				{
					bPlaying = true;
				}

				Branch.Volume = PlayVolume;

				if (bStop and PlayVolume <= 0.0f)
				{
					Stop(Branch, 0.0f);
				}
				else
				{
					float PrevVolume = Volume;

					StreamVolume(Branch);

					if (Volume > 0.0f)
					{
						if (GfSoundManager::IsPauseForBgmSuspend(Branch.SoundHandle))
						{
							GfSoundManager::SetPauseBgmSuspend(Branch.SoundHandle, false , 0.0f);
						}
					}
					else
					{
						if (PrevVolume > 0.0f)
						{
							GfSoundManager::SetPauseBgmSuspend(Branch.SoundHandle, true, 0.0f);
						}
					}
				}
			}
			else
			{
				Clear(Branch);
			}
		}
		else
		{
			if (not bPlaying and not bStop and PlayVolume > 0.0f and IsEnablePlay(Branch))
			{
				StreamPlay(Branch);

				if (not IsInvalidPlay(Branch))
				{
					if (bStartMaxVolume)
					{
						PlayVolume = 1.0f;
					}

					Branch.Volume = mm::Math::Max(Branch.Volume, PlayVolume);

					StreamVolume(Branch);

					bPlaying = true;
				}
				else
				{
					bPlaying = IsSilentPlay(Branch);
				}
			}
		}
	}

	bAnyPlaying = bPlaying;
}

void GfBgmTrack::Destroy()
{
	Stop(2.0f);

	Branches[0].Path.Clear();
	CopyFadeVolume = 1.0f;
	Volume = 1.0f;
	BaseVolume = 1.0f;
	Category = fw::SoundCategory_Bgm;
}

void GfBgmTrack::Clear()
{
	BgmConditionId = 0;
	Volume = 0.0f;

	for (GfBgmTrackBranch& Branch : Branches)
	{
		Clear(Branch);
	}
}

void GfBgmTrack::AddFader(GfBgmFaderCallback InCallback, float InFadeOutDuration, float InFadeInDuration, bool bInAllowStop)
{
	GfBgmFader& Fader = Faders.Add();

	Fader.Callback = InCallback;
	Fader.FadeOutDuration = InFadeOutDuration;
	Fader.FadeInDuration = InFadeInDuration;
	Fader.bAllowStop = bInAllowStop;
}

void GfBgmTrack::ClearFaders()
{
	Faders.Clear();
}

void GfBgmTrack::Copy(GfBgmTrack& InTrack)
{
	Stop(0.0f);

	BgmConditionId = InTrack.BgmConditionId;
	Volume = InTrack.Volume;
	CopyFadeVolume = InTrack.CopyFadeVolume;
	Branches = InTrack.Branches;
	bCopy = true;

	InTrack.CopyFadeVolume = 0.0f;

	if (not Branches[0].SoundHandle)
	{
		for (uint32 i = 1; i < GF_BGM_TRACK_BRANCH_MAX; ++i)
		{
			if (Branches[i].SoundHandle)
			{
				Copy(Branches[0], Branches[i]);
				Clear(Branches[i]);

				break;
			}
		}
	}

	if (not BgmConditionId and not Branches[0].Path.IsEmpty())
	{
		mm::Str64 FileName = mm::Path::FindFileName(Branches[0].Path);

		FileName.Append(".wav");

		uint32 BgmId = 0;

		for (uint32 IterBgmId : RSC_BgmList)
		{
			if (mm::String::Equals(FileName, RSC_BgmList_filename(IterBgmId)))
			{
				BgmId = IterBgmId;

				break;
			}
		}

		if (BgmId)
		{
			for (uint32 IterBgmConditionId : RSC_BgmCondition)
			{
				for (uint32 i = 0; i < GF_BGM_TRACK_BRANCH_MAX; ++i)
				{
					if (BgmId == RSC_BgmCondition_BgmID(IterBgmConditionId, i))
					{
						BgmConditionId = IterBgmConditionId;

						break;
					}
				}

				if (BgmConditionId)
				{
					break;
				}
			}
		}
	}

	SetCategoryApply(Category);

	InTrack.Clear();
}

void GfBgmTrack::Copy(GfBgmTrack& InTrack, uint32 InBgmConditionId, uint32 InBranchIndex, uint32 InBgmId)
{
	Stop(0.0f);

	BgmConditionId = InBgmConditionId;
	Volume = InTrack.Volume;
	CopyFadeVolume = InTrack.CopyFadeVolume;
	bAnyPlaying = true;

	InTrack.CopyFadeVolume = 0.0f;

	GfSoundHandle PlaySoundHandle;
	float PlayVolume = 0.0f;

	for (GfBgmTrackBranch& Branch : InTrack.Branches)
	{
		if (Branch.SoundHandle)
		{
			PlaySoundHandle = Branch.SoundHandle;
			PlayVolume = Branch.Volume;

			Branch.SoundHandle = GfSoundHandle();

			break;
		}
	}

	if (PlaySoundHandle)
	{
		Branches[InBranchIndex].BgmId = InBgmId;
		Branches[InBranchIndex].SoundHandle = PlaySoundHandle;
		Branches[InBranchIndex].Volume = PlayVolume;
	}

	SetCategoryApply(Category);

	InTrack.Clear();
}

void GfBgmTrack::Play(const char* InPath)
{
	Branches[0].Path = InPath;
}

void GfBgmTrack::PlayForEventTheater(const char* InPath)
{
	Branches[0].Path = InPath;
	Branches[0].Volume = 1.0f;
	bAnyPlaying = true;

	StreamPlay(Branches[0]);
	StreamVolume(Branches[0]);
}

void GfBgmTrack::Play(uint32 InBgmConditionId)
{
	if (BgmConditionId)
	{
		for (GfBgmTrackBranch& Branch : Branches)
		{
			if (Branch.Volume > 0.0f)
			{
				return;
			}
		}

		Stop(0.0f);
	}

	BgmConditionId = InBgmConditionId;
}

void GfBgmTrack::PlayWithFadeOut(uint32 InBgmConditionId)
{
	if (BgmConditionId)
	{
		Stop(4.0f);
	}

	BgmConditionId = InBgmConditionId;
}

void GfBgmTrack::Stop(float InFadeDuration)
{
	for (GfBgmTrackBranch& Branch : Branches)
	{
		Stop(Branch, InFadeDuration);
	}

	Volume = 0.0f;
	BaseVolume = 1.0f;

	if (not bKeepBgmConditionIdOnStop)
	{
		BgmConditionId = 0;
	}
}

void GfBgmTrack::SetPause(bool bInPause)
{
	bPause = bInPause;

	for (GfBgmTrackBranch& Branch : Branches)
	{
		SetPause(Branch, bInPause);
	}
}

void GfBgmTrack::SetCategoryApply(fw::SoundCategory InCategory)
{
	Category = InCategory;

	for (GfBgmTrackBranch& Branch : Branches)
	{
		if (Branch.SoundHandle)
		{
			GfSoundManager::SetCategory(Branch.SoundHandle, Category);
		}
	}
}

bool GfBgmTrack::GetPlayVolume(float& OutVolume, GfBgmTrackBranch& InBranch, const fw::UpdateInfo& InUpdateInfo, bool bInOtherPlaying)
{
	GfBgmFaderParams Params;

	Params.Track = this;
	Params.Branch = &InBranch;
	Params.DeltaTime = InUpdateInfo.ElapsedGameTime;

	OutVolume = InBranch.Volume;

	float VolumeDecrease = 0.0f;
	bool bStop = false;

	for (const GfBgmFader& Fader : Faders)
	{
		Params.Fader = &Fader;

		float Change = Fader.Callback(Params);

		if (bInOtherPlaying and Change > 0.0f)
		{
			Change = -Change;
		}

		if (Change < VolumeDecrease)
		{
			VolumeDecrease = Change;
			bStop = Fader.bAllowStop;
		}
	}

	if (VolumeDecrease < 0.0f)
	{
		OutVolume = mm::Math::Sat(OutVolume + VolumeDecrease);

		return bInOtherPlaying or bStop;
	}
	else
	{
		float VolumeIncrease = 0.0f;

		for (const GfBgmFader& Fader : Faders)
		{
			Params.Fader = &Fader;

			float Change = Fader.Callback(Params);

			if (Change > VolumeIncrease)
			{
				VolumeIncrease = Change;
			}
		}

		if (VolumeIncrease > 0.0f)
		{
			OutVolume = mm::Math::Sat(OutVolume + VolumeIncrease);
		}

		return false;
	}
}

uint32 GfBgmTrack::GetBgmId(uint32 InBgmConditionId, uint32 InBranchIndex) const
{
	uint32 Index = 0;

	for (uint32 i = 0; i < GF_BGM_TRACK_BRANCH_MAX; ++i)
	{
		if (uint32 BgmId = RSC_BgmCondition_BgmID(InBgmConditionId, i))
		{
			if (Index == InBranchIndex)
			{
				return BgmId;
			}

			Index++;
		}
	}

	return 0;
}

uint32 GfBgmTrack::GetConditionId(uint32 InBgmConditionId, uint32 InBranchIndex) const
{
	if (not InBgmConditionId)
	{
		return 0;
	}

	uint32 Index = 0;

	for (uint32 i = 0; i < GF_BGM_TRACK_BRANCH_MAX; ++i)
	{
		if (uint32 ConditionId = RSC_BgmCondition_Condition(InBgmConditionId, i))
		{
			if (Index == InBranchIndex)
			{
				return ConditionId;
			}

			Index++;
		}
	}

	return 0;
}

bool GfBgmTrack::GetBgmPath(mm::Str64& OutPath, uint32& OutBgmId, uint32 InBgmConditionId, uint32 InBranchIndex) const
{
	if (not InBgmConditionId)
	{
		return false;
	}

	OutBgmId = GetBgmId(InBgmConditionId, InBranchIndex);

	if (not OutBgmId)
	{
		return false;
	}

	const char* Path = RSC_BgmList_filename(OutBgmId);

	if (Path == mm::Path::FindFileName(Path))
	{
		OutPath = mm::Str64::Format("/stream/bgm/%s", Path);
	}
	else
	{
		OutPath = mm::Str64::Format("/stream/%s", Path);
	}

	return true;
}

bool GfBgmTrack::GetBgmPath(mm::Str64& OutPath)
{
	for (const GfBgmTrackBranch& Branch : Branches)
	{
		if (not Branch.Path.IsEmpty())
		{
			OutPath = Branch.Path;

			return true;
		}

		if (Branch.SoundHandle)
		{
			uint32 BgmId;

			if (GetBgmPath(OutPath, BgmId, BgmConditionId, Branch.Index))
			{
				return true;
			}
		}
	}

	return false;
}

void GfBgmTrack::Stop(GfBgmTrackBranch& InBranch, float InFadeDuration)
{
	if (InBranch.SoundHandle)
	{
		if (InFadeDuration > 1.0f)
		{
			if (GfManager::IsExecModeTheater() and event::SkipManager::Get().IsSkip())
			{
				InFadeDuration = 1.0f;
			}
		}

		GfSoundManager::Stop(InBranch.SoundHandle, InFadeDuration);
	}

	Clear(InBranch);
}

void GfBgmTrack::SetPause(GfBgmTrackBranch& InBranch, bool bInPause)
{
	if (InBranch.SoundHandle)
	{
		GfSoundManager::SetPause(InBranch.SoundHandle, bInPause, 0.0f);
	}
}

void GfBgmTrack::Clear(GfBgmTrackBranch& InBranch)
{
	InBranch.Path.Clear();
	InBranch.SoundHandle = GfSoundHandle();
	InBranch.Volume = 0.0f;
	InBranch.bFailed = false;
	InBranch.bSilent = false;
	InBranch.BgmId = 0;
}

void GfBgmTrack::Copy(GfBgmTrackBranch& InBranch, const GfBgmTrackBranch& InOtherBranch)
{
	InBranch.Path = InOtherBranch.Path;
	InBranch.SoundHandle = InOtherBranch.SoundHandle;
	InBranch.Volume = InOtherBranch.Volume;
	InBranch.bFailed = InOtherBranch.bFailed;
	InBranch.bSilent = InOtherBranch.bSilent;
	InBranch.BgmId = InOtherBranch.BgmId;
}

void GfBgmTrack::StreamPlay(GfBgmTrackBranch& InBranch)
{
	if (InBranch.bFailed)
	{
		return;
	}

	if (InBranch.Path.IsEmpty())
	{
		uint32 BgmId;
		mm::Str64 BgmPath;

		if (GetBgmPath(BgmPath, BgmId, BgmConditionId, InBranch.Index))
		{
			for (GfBgmTrackBranch& Branch : Branches)
			{
				if (Branch.Index != InBranch.Index and Branch.BgmId == BgmId and Branch.SoundHandle)
				{
					Copy(InBranch, Branch);
					Clear(Branch);
				}
			}

			if (not InBranch.SoundHandle)
			{
				InBranch.SoundHandle = GfSoundManager::PlayBgm(BgmPath, GetVolume(), false, Category);

				if (InBranch.SoundHandle)
				{
					InBranch.BgmId = BgmId;
				}
			}
		}
	}
	else
	{
		if (not IsSilentPlay(InBranch))
		{
			InBranch.SoundHandle = GfSoundManager::PlayBgm(InBranch.Path, GetVolume(), false, Category);

			if (InBranch.SoundHandle)
			{
				if (StartTime > 0.0f)
				{
					GfSoundManager::SetPlayTime(InBranch.SoundHandle, StartTime);
				}
			}
		}

		if (IsSilentPlay(InBranch))
		{
			InBranch.bSilent = true;
		}
	}

	if (IsInvalidPlay(InBranch) and not IsSilentPlay(InBranch))
	{
		InBranch.bFailed = true;
		InBranch.Volume = 0.0f;
	}
}

void GfBgmTrack::StreamVolume(GfBgmTrackBranch& InBranch)
{
	Volume = mm::Math::Sat(InBranch.Volume * CopyFadeVolume * BaseVolume);

	if (InBranch.SoundHandle)
	{
		GfSoundManager::SetVolume(InBranch.SoundHandle, Volume, 0.0f);
	}
}

bool GfBgmTrack::StreamIsPlay(const GfBgmTrackBranch& InBranch) const
{
	if (not InBranch.SoundHandle)
	{
		return false;
	}

	if (GfSoundManager::IsPlaying(InBranch.SoundHandle))
	{
		return true;
	}

	if (GfSoundManager::IsPreparing(InBranch.SoundHandle))
	{
		return true;
	}

	return false;
}

bool GfBgmTrack::IsEnablePlay(const GfBgmTrackBranch& InBranch) const
{
	if (not InBranch.Path.IsEmpty())
	{
		return true;
	}

	return BgmConditionId and GetBgmId(BgmConditionId, InBranch.Index);
}

bool GfBgmTrack::IsInvalidPlay(const GfBgmTrackBranch& InBranch) const
{
	return not InBranch.SoundHandle and not InBranch.bSilent;
}

bool GfBgmTrack::IsSilentPlay(const GfBgmTrackBranch& InBranch) const
{
	return mm::String::Equals(InBranch.Path, "SilentBgm");
}

uint32 GfBgmTrack::GetBgmConditionId() const
{
	return BgmConditionId;
}

float GfBgmTrack::GetPlayTime() const
{
	for (const GfBgmTrackBranch& Branch : Branches)
	{
		if (Branch.SoundHandle)
		{
			float PlayTime;

			if (GfSoundManager::GetPlayTime(Branch.SoundHandle, PlayTime))
			{
				return PlayTime;
			}
			else
			{
				return 0.0f;
			}
		}
	}

	return 0.0f;
}

float GfBgmTrack::GetTotalTime() const
{
	for (const GfBgmTrackBranch& Branch : Branches)
	{
		if (Branch.SoundHandle)
		{
			float TotalTime;

			if (GfSoundManager::GetTotalTime(Branch.SoundHandle, TotalTime))
			{
				return TotalTime;
			}
			else
			{
				return 0.0f;
			}
		}
	}

	return 0.0f;
}

float GfBgmTrack::GetVolume() const
{
	for (const GfBgmTrackBranch& Branch : Branches)
	{
		if (Branch.SoundHandle)
		{
			return Branch.Volume;
		}
	}

	return 0.0f;
}

bool GfBgmTrack::IsPlaying() const
{
	for (const GfBgmTrackBranch& Branch : Branches)
	{
		if (not Branch.Path.IsEmpty() or Branch.SoundHandle)
		{
			return true;
		}
	}

	return false;
}

bool GfBgmTrack::IsCopy() const
{
	return bCopy;
}

static float FadeIn(const GfBgmFaderParams& InParams)
{
	if (InParams.Fader->FadeInDuration < MM_SMALL_FLOAT)
	{
		return 1.0f;
	}
	else
	{
		return InParams.DeltaTime / InParams.Fader->FadeInDuration;
	}
}

static float FadeOut(const GfBgmFaderParams& InParams)
{
	if (InParams.Fader->FadeOutDuration < MM_SMALL_FLOAT)
	{
		return -1.0f;
	}
	else
	{
		return -InParams.DeltaTime / InParams.Fader->FadeOutDuration;
	}
}

float gf::GfBgmFaderTitle(const GfBgmFaderParams& InParams)
{
	if (GfManager::IsExecModeTitle())
	{
		return FadeOut(InParams);
	}
	else
	{
		return FadeIn(InParams);
	}
}

float gf::GfBgmFaderStop(const GfBgmFaderParams& InParams)
{
	if (GfFieldBgm::IsForceStop())
	{
		return FadeOut(InParams);
	}
	else
	{
		return FadeIn(InParams);
	}
}

float gf::GfBgmFaderLeaveGame(const GfBgmFaderParams& InParams)
{
	if (GfGameManager::IsLeaveGame())
	{
		return FadeOut(InParams);
	}
	else
	{
		return FadeIn(InParams);
	}
}

float gf::GfBgmFaderCondition(const GfBgmFaderParams& InParams)
{
	if (GfGameCondition::IsCondition(InParams.Track->GetConditionId(InParams.Track->GetBgmConditionId(), InParams.Branch->Index)))
	{
		return FadeIn(InParams);
	}
	else
	{
		return FadeOut(InParams);
	}
}

float gf::GfBgmFaderBossCondition(const GfBgmFaderParams& InParams)
{
	if (GfGameCondition::IsCondition(InParams.Track->GetConditionId(InParams.Track->GetBgmConditionId(), InParams.Branch->Index))
		or GfGameManager::IsForceBossBattleBgm())
	{
		return FadeIn(InParams);
	}
	else
	{
		return FadeOut(InParams);
	}
}

float gf::GfBgmFaderMapMatch(const GfBgmFaderParams& InParams)
{
	if (InParams.Track->GetBgmConditionId() == GfFieldBgm::GetMapBgmConditionId())
	{
		return FadeIn(InParams);
	}
	else
	{
		return FadeOut(InParams);
	}
}

float gf::GfBgmFaderGimmickMatch(const GfBgmFaderParams& InParams)
{
	if (InParams.Track->GetBgmConditionId() == GfFieldBgm::GetGimmickBgmConditionId())
	{
		return FadeIn(InParams);
	}
	else
	{
		return FadeOut(InParams);
	}
}

float gf::GfBgmFaderGimmick(const GfBgmFaderParams& InParams)
{
	if (GfFieldBgm::GetGimmickBgmConditionId() != 0)
	{
		return FadeOut(InParams);
	}
	else
	{
		return FadeIn(InParams);
	}
}

float gf::GfBgmFaderDeadSequence(const GfBgmFaderParams& InParams)
{
	if (GfFieldBgm::IsPlayerDeadMapJump())
	{
		return FadeOut(InParams);
	}
	else
	{
		return FadeIn(InParams);
	}
}

float gf::GfBgmFaderEnableEventBgm(const GfBgmFaderParams& InParams)
{
	if (GfEventBgm::IsEnable() or GfGameManager::IsForceEventBgm())
	{
		return FadeOut(InParams);
	}
	else
	{
		return FadeIn(InParams);
	}
}

float gf::GfBgmFaderDisableEventBgm(const GfBgmFaderParams& InParams)
{
	if (GfEventBgm::IsEnable() or GfGameManager::IsForceEventBgm())
	{
		return FadeIn(InParams);
	}
	else
	{
		return FadeOut(InParams);
	}
}

float gf::GfBgmFaderNotBattle(const GfBgmFaderParams& InParams)
{
	if (GfGameManager::IsBattle() or GfGameManager::IsForceBossBattleBgm())
	{
		return FadeIn(InParams);
	}
	else
	{
		return FadeOut(InParams);
	}
}

float gf::GfBgmFaderBattle(const GfBgmFaderParams& InParams)
{
	if (GfGameManager::IsBattle() or GfGameManager::IsForceBossBattleBgm())
	{
		return FadeOut(InParams);
	}
	else
	{
		return FadeIn(InParams);
	}
}

float gf::GfBgmFaderBattleDead(const GfBgmFaderParams& InParams)
{
	if (GfGameManager::GetDeadType() == GfDeadType_Battle)
	{
		return FadeOut(InParams);
	}
	else
	{
		return FadeIn(InParams);
	}
}

float gf::GfBgmFaderBattleEvent(const GfBgmFaderParams& InParams)
{
	if (GfGameScene::IsBattleEventForBgm())
	{
		return FadeOut(InParams);
	}
	else
	{
		return FadeIn(InParams);
	}
}

float gf::GfBgmFaderBattleBoss(const GfBgmFaderParams& InParams)
{
	if (GfFieldBgm::GetBossBattleBgmConditionId() or GfGameManager::IsForceBossBattleBgm())
	{
		return FadeOut(InParams);
	}
	else
	{
		return FadeIn(InParams);
	}
}

float gf::GfBgmFaderNotBattleBoss(const GfBgmFaderParams& InParams)
{
	if (GfFieldBgm::GetBossBattleBgmConditionId() or GfGameManager::IsForceBossBattleBgm())
	{
		return FadeIn(InParams);
	}
	else
	{
		return FadeOut(InParams);
	}
}

float gf::GfBgmFaderOCG(const GfBgmFaderParams& InParams)
{
	if (GfBgmTrackBossBattle::Get().GetBgmConditionId() == 85 and InParams.Track->GetBgmConditionId() != 85)
	{
		return FadeOut(InParams);
	}
	else
	{
		return FadeIn(InParams);
	}
}
