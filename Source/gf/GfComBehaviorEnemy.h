#pragma once

#include "gf.h"

#include "GfComBehavior.h"
#include "GfEnemyCommon.h"
#include "GfFieldEnemyDamage.h"
#include "GfFieldEnemyMoveSpeed.h"
#include "GfFieldEnemySensor.h"
#include "GfFieldExecCmd.h"
#include "GfFieldExecCmdTurn.h"
#include "GfFieldLocalSteer.h"
#include "GfFieldPitchRoll.h"
#include "GfFieldUndulator.h"

#include "ai/Fsm.h"

#include "fw/ReferenceFrame.h"

#include "gmk/SquadNavi.h"

#include "mm/Function.h"
#include "mm/InlineBitmap.h"

MM_NAMESPACE(gf)

enum GfEnemyPartyType : uint8
{
	GfEnemyPartyType_None,
	GfEnemyPartyType_Party,
	GfEnemyPartyType_PartyScatter,
};

enum GfEnemyState : uint32
{
	GfEnemyState_Battle,
	GfEnemyState_FieldIdle,
	GfEnemyState_FieldIdleUniqueA,
	GfEnemyState_FieldIdleUniqueB,
	GfEnemyState_FieldIdleSpecialA,
	GfEnemyState_FieldIdleSpecialB,
	GfEnemyState_FieldSpawnBelow,
	GfEnemyState_FieldSpawnAbove,
	GfEnemyState_FieldAreaMoveWalk,
	GfEnemyState_FieldMoveWalk,
	GfEnemyState_FieldAreaMoveRun,
	GfEnemyState_FieldMoveRun,
	GfEnemyState_FieldHome,
	GfEnemyState_FieldSquadMember,
	GfEnemyState_FieldBlade,
	GfEnemyState_COUNT,
};

struct GfEnemyStateEvent
{
	fw::MessageObj* Sender;
	fw::Message* Message;
};

class GfEnemyStateBase : public ai::State<GfEnemyStateBase, GfEnemyState, GfComBehaviorEnemy*, const fw::UpdateInfo&, const GfEnemyStateEvent&>
{
public:
	virtual bool OnEvent(GfComBehaviorEnemy* InBehaviorComponent, const GfEnemyStateEvent& InEvent) override
	{
		return ReceiveMessage(InBehaviorComponent, InEvent.Sender, *InEvent.Message);
	}

	virtual bool ReceiveMessage(GfComBehaviorEnemy* InBehaviorComponent, fw::MessageObj* InSender, fw::Message& InMsg)
	{
		return false;
	}
};

class GfComBehaviorEnemy : public GfComBehavior
{
public:
	MM_RTTI_CHILD(GfComBehaviorEnemy, GfComBehavior);

