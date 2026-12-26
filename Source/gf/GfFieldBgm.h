#pragma once

#include "gf.h"

#include "GfSingleton.h"

#include "mm/InlineVector.h"

MM_NAMESPACE(gf)

class GfFieldBgm : public GfSingleton<GfFieldBgm>
{
public:
	static void Clear();
	static void Update(const fw::UpdateInfo& InUpdateInfo);
	static void Event_Pause(GfPauseFlags InRemovedFlags, GfPauseFlags InAddedFlags);
	static void UpdateBattle(const fw::UpdateInfo& InUpdateInfo);
	static void UpdateGimmick(const fw::UpdateInfo& InUpdateInfo);
	static void PlayForEventTheater(const char* InPath);
	static void SetPause(bool bInPause);
	static void SetForceStop(bool bInEnable);
	static void SetBattleBgm(uint32 InBgmConditionId);
	static void SetGimmickBgm(uint32 InBgmConditionId);
	static bool GetFieldBgmInfo(const char* InPath, uint32& OutBgmConditionId, uint32& OutConditionIndex, uint32& OutBgmId);
	static void Event_PlayEvent(GfEventType InType, uint32 InEventId);
	static void Event_MapJump(GfEventType InType, const GfMapJumpEventParams& InParams);
	static void Event_BattleEnd();
	static GfBgmTrack* GetPlayingTrack();
	static uint32 GetMapBgmConditionId();
	static uint32 GetGimmickBgmConditionId();
	static uint32 GetBattleBgmConditionId();
	static uint32 GetBossBattleBgmConditionId();
	static bool IsForceStop();
	static bool IsPlayerDeadMapJump();
	static bool IsBossBgmCopy();

	GfFieldBgm();
	virtual ~GfFieldBgm() override;

private:
	bool bMapJump = false;
	bool bForceStop = false;
	bool bPlayerDeadMapJump = false;
	uint32 GimmickBgmConditionId = 0;
	uint32 PendingGimmickBgmConditionId = NO_INDEX;
	float PendingGimmickBgmRemaining = 0.0f;
	uint32 BattleBgmConditionId = 0;
	uint32 BossBattleBgmConditionId = 0;
	float BossBattleBgmElapsed = 0.0f;
	mm::InlineVector<GfBgmTrack*, 16> Tracks;
};

MM_NAMESPACE_END()
