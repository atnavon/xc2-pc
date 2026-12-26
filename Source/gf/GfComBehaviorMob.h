#pragma once

#include "gf.h"

#include "GfComBehavior.h"
#include "GfFieldDepopMeter.h"
#include "GfFieldExecCmd.h"
#include "GfFieldExecCmdTurn.h"
#include "GfFieldLocalSteer.h"
#include "GfFieldLookIk.h"
#include "GfFieldMoveSpeed.h"
#include "GfFieldStuckMeter.h"

#include "ai/Fsm.h"

#include "gmk/SquadNavi.h"

#include "mm/Function.h"

MM_NAMESPACE(gf)

enum GfMobState : uint32
{
	GfMobState_Idle,
	GfMobState_Move,
	GfMobState_AreaMove,
	GfMobState_SquadMember,
	GfMobState_Reaction,
	GfMobState_Battle,
	GfMobState_COUNT,
};

class GfMobStateBase : public ai::State<GfMobStateBase, GfMobState, GfComBehaviorMob*, const fw::UpdateInfo&, void*>
{
};

class GfComBehaviorMob : public GfComBehavior
{
public:
	MM_RTTI_CHILD(GfComBehaviorMob, GfComBehavior);

	GfComBehaviorMob();
	virtual ~GfComBehaviorMob() override;
	virtual void Update(const fw::UpdateInfo& InUpdateInfo) override;
	virtual bool ReceiveMessage(fw::MessageObj* InSender, fw::Message& InMsg) override;
	virtual void Cleanup() override;
	void Setup();
	void CreateFsm();
	void DisposeFsm();
	void CreateNaviMeshObj();
	void DisposeNaviMeshObj();
	void UpdateNaviMeshObj(float InDeltaTime);
	void CreateSquadNavi();
	void DisposeSquadNavi();
	bool SetState(GfMobState InState);
	void SetMovable(bool bInEnable);
	void InitMoveSpeed(float InDuration);
	void MoveToGoal(const fw::UpdateInfo& InUpdateInfo);
	void ExecTurnCmd(float InYaw);
	void ExecTurnCmdToGoal();
	void ExecTurnCmdToPos(const mm::Vec3& InPosition);
	void ProcMsgObjGetVelocity(fw::MessageObj* InSender, GfMsgObjGetVelocity& InMsg);
	float GetMoveSpeedMps() const;
	GfMobState GetNextState();
	gmk::Obj* GetGmkObj() const;
	fw::ColiMoveObj* GetColiObj() const;
	const mm::Vec3& GetPosition() const;
	const mm::Quat& GetRotation() const;
	const fw::Transform& GetTransform() const;
	bool IsStateCondMatch(GfMobState InState);
	bool IsLocalSteerIgnore(GfObjHandle InObjHandle);
	bool IsSquadMember() const;
	bool IsMovable() const;
	bool IsTurnEnd() const;
	bool IsArrivedToGoal() const;
	bool IsReactionRange() const;

private:
	gmk::RouteNavi* GmkRouteNavi = nullptr;
	navi::Obj* NaviObj = nullptr;
	mm::Vec3 Velocity = mm::Vec3::Zero;
	mm::Vec3 GoalPosition = mm::Vec3::Zero;
	float PlayerDistanceHorzSqr = MM_LARGE_FLOAT;
	float PlayerDistanceVertSqr = MM_LARGE_FLOAT;
	bool bReaction = false;
	float ReactionRangeSqr = 0.0f;
	uint16 ReactionPercent = 0;
	uint16 ReactionMotionId = 0;
	GfBattleReaction BattleReaction = GfBattleReaction_Flee;
	uint16 BattleMotionId = 0;
	gmk::SquadNavi SquadNavi;
	GfFieldStuckMeter StuckMeter;
	GfFieldDepopMeter DepopMeter;
	GfFieldMoveSpeed MoveSpeed;
	GfFieldExecCmdTurn<GfComAsm> ExecCmdTurn;
	GfFieldLocalSteer LocalSteer;
	GfFieldLookIk LookIk;
	ai::Fsm<GfMobStateBase> StateMachine;

	class StateIdle : public GfMobStateBase
	{
		virtual void OnEnter(GfComBehaviorMob* InBehaviorComponent, GfMobStateBase* InPrevState) override;
		virtual void OnLeave(GfComBehaviorMob* InBehaviorComponent, GfMobStateBase* InNextState) override;
		virtual void OnUpdate(GfComBehaviorMob* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo) override;

