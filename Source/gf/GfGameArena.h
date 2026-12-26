#pragma once

#include "gf.h"

#include "GfArenaCommon.h"
#include "GfSingleton.h"
#include "IGfEvent.h"

#include "ai/Fsm.h"

#include "mm/Function.h"
#include "mm/InlineVector.h"

MM_NAMESPACE(gf)

enum GfArenaStateType : uint32
{
	GfArenaStateType_Wait,
	GfArenaStateType_Setup,
	GfArenaStateType_Leave,
	GfArenaStateType_Field,
	GfArenaStateType_BattleStart,
	GfArenaStateType_BattleExec,
	GfArenaStateType_BattleResult,
	GfArenaStateType_BattleReturn,
	GfArenaStateType_Event,
	GfArenaStateType_Destroy,
	GfArenaStateType_COUNT,
};

class GfArenaStateBase : public ai::State<GfArenaStateBase, GfArenaStateType, GfGameArena*, const fw::UpdateInfo&, void*>
{
};

class GfGameArena : public GfSingleton<GfGameArena>
{
public:
	static void Update(const fw::UpdateInfo& InUpdateInfo);
	static void UpdateMicroThreadEntry();
	static void SetupGame();
	static void Sleep(uint32 InTicks = 0);
	static void Start(const GfArenaStartInfo& InStartInfo);
	static void NotifyBattleMap();
	static void NotifyPlayerDead();
	static void SetActive(bool bInEnable);
	static void LeaveStart();
	static void LeaveEnd();
	static void LoseStart();
	static void Lose();
	static void Win();
	static void GiveUp();
	static void Retry();
	static void AddScore(uint32 InScore);
	static void AddEtherCube(uint32 InCount);
	static void CreateMapSound();
	static void DestroyMapSound();
	static void PlayJingle(uint32 InBgmId, float InVolume, float InDelay);
	static void StopJingle();
	static GfArenaMenuInfo& GetMenuInfo();
	static GfArenaMenuInfo GetMenuInfo(uint32 InChallengeId, GfGameDifficulty InDifficulty);
	static uint32 GetWeaponDamage(GfObjHandle InObjHandle);
	static bool IsActive();
	static bool IsLeave();
	static bool IsBattleNow();
	static bool IsBattleExec();
	static bool IsStateDestroy();
	static bool IsPlayEvent();
	static bool IsEnableStartBattle();
	static bool IsInvalidTutorial();
	static bool IsBusy();
	static GfArenaParty& GetParty();
	static GfArenaBattle& GetBattle();
	static GfArenaData& GetArenaData();

	GfGameArena();
	virtual ~GfGameArena() override;

private:
	ai::Fsm<GfArenaStateBase> StateMachine;
	GfArenaParty* Party = nullptr;
	GfArenaBattle* Battle = nullptr;
	GfArenaReward* Reward = nullptr;
	GfArenaJingle* Jingle = nullptr;
	GfArenaMenuInfo MenuInfo;
	ml::MICROGROUP MicroGroup;
	ml::MICROTHREAD MicroThread;
	fw::UpdateInfo UpdateInfo;
	fw::SoundResource* SoundResource = nullptr;
	fw::SoundPack* SoundPack = nullptr;
	bool bLeaving = false;
	mm::InlineVector<uint16, 128> ChallengeIds;

	class StateWait : public GfArenaStateBase, public IGfEvent
	{
		virtual void OnEnter(GfGameArena* InArena, GfArenaStateBase* InPrevState) override;
		virtual void OnLeave(GfGameArena* InArena, GfArenaStateBase* InNextState) override;
		virtual void OnUpdate(GfGameArena* InArena, const fw::UpdateInfo& InUpdateInfo) override;
		virtual void IGfEvent_MapJump(GfEventType InType, const GfMapJumpEventParams& InParams) override;

		bool bStart = false;
	};

	class StateSetup : public GfArenaStateBase
	{
		virtual void OnEnter(GfGameArena* InArena, GfArenaStateBase* InPrevState) override;
		virtual void OnUpdate(GfGameArena* InArena, const fw::UpdateInfo& InUpdateInfo) override;
	};

