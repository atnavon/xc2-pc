#pragma once

#include "gf.h"

#include "fw/SoundCommon.h"

#include "mm/InlineArray.h"
#include "mm/InlineString.h"
#include "mm/InlineVector.h"

MM_NAMESPACE(gf)

struct GfBgmTrackBranch
{
	GfSoundHandle SoundHandle;
	float Volume = 0.0f;
	bool bFailed = false;
	bool bSilent = false;
	uint32 BgmId = 0;
	uint32 Index = 0;
	mm::Str64 Path;
};

struct GfBgmFaderParams
{
	float DeltaTime;
	const GfBgmTrack* Track;
	const GfBgmTrackBranch* Branch;
	const GfBgmFader* Fader;
};

using GfBgmFaderCallback = float(*)(const GfBgmFaderParams&);

struct GfBgmFader
{
	GfBgmFaderCallback Callback;
	float FadeOutDuration = 0.0f;
	float FadeInDuration = 0.0f;
	bool bAllowStop = false;
};

class GfBgmTrack : public mm::NoCopy
{
public:
	explicit GfBgmTrack(bool bInStartMaxVolume);
	virtual ~GfBgmTrack();
	virtual void Update(const fw::UpdateInfo& InUpdateInfo);
	void Destroy();
	void Clear();
	void AddFader(GfBgmFaderCallback InCallback, float InFadeOutDuration, float InFadeInDuration, bool bInAllowStop);
	void ClearFaders();
	void Copy(GfBgmTrack& InTrack);
	void Copy(GfBgmTrack& InTrack, uint32 InBgmConditionId, uint32 InBranchIndex, uint32 InBgmId);
	void Play(const char* InPath);
	void PlayForEventTheater(const char* InPath);
	void Play(uint32 InBgmConditionId);
	void PlayWithFadeOut(uint32 InBgmConditionId);
	void Stop(float InFadeDuration);
	void SetPause(bool bInPause);
	void SetCategoryApply(fw::SoundCategory InCategory);
	bool GetPlayVolume(float& OutVolume, GfBgmTrackBranch& InBranch, const fw::UpdateInfo& InUpdateInfo, bool bInOtherPlaying);
	uint32 GetBgmId(uint32 InBgmConditionId, uint32 InBranchIndex) const;
	uint32 GetConditionId(uint32 InBgmConditionId, uint32 InBranchIndex) const;
	bool GetBgmPath(mm::Str64& OutPath, uint32& OutBgmId, uint32 InBgmConditionId, uint32 InBranchIndex) const;
	bool GetBgmPath(mm::Str64& OutPath);
	void Stop(GfBgmTrackBranch& InBranch, float InFadeDuration);
	void SetPause(GfBgmTrackBranch& InBranch, bool bInPause);
	void Clear(GfBgmTrackBranch& InBranch);
	void Copy(GfBgmTrackBranch& InBranch, const GfBgmTrackBranch& InOtherBranch);
	void StreamPlay(GfBgmTrackBranch& InBranch);
	void StreamVolume(GfBgmTrackBranch& InBranch);
	bool StreamIsPlay(const GfBgmTrackBranch& InBranch) const;
	bool IsEnablePlay(const GfBgmTrackBranch& InBranch) const;
	bool IsInvalidPlay(const GfBgmTrackBranch& InBranch) const;
	bool IsSilentPlay(const GfBgmTrackBranch& InBranch) const;
	uint32 GetBgmConditionId() const;
	float GetPlayTime() const;
	float GetTotalTime() const;
	float GetVolume() const;
	bool IsPlaying() const;
	bool IsCopy() const;

protected:
	mm::InlineArray<GfBgmTrackBranch, GF_BGM_TRACK_BRANCH_MAX> Branches;
	fw::SoundCategory Category = fw::SoundCategory_Bgm;
	uint32 BgmConditionId = 0;
	float StartTime = 0.0f;
	float BaseVolume = 1.0f;
	float Volume = 1.0f;
	float CopyFadeVolume = 1.0f;
	bool bStartMaxVolume = false;
	bool bAnyPlaying = false;
	bool bPause = false;
	bool bKeepBgmConditionIdOnStop = false;
	bool bCopy = false;
	mm::InlineVector<GfBgmFader, 12> Faders;
};

float GfBgmFaderTitle(const GfBgmFaderParams& InParams);
float GfBgmFaderStop(const GfBgmFaderParams& InParams);
float GfBgmFaderLeaveGame(const GfBgmFaderParams& InParams);
float GfBgmFaderCondition(const GfBgmFaderParams& InParams);
float GfBgmFaderBossCondition(const GfBgmFaderParams& InParams);
float GfBgmFaderMapMatch(const GfBgmFaderParams& InParams);
float GfBgmFaderGimmickMatch(const GfBgmFaderParams& InParams);
float GfBgmFaderGimmick(const GfBgmFaderParams& InParams);
float GfBgmFaderDeadSequence(const GfBgmFaderParams& InParams);
float GfBgmFaderEnableEventBgm(const GfBgmFaderParams& InParams);
float GfBgmFaderDisableEventBgm(const GfBgmFaderParams& InParams);
float GfBgmFaderNotBattle(const GfBgmFaderParams& InParams);
float GfBgmFaderBattle(const GfBgmFaderParams& InParams);
float GfBgmFaderBattleDead(const GfBgmFaderParams& InParams);
float GfBgmFaderBattleEvent(const GfBgmFaderParams& InParams);
float GfBgmFaderBattleBoss(const GfBgmFaderParams& InParams);
float GfBgmFaderNotBattleBoss(const GfBgmFaderParams& InParams);
float GfBgmFaderOCG(const GfBgmFaderParams& InParams);

MM_NAMESPACE_END()