	GfComBehaviorEnemy();
	virtual ~GfComBehaviorEnemy() override;
	virtual bool ReceiveMessage(fw::MessageObj* InSender, fw::Message& InMsg) override;
	virtual void Update(const fw::UpdateInfo& InUpdateInfo) override;
	virtual void ProcAsmCallback(GfComAsm* InAsmComponent, const GfAsmCallbackData& InData) override;
	virtual void Cleanup() override;
	void Setup();
	void CreateFsm();
	void DisposeFsm();
	void CreateField();
	void DisposeField();
	void UpdateField(const fw::UpdateInfo& InUpdateInfo);
	void CreateNaviMeshObj();
	void DisposeNaviMeshObj();
	void UpdateNaviMeshObj(float InDeltaTime);
	void CreateMenuObj();
	void DisposeMenuObj();
	void CreateSensor();
	void DisposeSensor();
	void UpdateSensor();
	void CreateSquadNavi();
	void DisposeSquadNavi();
	void UpdatePitchRoll(const fw::UpdateInfo& InUpdateInfo);
	void UpdateInvincible();
	void UpdateBattleLock(bool bInBattle);
	void UpdateWeaponDisp();
	void UpdateLocalSteerCollision();
	void UpdateUndulatorCollision();
	bool UpdatePopPosRot(const mm::Vec3& InPosition, const mm::Vec3& InRotation, bool bInTimeout, bool bInCollision);
	void OnPopped();
	bool CanChangeBattleWithoutDelay();
	void SetState(GfEnemyState InState);
	void ChangeBattle();
	void ChangeBattleAfterIdle();
	void ChangeBattleOtherMember() const;
	void SetBattleLockFree();
	void SetHideWeapon(uint8 InHand, bool bInEnable);
	void SetShowWeapon(uint8 InHand, bool bInEnable);
	void ApplyVelocity(float InDeltaTime);
	void ApplyFieldMoveSpeed(GfEnemyMoveSpeed InMoveSpeed);
	void ApplyFieldMoveSpeed(GfEnemyMoveSpeed InPrevMoveSpeed, GfEnemyMoveSpeed InMoveSpeed);
	void Move(const mm::Vec3& InVector);
	void Rotate(const mm::Quat& InRotation);
	void MoveToGoal(const fw::UpdateInfo& InUpdateInfo);
	void ExtractLocomotion();
	void ExecTurnCmd(float InYaw, float InSpeed, float InNoAnimThreshold, float InNoAnimDuration);
	void ExecTurnCmd(float InYaw);
	void ExecTurnCmdAccurately(float InYaw);
	void ExecTurnCmdToGoal();
	void DisposeTurnCmd();
	void ProcMsgPcGetLookPoint(fw::MessageObj* InSender, GfMsgPcGetLookPoint& InMsg);
	void ProcMsgObjGetVelocity(fw::MessageObj* InSender, GfMsgObjGetVelocity& InMsg);
	void ProcMsgObjNotifyDamage(fw::MessageObj* InSender, GfMsgObjNotifyDamage& InMsg);
	void ProcMsgObjNotifyDead(fw::MessageObj* InSender, GfMsgObjNotifyDead& InMsg);
	void ProcMsgObjLure(fw::MessageObj* InSender, GfMsgObjLure& InMsg);
	void AsmCallbackField(GfComAsm* InAsmComponent, const GfAsmCallbackData& InData);
	void AsmCallbackBattle(GfComAsm* InAsmComponent, const GfAsmCallbackData& InData);
	uint32 GetSquadIndex() const;
	gmk::Obj* GetGmkObj() const;
	gmk::RouteNavi* GetGmkRouteNavi() const;
	fw::ColiMoveObj* GetColiObj() const;
	GfObjSetupEnemy* GetObjSetup() const;
	const GfEnemyData* GetEnemyData() const;
	uint32 GetArrangeId() const;
	uint32 GetActMoveId() const;
	GfEnemyState GetState() const;
	GfEnemyState GetNextFieldState() const;
	mm::Vec3 GetMoveDir() const;
	float GetSpeed(GfEnemyMoveSpeed InMoveSpeed) const;
	float GetAcceleration(GfEnemyMoveSpeed InPrevMoveSpeed, GfEnemyMoveSpeed InMoveSpeed) const;
	float GetCollisionRadius() const;
	float GetDrawDuration() const;
	const mm::Vec3& GetPosition() const;
	const mm::Quat& GetRotation() const;
	const fw::Transform& GetTransform() const;
	const fw::Transform& GetPlayerSearchTransform() const;
	bool IsStateCondMatch(GfEnemyState InState) const;
	bool IsFloat() const;
	bool IsFly() const;
	bool IsFlyInsect() const;
	bool IsFlyCircle() const;
	bool IsSquadLeader() const;
	bool IsSquadMember() const;
	bool IsTurnEnd() const;
	bool IsLocalSteerIgnore(GfObjHandle InObjHandle);
	bool IsArrivedToGoal() const;
	bool IsLure() const;
	bool IsParty() const;
	bool IsOtherMemberBattle() const;
	bool IsOtherMemberHome() const;

private:
	navi::Obj* NaviObj = nullptr;
	mm::Vec3 Velocity = mm::Vec3::Zero;
	mm::Vec3 GoalPosition = mm::Vec3::Zero;
	float AngularVelocity = 0.0f;
	float BattleChangeElapsed = 0.0f;
	float BattleChangeDelay = 0.0f;
	float DrawDuration = 0.0f;
	float DrawElapsed = 0.0f;
	float GoalAcceptanceRadius = 1.0f;
	float GoalAcceptanceHeight = 2.0f;
	float MoveLineAngleThreshold = mm::Math::DegToRad(10.0f);
	float MoveCurveAngleThreshold = mm::Math::DegToRad(45.0f);
	uint8 AreaMoveDirChance = 50;
	uint8 AreaMoveDistMin = 50;
	uint8 AreaMoveDistMax = 100;
	uint8 MoveParamIndex = 0;
	uint8 PartyType = 0;
	GfEnemyActType ActType = GfEnemyActType_Walk;
	mm::Ref<GfMenuCallContext> MenuCallContext;
	GfFieldUndulator Undulator;
	GfFieldEnemyDamage Damage;
	GfFieldExecCmdTurn<GfComAsm> ExecCmdTurn;
	GfFieldEnemyMoveSpeed MoveSpeed;
	GfFieldLocalSteer LocalSteer;
	GfFieldPitchRoll PitchRoll;
	GfFieldEnemySensor EnemySensor;
	gmk::SquadNavi SquadNavi;
	bool bNoIdleSpawn = false;
	bool bChangeBattle = false;
	bool bChangeBattleAfterIdle = false;
	bool bLanded = false;
	bool bNoNaviMesh = false;
	bool bGravity = true;
	bool bReturnHome = false;
	bool bLure = false;
	bool bEnableTarget = true;
	bool bBattleLock = false;
	bool bBattleLockFree = false;
	mm::Ref<fw::ReferenceFrame> LookPointFrame;
	mm::InlineBitmap<GF_HAND_COUNT> HideWeaponBitmap;
	mm::InlineBitmap<GF_HAND_COUNT> ShowWeaponBitmap;
	ai::Fsm<GfEnemyStateBase> StateMachine;

