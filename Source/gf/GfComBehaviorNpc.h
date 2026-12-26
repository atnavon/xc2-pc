#pragma once

#include "gf.h"

#include "GfComBehavior.h"
#include "GfFieldDepopMeter.h"
#include "GfFieldExecCmdTurn.h"
#include "GfFieldLocalSteer.h"
#include "GfFieldLookIk.h"
#include "GfFieldMoveSpeed.h"
#include "GfFieldStuckMeter.h"

#include "ai/Fsm.h"

#include "mm/Function.h"

MM_NAMESPACE(gf)

enum GfNpcState : uint32
{
	GfNpcState_Idle,
	GfNpcState_Walk,
	GfNpcState_AreaMove,
	GfNpcState_ApproachPc,
	GfNpcState_Reaction,
	GfNpcState_Battle,
	GfNpcState_Talk,
	GfNpcState_COUNT,
};

class GfNpcStateBase : public ai::State<GfNpcStateBase, GfNpcState, GfComBehaviorNpc*, const fw::UpdateInfo&, void*>
{
};

class GfComBehaviorNpc : public GfComBehavior
{
public:
	MM_RTTI_CHILD(GfComBehaviorNpc, GfComBehavior);

	GfComBehaviorNpc();
	virtual ~GfComBehaviorNpc() override;
	virtual bool ReceiveMessage(fw::MessageObj* InSender, fw::Message& InMsg) override;
	virtual void Update(const fw::UpdateInfo& InUpdateInfo) override;
	virtual void Cleanup() override;
	void Setup();
	void CreateFsm();
	void DisposeFsm();
	void CreateNaviMeshObj();
	void DisposeNaviMeshObj();
	void UpdateNaviMeshObj(float InDeltaTime);
	void CreateMenuObj();
	void DisposeMenuObj();
	void SetTalkBonusFlag();
	bool SetState(GfNpcState InState, bool bInReset);
	void SetMovable(bool bInEnable);
	void MoveToGoal(const fw::UpdateInfo& InUpdateInfo);
	void ExecTurnCmd(float InYaw, float InSpeed, float InNoAnimThreshold, float InNoAnimDuration);
	void ExecTurnCmd(float InYaw);
	void ExecTurnCmdToGoal();
	void ExecTurnCmdToPos(const mm::Vec3& InPosition);
	void DisposeTurnCmd();
	void UpdateBoundGmk(bool bInResetState);
	void UpdateLocalSteer(GfNpcState InState);
	void ProcMsgPcGetLookPoint(fw::MessageObj* InSender, GfMsgPcGetLookPoint& InMsg);
	void ProcMsgPcFieldGetAccessType(fw::MessageObj* InSender, GfMsgPcFieldGetAccessType& InMsg);
	void ProcMsgPcFieldNotifyAction(fw::MessageObj* InSender, GfMsgPcFieldNotifyAction& InMsg);
	void ProcMsgGameTalkAction(fw::MessageObj* InSender, GfMsgGameTalkAction& InMsg);
	void ProcMsgGameLipAction(fw::MessageObj* InSender, GfMsgGameLipAction& InMsg);
	void ProcMsgGameSetLipWeight(fw::MessageObj* InSender, GfMsgGameSetLipWeight& InMsg);
	void ProcMsgObjGetVelocity(fw::MessageObj* InSender, GfMsgObjGetVelocity& InMsg);
	float GetMoveSpeedMps() const;
	GfNpcState GetNextState();
	gmk::Obj* GetGmkObj() const;
	gmk::RouteNavi* GetGmkRouteNavi() const;
	fw::ColiMoveObj* GetColiObj() const;
	const mm::Vec3& GetPosition() const;
	const mm::Quat& GetRotation() const;
	const fw::Transform& GetTransform() const;
	bool IsStateCondMatch(GfNpcState InState);
	bool IsLocalSteerIgnore(GfObjHandle InObjHandle);
	bool IsTurnEnd() const;
	bool IsTalking() const;
	bool IsArrivedToGoal() const;
	bool IsApproachRange() const;
	bool IsReactionRange() const;
	bool IsTalkBonus() const;

private:
	navi::Obj* NaviObj = nullptr;
	mm::Vec3 Velocity = mm::Vec3::Zero;
	mm::Vec3 GoalPosition = mm::Vec3::Zero;
	float PlayerDistanceHorzSqr = MM_LARGE_FLOAT;
	float PlayerDistanceVertSqr = MM_LARGE_FLOAT;
	float CloseRangeSqr = 0.0f;
	float Speed = 1.0f;
	bool bTalkBonus = false;
	bool bReaction = false;
	bool bTalking = false;
	float ReactionRangeSqr = 0.0f;
	uint16 ReactionPercent = 0;
	uint16 ReactionMotionId = 0;
	GfBattleReaction BattleReaction = GfBattleReaction_Flee;
	uint16 BattleMotionId = 0;
	uint16 ShopId = 0;
	uint16 EventId = 0;
	mm::Ref<GfMenuCallContext> MenuCallContext;
	GfFieldStuckMeter StuckMeter;
	GfFieldDepopMeter DepopMeter;
	GfFieldMoveSpeed MoveSpeed;
	GfFieldLookIk LookIk;
	GfFieldExecCmdTurn<GfComAsm> ExecCmdTurn;
	GfFieldLocalSteer LocalSteer;
	ai::Fsm<GfNpcStateBase> StateMachine;
	mm::Ref<fw::ReferenceFrame> LookPointFrame;

