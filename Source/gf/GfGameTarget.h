#pragma once

#include "gf.h"

#include "GfGameObjSearch.h"
#include "IGfEvent.h"

#include "ai/Fsm.h"
#include "ai/State.h"

#include "fw/PadRelay.h"

MM_NAMESPACE(gf)

struct GfGameTargetParams
{
	float NearRadius;
	float NearAngle;
	float FadeTime;
	float ResetTime;
};

enum GfGameTargetState : uint32
{
	GfGameTargetState_Inactive,
	GfGameTargetState_Auto,
	GfGameTargetState_Enemy,
	GfGameTargetState_Battle,
	GfGameTargetState_COUNT,
};

class GfGameTargetStateBase : public ai::State<GfGameTargetStateBase, GfGameTargetState, GfGameTarget*, const fw::UpdateInfo&, void*>
{
};

class GfGameTarget : public IGfEvent, public GfSingleton<GfGameTarget>
{
public:
	static void Update(const fw::UpdateInfo& InUpdateInfo);
	static bool IsActive();
	static bool IsLockTarget();
	static void LockTarget(bool bInEnable);
	static void ChangeTarget(GfObjHandle InObjHandle);
	static void SetTargetModeBattle(bool bInEnable);
	static void DisableAccessTarget();

	GfGameTarget();
	virtual ~GfGameTarget() override;
	virtual void IGfEvent_PartyLeaderChange(GfObjHandle InObjHandle) override;
	virtual void IGfEvent_SwapFormation(uint32 InFormationIndex1, uint32 InFormationIndex2) override;
	void UpdateImpl(const fw::UpdateInfo& InUpdateInfo);
	void CreateObjSearch();
	void DestroyObjSearch();
	void SetTarget(GfObjHandle InObjHandle);
	bool SetTargetNearest(const GfGameObjResultList* InResults);
	bool SetTargetNearestEnemy(const GfGameObjResultList* InResults);
	bool SetTargetNearestEnemyBattle(const GfGameObjResultList* InResults);
	void SelectTarget(const GfGameObjResultList* InResults);
	void ResetTarget();
	void FadeOutTarget();
	void NotifyTarget();
	bool IsSwim();
	bool IsWaterHole(GfObjHandle InObjHandle);
	bool IsEnableActionTarget();
	bool IsEnableActionSelectTarget();
	void ActionChangeMode();
	void ActionSelectRight();
	void ActionSelectLeft();
	void ActionStartNearTarget();
	void ActionJudgeNearTarget();

private:
	ai::Fsm<GfGameTargetStateBase> StateMachine;
	GfObjSearchHandle EnemySearchHandle;
	GfObjSearchHandle AccessSearchHandle;
	GfObjHandle PcObjHandle;
	GfObjHandle TargetObjHandle;
	bool bNotify = false;
	bool bLock = false;
	bool bFade = false;
	bool bSelectRight = false;
	bool bSelectLeft = false;
	bool bSelectNear = false;
	bool bChangeMode = false;
	bool bShift = false;
	float FadeElapsed = 0.0f;
	float ShiftElapsed = 0.0f;
	fw::PadRelay PadRelay;
	const GfGameTargetParams* Params = nullptr;

	class StateInactive : public GfGameTargetStateBase
	{
		virtual void OnEnter(GfGameTarget* InGameTarget, GfGameTargetStateBase* InPrevState) override;
		virtual void OnLeave(GfGameTarget* InGameTarget, GfGameTargetStateBase* InNextState) override;
		virtual void OnUpdate(GfGameTarget* InGameTarget, const fw::UpdateInfo& InUpdateInfo) override;
	};

	class StateAuto : public GfGameTargetStateBase
	{
		virtual void OnEnter(GfGameTarget* InGameTarget, GfGameTargetStateBase* InPrevState) override;
		virtual void OnLeave(GfGameTarget* InGameTarget, GfGameTargetStateBase* InNextState) override;
		virtual void OnUpdate(GfGameTarget* InGameTarget, const fw::UpdateInfo& InUpdateInfo) override;
	};

	class StateEnemy : public GfGameTargetStateBase
	{
		virtual void OnEnter(GfGameTarget* InGameTarget, GfGameTargetStateBase* InPrevState) override;
		virtual void OnUpdate(GfGameTarget* InGameTarget, const fw::UpdateInfo& InUpdateInfo) override;
	};

	class StateBattle : public GfGameTargetStateBase
	{
		virtual void OnEnter(GfGameTarget* InGameTarget, GfGameTargetStateBase* InPrevState) override;
		virtual void OnLeave(GfGameTarget* InGameTarget, GfGameTargetStateBase* InNextState) override;
		virtual void OnUpdate(GfGameTarget* InGameTarget, const fw::UpdateInfo& InUpdateInfo) override;
	};
};

MM_NAMESPACE_END()