	class StateBattleBase : public GfEnemyStateBase
	{
	protected:
		virtual void OnUpdate(GfComBehaviorEnemy* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo) override;
		virtual void PreUpdate(GfComBehaviorEnemy* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo);
		virtual void Update(GfComBehaviorEnemy* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo);
		virtual void PostUpdate(GfComBehaviorEnemy* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo);
	};

	class StateBattleActionBase : public StateBattleBase
	{
	protected:
		virtual bool ReceiveMessage(GfComBehaviorEnemy* InBehaviorComponent, fw::MessageObj* InSender, fw::Message& InMsg) override;
		virtual void PreUpdate(GfComBehaviorEnemy* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo) override;
		virtual void Update(GfComBehaviorEnemy* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo) override;
		virtual void PostUpdate(GfComBehaviorEnemy* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo) override;
		void ProcMsgObjNotifyAsmCallback(GfComBehaviorEnemy* InBehaviorComponent, fw::MessageObj* InSender, const GfMsgObjNotifyAsmCallback& InMsg);
	};

	class StateBattle : public StateBattleActionBase
	{
		virtual void OnEnter(GfComBehaviorEnemy* InBehaviorComponent, GfEnemyStateBase* InPrevState) override;
		virtual void OnLeave(GfComBehaviorEnemy* InBehaviorComponent, GfEnemyStateBase* InNextState) override;
		virtual void Update(GfComBehaviorEnemy* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo) override;

		bool CheckReturnHome(btl::Character* InBattleCharacter, GfComBehaviorEnemy* InBehaviorComponent);

		mm::Vec3 EnterPosition = mm::Vec3::Zero;
		float AreaSize = 60.0f;
		float AreaInterval = 40.0f;
		uint8 AreaType = 0;
		float SpBenkeiMessageRemaining = 0.0f;
	};