		GfFieldExecCmd<GfComAsm> ExecCmd;
	};

	class StateMove : public GfMobStateBase
	{
		virtual void OnEnter(GfComBehaviorMob* InBehaviorComponent, GfMobStateBase* InPrevState) override;
		virtual void OnUpdate(GfComBehaviorMob* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo) override;
		void SeqUpdateMove(GfComBehaviorMob* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo);
		void SeqWaitTurnEnd(GfComBehaviorMob* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo);

		GfFieldExecCmd<GfComAsm> ExecCmd;
		mm::MemberFunction<void(StateMove::*)(GfComBehaviorMob*, const fw::UpdateInfo&)> UpdateFunc;
	};

	class StateAreaMove : public GfMobStateBase
	{
		virtual void OnEnter(GfComBehaviorMob* InBehaviorComponent, GfMobStateBase* InPrevState) override;
		virtual void OnUpdate(GfComBehaviorMob* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo) override;
		void SeqInitGoalPos(GfComBehaviorMob* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo);
		void SeqWaitTurnEnd(GfComBehaviorMob* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo);
		void SeqMoveToGoal(GfComBehaviorMob* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo);
		void SeqWaitMoveEnd(GfComBehaviorMob* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo);
		void SeqIdle(GfComBehaviorMob* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo);

		float IdleDuration = 0.0f;
		float IdleElapsed = 0.0f;
		GfFieldExecCmd<GfComAsm> ExecCmd;
		mm::MemberFunction<void(StateAreaMove::*)(GfComBehaviorMob*, const fw::UpdateInfo&)> UpdateFunc;
	};

	class StateSquadMember : public GfMobStateBase
	{
		virtual void OnEnter(GfComBehaviorMob* InBehaviorComponent, GfMobStateBase* InPrevState) override;
		virtual void OnUpdate(GfComBehaviorMob* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo) override;
		void SeqUpdateMove(GfComBehaviorMob* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo);
		void SeqUpdateIdle(GfComBehaviorMob* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo);

		float GoalAcceptanceRadius = 0.5f;
		bool bMoving = false;
		GfFieldExecCmd<GfComAsm> ExecCmd;
		mm::MemberFunction<void(StateSquadMember::*)(GfComBehaviorMob*, const fw::UpdateInfo&)> UpdateFunc;
	};

	class StateReaction : public GfMobStateBase
	{
		virtual void OnEnter(GfComBehaviorMob* InBehaviorComponent, GfMobStateBase* InPrevState) override;
		virtual void OnLeave(GfComBehaviorMob* InBehaviorComponent, GfMobStateBase* InNextState) override;
		virtual void OnUpdate(GfComBehaviorMob* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo) override;
		void SeqTurnToPc(GfComBehaviorMob* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo);
		void SeqWaitTurnToPcEnd(GfComBehaviorMob* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo);
		void SeqUpdateMove(GfComBehaviorMob* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo);
		void SeqTurnToPrev(GfComBehaviorMob* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo);
		void SeqWaitTurnToPrevEnd(GfComBehaviorMob* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo);

		GfFieldExecCmd<GfComAsm> ExecCmd;
		mm::MemberFunction<void(StateReaction::*)(GfComBehaviorMob*, const fw::UpdateInfo&)> UpdateFunc;
	};

	class StateBattle : public GfMobStateBase
	{
		virtual void OnEnter(GfComBehaviorMob* InBehaviorComponent, GfMobStateBase* InPrevState) override;
		virtual void OnUpdate(GfComBehaviorMob* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo) override;
		bool FindGoalPos(mm::Vec3& OutPosition, GfComBehaviorMob* InBehaviorComponent);
		void SeqApplyBattleMot(GfComBehaviorMob* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo);
		void SeqUpdateBattleMot(GfComBehaviorMob* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo);
		void SeqTurnPc(GfComBehaviorMob* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo);
		void SeqWaitTurnEnd(GfComBehaviorMob* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo);
		void SeqUpdateMove(GfComBehaviorMob* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo);

		float MoveElapsed = 0.0f;
		GfFieldExecCmd<GfComAsm> ExecCmd;
		mm::MemberFunction<void(StateBattle::*)(GfComBehaviorMob*, const fw::UpdateInfo&)> UpdateFunc;
	};
};

MM_NAMESPACE_END()