	class StateIdle : public GfNpcStateBase
	{
		virtual void OnEnter(GfComBehaviorNpc* InBehaviorComponent, GfNpcStateBase* InPrevState) override;
		virtual void OnLeave(GfComBehaviorNpc* InBehaviorComponent, GfNpcStateBase* InNextState) override;
		virtual void OnUpdate(GfComBehaviorNpc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo) override;
		void ApplyInitState(GfComBehaviorNpc* InBehaviorComponent);
		bool IsExecEndSchedule(GfComBehaviorNpc* InBehaviorComponent, GfNpcStateBase* InOtherState);
		void SeqWaitTurnEnd(GfComBehaviorNpc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo);
		void SeqCheckNextState(GfComBehaviorNpc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo);

		bool bEndSchedule = false;
		GfFieldExecCmd<GfComAsm> ExecCmd;
		mm::MemberFunction<void(StateIdle::*)(GfComBehaviorNpc*, const fw::UpdateInfo&)> UpdateFunc;
	};

	class StateWalk : public GfNpcStateBase
	{
		virtual void OnEnter(GfComBehaviorNpc* InBehaviorComponent, GfNpcStateBase* InPrevState) override;
		virtual void OnUpdate(GfComBehaviorNpc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo) override;
		void UpdateGoalPos(GfComBehaviorNpc* InBehaviorComponent);
		void SeqWaitTurnEnd(GfComBehaviorNpc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo);
		void SeqUpdateMove(GfComBehaviorNpc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo);
		void SeqWaitMoveEnd(GfComBehaviorNpc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo);
		void SeqInterpPosRotToGoal(GfComBehaviorNpc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo);

		float InterpElapsed = 0.0f;
		GfFieldExecCmd<GfComAsm> ExecCmd;
		mm::MemberFunction<void(StateWalk::*)(GfComBehaviorNpc*, const fw::UpdateInfo&)> UpdateFunc;
	};

	class StateAreaMove : public GfNpcStateBase
	{
		virtual void OnEnter(GfComBehaviorNpc* InBehaviorComponent, GfNpcStateBase* InPrevState) override;
		virtual void OnUpdate(GfComBehaviorNpc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo) override;
		void SeqInitGoalPos(GfComBehaviorNpc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo);
		void SeqWaitTurnEnd(GfComBehaviorNpc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo);
		void SeqMoveToGoal(GfComBehaviorNpc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo);
		void SeqWaitMoveEnd(GfComBehaviorNpc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo);
		void SeqIdle(GfComBehaviorNpc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo);