	class StateFieldIdle : public GfEnemyStateBase
	{
		virtual void OnEnter(GfComBehaviorEnemy* InBehaviorComponent, GfEnemyStateBase* InPrevState) override;
		virtual void OnLeave(GfComBehaviorEnemy* InBehaviorComponent, GfEnemyStateBase* InNextState) override;
		virtual void OnUpdate(GfComBehaviorEnemy* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo) override;
		void SeqFlyInsectIdle(GfComBehaviorEnemy* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo);
		void SeqOthersIdle(GfComBehaviorEnemy* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo);

		float Elapsed = 0.0f;
		float Duration = 0.0f;
		GfFieldExecCmd<GfComAsm> ExecCmd;
		mm::MemberFunction<void(StateFieldIdle::*)(GfComBehaviorEnemy*, const fw::UpdateInfo&)> UpdateFunc;
	};

	class StateFieldSpawn : public GfEnemyStateBase
	{
		virtual void OnEnter(GfComBehaviorEnemy* InBehaviorComponent, GfEnemyStateBase* InPrevState) override;
		virtual void OnLeave(GfComBehaviorEnemy* InBehaviorComponent, GfEnemyStateBase* InNextState) override;
		virtual void OnUpdate(GfComBehaviorEnemy* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo) override;
	};

	class StateFieldAreaMove : public GfEnemyStateBase
	{
		virtual void OnEnter(GfComBehaviorEnemy* InBehaviorComponent, GfEnemyStateBase* InPrevState) override;
		virtual void OnUpdate(GfComBehaviorEnemy* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo) override;
		bool GetGoalPosRandom(mm::Vec3& OutGoalPosition, GfComBehaviorEnemy* InBehaviorComponent);
		bool GetGoalPosCircle(mm::Vec3& OutGoalPosition, GfComBehaviorEnemy* InBehaviorComponent);
		bool GetGoalPosWater(mm::Vec3& OutGoalPosition, GfComBehaviorEnemy* InBehaviorComponent);
		void SeqInitGoalPos(GfComBehaviorEnemy* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo);
		void SeqWaitTurnEnd(GfComBehaviorEnemy* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo);
		void SeqMoveToGoal(GfComBehaviorEnemy* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo);
		void SeqWaitMoveEnd(GfComBehaviorEnemy* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo);
		void SeqChangeState(GfComBehaviorEnemy* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo);

		GfEnemyAreaMoveType MoveType = GfEnemyAreaMoveType_None;
		float Elapsed = 0.0f;
		bool bInvertCircle = false;
		GfFieldExecCmd<GfComAsm> ExecCmd;
		mm::MemberFunction<void(StateFieldAreaMove::*)(GfComBehaviorEnemy*, const fw::UpdateInfo&)> UpdateFunc;
	};

	class StateFieldMove : public GfEnemyStateBase
	{
		virtual void OnEnter(GfComBehaviorEnemy* InBehaviorComponent, GfEnemyStateBase* InPrevState) override;
		virtual void OnLeave(GfComBehaviorEnemy* InBehaviorComponent, GfEnemyStateBase* InNextState) override;
		virtual void OnUpdate(GfComBehaviorEnemy* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo) override;
		void UpdateMoveSpeed(GfComBehaviorEnemy* InBehaviorComponent);
		void UpdateRouteNavi(GfComBehaviorEnemy* InBehaviorComponent);
		void SeqInitGoalPos(GfComBehaviorEnemy* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo);
		void SeqIdleInfinite(GfComBehaviorEnemy* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo);
		void SeqWaitIdleAtRoutePoint(GfComBehaviorEnemy* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo);
		void SeqWaitTurnEndAtRoutePoint(GfComBehaviorEnemy* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo);
		void SeqPlayMotionAtRoutePoint(GfComBehaviorEnemy* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo);
		void SeqPlayMotionEndAtRoutePoint(GfComBehaviorEnemy* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo);
		void SeqWaitSyncLocomotion(GfComBehaviorEnemy* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo);
		void SeqWaitTurnEnd(GfComBehaviorEnemy* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo);
		void SeqUpdateMove(GfComBehaviorEnemy* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo);
		void SeqWaitIdleBeforeLanding(GfComBehaviorEnemy* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo);
		void SeqMoveToBeginLanding(GfComBehaviorEnemy* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo);
		void SeqLandingIdle(GfComBehaviorEnemy* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo);
		void SeqWaitTakeOffEnd(GfComBehaviorEnemy* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo);

