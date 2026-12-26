#pragma once

#include "gf.h"

#include "GfArenaCommon.h"
#include "GfSaveData.h"

MM_NAMESPACE(gf)

enum GfArenaBattleState : uint8
{
	GfArenaBattleState_None,
	GfArenaBattleState_Lose,
	GfArenaBattleState_Win,
	GfArenaBattleState_Abort,
	GfArenaBattleState_GiveUp,
};

enum GfArenaBattleResult : uint8
{
	GfArenaBattleResult_None,
	GfArenaBattleResult_Lose,
	GfArenaBattleResult_Win,
	GfArenaBattleResult_GiveUp,
	GfArenaBattleResult_Retry,
};

struct GfArenaBattleResultInfo
{
	uint32 ChallengeId = 0;
	uint32 Score = 0;
	uint32 EtherCube = 0;
	uint32 ClearTime = 0;
};

class GfArenaBattle : mm::NoCopy
{
public:
	GfArenaBattle();
	~GfArenaBattle();
	void Start(const GfArenaStartInfo& InStartInfo);
	void NotifyMapJump();
	void MapJumpStart();
	void MapJumpReturn();
	void MapJumpReturnCleanup();
	void LoseStart();
	void Lose();
	void Win();
	void GiveUp();
	void Retry();
	void SetupClearTime(uint32 InClearTime);
	void AddScore(uint32 InScore);
	void AddEtherCube(uint32 InCount);
	void ExecBattleSequence();
	void ExecBattleStart();
	void ExecBattle();
	bool ExecAfterBattle();
	void CheckBattleFinish();
	bool OpenTelop(uint32 InWaveIndex, bool bInTimeUp);
	const GfArenaStartInfo& GetStartInfo() const;
	uint32 GetChallengeId() const;
	uint32 GetEtherCube() const;
	bool IsWin() const;
	bool IsBattleExec() const;
	bool IsBattleAfter() const;
	bool IsGiveUp() const;

private:
	GfArenaStartInfo StartInfo;
	GfArenaBattleState State = GfArenaBattleState_None;
	GfArenaBattleResultInfo ResultInfo;
	GfArenaBattleResult Result = GfArenaBattleResult_None;
	uint32 ChallengeId = 0;
	uint32 Score = 0;
	uint32 EtherCube = 0;
	uint32 ClearTime = 0;
	bool bLose = false;
	bool bBattleExec = false;
	bool bBattleAfter = false;
	bool bMapJumpPending = false;
	mm::Ref<GfMenuCallContext> TelopCallContext;
	uint32 TelopWaveIndex = 0;
	GfArenaChallengeRecordData RecordData;
	GfOptionsData SavedOptionsData;
};

MM_NAMESPACE_END()