	class StateLeave : public GfArenaStateBase
	{
		virtual void OnEnter(GfGameArena* InArena, GfArenaStateBase* InPrevState) override;
		virtual void OnUpdate(GfGameArena* InArena, const fw::UpdateInfo& InUpdateInfo) override;
	};

	class StateField : public GfArenaStateBase, public IGfEvent
	{
		virtual void OnEnter(GfGameArena* InArena, GfArenaStateBase* InPrevState) override;
		virtual void OnLeave(GfGameArena* InArena, GfArenaStateBase* InNextState) override;
		virtual void OnUpdate(GfGameArena* InArena, const fw::UpdateInfo& InUpdateInfo) override;
		virtual void IGfEvent_MapJump(GfEventType InType, const GfMapJumpEventParams& InParams) override;
	};

	class StateBattleStart : public GfArenaStateBase
	{
		virtual void OnUpdate(GfGameArena* InArena, const fw::UpdateInfo& InUpdateInfo) override;
	};

	class StateBattleExec : public GfArenaStateBase
	{
		virtual void OnEnter(GfGameArena* InArena, GfArenaStateBase* InPrevState) override;
		virtual void OnUpdate(GfGameArena* InArena, const fw::UpdateInfo& InUpdateInfo) override;
	};

	class StateBattleResult : public GfArenaStateBase
	{
		virtual void OnEnter(GfGameArena* InArena, GfArenaStateBase* InPrevState) override;
		virtual void OnLeave(GfGameArena* InArena, GfArenaStateBase* InNextState) override;
		virtual void OnUpdate(GfGameArena* InArena, const fw::UpdateInfo& InUpdateInfo) override;
		void SeqStart(GfGameArena* InArena, const fw::UpdateInfo& InUpdateInfo);
		void SeqCamera(GfGameArena* InArena, const fw::UpdateInfo& InUpdateInfo);
		void SeqCameraWait(GfGameArena* InArena, const fw::UpdateInfo& InUpdateInfo);
		void SeqFadeWait(GfGameArena* InArena, const fw::UpdateInfo& InUpdateInfo);
		void SeqResult(GfGameArena* InArena, const fw::UpdateInfo& InUpdateInfo);
		void SeqResultWait(GfGameArena* InArena, const fw::UpdateInfo& InUpdateInfo);
		void SeqTreasureBox(GfGameArena* InArena, const fw::UpdateInfo& InUpdateInfo);
		void SeqTreasureBoxWait(GfGameArena* InArena, const fw::UpdateInfo& InUpdateInfo);
		void SeqUI(GfGameArena* InArena, const fw::UpdateInfo& InUpdateInfo);
		void SeqUIWait(GfGameArena* InArena, const fw::UpdateInfo& InUpdateInfo);
		void SeqReturnCamera(GfGameArena* InArena, const fw::UpdateInfo& InUpdateInfo);
		void SeqFinish(GfGameArena* InArena, const fw::UpdateInfo& InUpdateInfo);

		mm::Ref<GfMenuCallContext> CallContext;
		mm::MemberFunction<void(StateBattleResult::*)(GfGameArena*, const fw::UpdateInfo&)> UpdateFunc;
		float Timer = 0.0f;
	};

	class StateBattleReturn : public GfArenaStateBase, public IGfEvent
	{
		virtual void OnEnter(GfGameArena* InArena, GfArenaStateBase* InPrevState) override;
		virtual void OnLeave(GfGameArena* InArena, GfArenaStateBase* InNextState) override;
		virtual void OnUpdate(GfGameArena* InArena, const fw::UpdateInfo& InUpdateInfo) override;
		virtual void IGfEvent_MapJump(GfEventType InType, const GfMapJumpEventParams& InParams) override;
	};

	class StateEvent : public GfArenaStateBase, public IGfEvent
	{
		virtual void OnEnter(GfGameArena* InArena, GfArenaStateBase* InPrevState) override;
		virtual void OnLeave(GfGameArena* InArena, GfArenaStateBase* InNextState) override;
		virtual void OnUpdate(GfGameArena* InArena, const fw::UpdateInfo& InUpdateInfo) override;
		virtual void IGfEvent_PlayEvent(GfEventType InType, uint32 InEventId) override;

		bool bDone = false;
	};

	class StateDestroy : public GfArenaStateBase
	{
	};
};

MM_NAMESPACE_END()