		GfEnemyMoveFlags MoveFlags = GfEnemyMoveFlag_None;
		GfEnemyMoveType MoveType = GfEnemyMoveType_None;
		GfEnemyRoutePointIdleType IdleType = GfEnemyRoutePointIdleType_None;
		bool bStopAtEnd = false;
		bool bIdleTurn = false;
		uint32 GoalPointIndex = NO_INDEX;
		float Elapsed = 0.0f;
		float SpeedChangeElapsed = 0.0f;
		float SpeedChangeTime = 5.0f;
		float IdleTurnAngle = 0.0f;
		float IdleDuration = 0.0f;
		mm::Vec3 LandingSpeed = mm::Vec3::Zero;
		GfFieldExecCmd<GfComAsm> ExecCmd;
		mm::MemberFunction<void(StateFieldMove::*)(GfComBehaviorEnemy*, const fw::UpdateInfo&)> UpdateFunc;
	};

	class StateFieldHome : public GfEnemyStateBase
	{
		virtual void OnEnter(GfComBehaviorEnemy* InBehaviorComponent, GfEnemyStateBase* InPrevState) override;
		virtual void OnUpdate(GfComBehaviorEnemy* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo) override;
		void SeqWaitIdle(GfComBehaviorEnemy* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo);
		void SeqInitHomePos(GfComBehaviorEnemy* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo);
		void SeqWaitTurnEnd(GfComBehaviorEnemy* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo);
		void SeqMoveToHomePos(GfComBehaviorEnemy* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo);

		bool bDestroy = false;
		float Elapsed = 0.0f;
		GfFieldExecCmd<GfComAsm> ExecCmd;
		mm::MemberFunction<void(StateFieldHome::*)(GfComBehaviorEnemy*, const fw::UpdateInfo&)> UpdateFunc;
	};

	class StateFieldSquadMember : public GfEnemyStateBase
	{
		virtual void OnEnter(GfComBehaviorEnemy* InBehaviorComponent, GfEnemyStateBase* InPrevState) override;
		virtual void OnUpdate(GfComBehaviorEnemy* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo) override;
		void SeqUpdateIdle(GfComBehaviorEnemy* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo);
		void SeqUpdateMove(GfComBehaviorEnemy* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo);
		void SeqWaitTurnEnd(GfComBehaviorEnemy* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo);

		float GoalDistance = 0.0f;
		bool bGoalReached = false;
		GfFieldExecCmd<GfComAsm> ExecCmd;
		mm::MemberFunction<void(StateFieldSquadMember::*)(GfComBehaviorEnemy*, const fw::UpdateInfo&)> UpdateFunc;
	};

	class StateFieldBlade : public GfEnemyStateBase
	{
		virtual void OnEnter(GfComBehaviorEnemy* InBehaviorComponent, GfEnemyStateBase* InPrevState) override;
		virtual void OnUpdate(GfComBehaviorEnemy* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo) override;
		void SeqWaitIdle(GfComBehaviorEnemy* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo);
		void SeqIdle(GfComBehaviorEnemy* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo);
		void SeqMoveToDriver(GfComBehaviorEnemy* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo);

		GfFieldExecCmd<GfComAsm> ExecCmd;
		mm::MemberFunction<void(StateFieldBlade::*)(GfComBehaviorEnemy*, const fw::UpdateInfo&)> UpdateFunc;
	};
};

MM_NAMESPACE_END()