		float IdleDuration = 0.0f;
		float IdleElapsed = 0.0f;
		GfFieldExecCmd<GfComAsm> ExecCmd;
		mm::MemberFunction<void(StateAreaMove::*)(GfComBehaviorNpc*, const fw::UpdateInfo&)> UpdateFunc;
	};

	class StateApproachPc : public GfNpcStateBase
	{
		virtual void OnEnter(GfComBehaviorNpc* InBehaviorComponent, GfNpcStateBase* InPrevState) override;
		virtual void OnLeave(GfComBehaviorNpc* InBehaviorComponent, GfNpcStateBase* InNextState) override;
		virtual void OnUpdate(GfComBehaviorNpc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo) override;
		void SeqTurnPc(GfComBehaviorNpc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo);
		void SeqWaitTurnEnd(GfComBehaviorNpc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo);
		void SeqApproachPc(GfComBehaviorNpc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo);
		void SeqApproachPcIdle(GfComBehaviorNpc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo);

		GfFieldExecCmd<GfComAsm> ExecCmd;
		mm::MemberFunction<void(StateApproachPc::*)(GfComBehaviorNpc*, const fw::UpdateInfo&)> UpdateFunc;
	};

	class StateReaction : public GfNpcStateBase
	{
		virtual void OnEnter(GfComBehaviorNpc* InBehaviorComponent, GfNpcStateBase* InPrevState) override;
		virtual void OnLeave(GfComBehaviorNpc* InBehaviorComponent, GfNpcStateBase* InNextState) override;
		virtual void OnUpdate(GfComBehaviorNpc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo) override;
		void SeqTurnToPc(GfComBehaviorNpc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo);
		void SeqWaitTurnToPcEnd(GfComBehaviorNpc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo);
		void SeqUpdateMove(GfComBehaviorNpc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo);
		void SeqTurnToPrev(GfComBehaviorNpc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo);
		void SeqWaitTurnToPrevEnd(GfComBehaviorNpc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo);

		GfFieldExecCmd<GfComAsm> ExecCmd;
		mm::MemberFunction<void(StateReaction::*)(GfComBehaviorNpc*, const fw::UpdateInfo&)> UpdateFunc;
	};

	class StateBattle : public GfNpcStateBase
	{
		virtual void OnEnter(GfComBehaviorNpc* InBehaviorComponent, GfNpcStateBase* InPrevState) override;
		virtual void OnUpdate(GfComBehaviorNpc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo) override;
		bool FindGoalPos(mm::Vec3& OutPosition, GfComBehaviorNpc* InBehaviorComponent);
		void SeqApplyBattleMot(GfComBehaviorNpc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo);
		void SeqUpdateBattleMot(GfComBehaviorNpc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo);
		void SeqTurnPc(GfComBehaviorNpc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo);
		void SeqWaitTurnEnd(GfComBehaviorNpc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo);
		void SeqUpdateMove(GfComBehaviorNpc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo);

		float MoveElapsed = 0.0f;
		GfFieldExecCmd<GfComAsm> ExecCmd;
		mm::MemberFunction<void(StateBattle::*)(GfComBehaviorNpc*, const fw::UpdateInfo&)> UpdateFunc;
	};

	class StateTalk : public GfNpcStateBase
	{
		virtual void OnEnter(GfComBehaviorNpc* InBehaviorComponent, GfNpcStateBase* InPrevState) override;
		virtual void OnLeave(GfComBehaviorNpc* InBehaviorComponent, GfNpcStateBase* InNextState) override;
		virtual void OnUpdate(GfComBehaviorNpc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo) override;
		void SetCollideNpcMob(bool bInEnable);
		void SetCollideNpcMob(GfObjHandle InObjHandle, bool bInEnable);
		void RestoreYaw(GfComBehaviorNpc* InBehaviorComponent);
		void SeqWaitTalkEnd(GfComBehaviorNpc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo);
		void SeqWaitTurnEnd(GfComBehaviorNpc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo);

		bool bTurnToIdle = false;
		mm::MemberFunction<void(StateTalk::*)(GfComBehaviorNpc*, const fw::UpdateInfo&)> UpdateFunc;
	};
};

MM_NAMESPACE_END()
