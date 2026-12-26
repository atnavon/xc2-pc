#pragma once

#include "gf.h"

#include "GfComBehavior.h"
#include "GfEnvSensor.h"
#include "GfPcCommon.h"

#include "ai/Hfsm.h"

#include "mm/InlineString.h"
#include "mm/UniquePtr.h"

MM_NAMESPACE(gf)

enum GfPcState : uint32
{
	GfPcState_Field,
	GfPcState_FieldOnGround,
	GfPcState_FieldStart,
	GfPcState_FieldIdle,
	GfPcState_FieldIdleTurn,
	GfPcState_FieldStopBrake,
	GfPcState_FieldMoveCommon,
	GfPcState_FieldMove,
	GfPcState_FieldTurn,
	GfPcState_FieldAccess,
	GfPcState_FieldTalk,
	GfPcState_FieldAir,
	GfPcState_FieldJump,
	GfPcState_FieldLand,
	GfPcState_FieldLandBig,
	GfPcState_FieldFall,
	GfPcState_FieldPrepareBigJump,
	GfPcState_FieldBigJump,
	GfPcState_FieldWater,
	GfPcState_FieldWaterNormal,
	GfPcState_FieldWaterIdle,
	GfPcState_FieldWaterIdleTurn,
	GfPcState_FieldWaterSwim,
	GfPcState_FieldWaterBrake,
	GfPcState_FieldWaterDive,
	GfPcState_FieldWaterSink,
	GfPcState_FieldWaterRise,
	GfPcState_FieldWaterSwimSink,
	GfPcState_FieldWaterSwimRise,
	GfPcState_FieldWaterPrepareWarp,
	GfPcState_FieldWaterWarpDive,
	GfPcState_FieldWaterWarpRise,
	GfPcState_FieldWaterWarpRiseBuddy,
	GfPcState_FieldWaterDead,
	GfPcState_FieldWaterDeadDive,
	GfPcState_FieldWaterDeadSink,
	GfPcState_FieldWaterDeadRise,
	GfPcState_FieldWaterDeadIdle,
	GfPcState_FieldWall,
	GfPcState_FieldWallPerformance,
	GfPcState_FieldWallAdsorptionGround,
	GfPcState_FieldWallAdsorptionAir,
	GfPcState_FieldWallAdsorptionUnderGround,
	GfPcState_FieldWallClimbEnd,
	GfPcState_FieldWallLand,
	GfPcState_FieldOnWall,
	GfPcState_FieldWallIdle,
	GfPcState_FieldWallMove,
	GfPcState_FieldWallPrepareJump,
	GfPcState_FieldWallJump,
	GfPcState_FieldWallJumpStart,
	GfPcState_FieldWallJumpMove,
	GfPcState_FieldWallJumpEnd,
	GfPcState_FieldSlide,
	GfPcState_FieldSlideMove,
	GfPcState_FieldSlideLandBrake,
	GfPcState_FieldLure,
	GfPcState_FieldRideOn,
	GfPcState_FieldDead,
	GfPcState_FieldAlive,
	GfPcState_FieldAirDead,
	GfPcState_FieldExtraControl,
	GfPcState_Battle,
	GfPcState_BattleStart,
	GfPcState_BattleIdle,
	GfPcState_BattlePutOutWeapon,
	GfPcState_BattlePutAwayWeapon,
	GfPcState_BattleMove,
	GfPcState_BattleKizunaMax,
	GfPcState_BattleAttack,
	GfPcState_BattleArts,
	GfPcState_BattleBladeArts,
	GfPcState_BattleBladeChange,
	GfPcState_BattleSpAttack,
	GfPcState_BattleSupport,
	GfPcState_BattleBladeGuard,
	GfPcState_BattleRepelled,
	GfPcState_BattleDown,
	GfPcState_BattleKnockback,
	GfPcState_BattleBreak,
	GfPcState_BattleDead,
	GfPcState_BattleRescue,
	GfPcState_BattleMindEye,
	GfPcState_BattleOCG,
	GfPcState_BattleHanaBusterReboot,
	GfPcState_BattleFormationChange,
	GfPcState_COUNT,
};

struct GfPcStateEvent
{
	fw::MessageObj* Sender;
	fw::Message* Message;
};

class GfPcStateBase : public ai::State<GfPcStateBase, GfPcState, GfComBehaviorPc*, const fw::UpdateInfo&, const GfPcStateEvent&>
{
public:
	virtual bool OnEvent(GfComBehaviorPc* InBehaviorComponent, const GfPcStateEvent& InEvent) override
	{
		return ReceiveMessage(InBehaviorComponent, InEvent.Sender, *InEvent.Message);
	}

	virtual bool ReceiveMessage(GfComBehaviorPc* InBehaviorComponent, fw::MessageObj* InSender, fw::Message& InMsg)
	{
		return false;
	}
};

struct GfComBehaviorPcParams
{
	GfPcState State = GfPcState_Field;
};

class GfComBehaviorPc : public GfComBehavior
{
public:
	MM_RTTI_CHILD(GfComBehaviorPc, GfComBehavior);

	GfComBehaviorPc();
	virtual ~GfComBehaviorPc() override;
	virtual bool ReceiveMessage(fw::MessageObj* InSender, fw::Message& InMsg) override;
	virtual void Update(const fw::UpdateInfo& InUpdateInfo) override;
	virtual void ProcAsmCallback(GfComAsm* InAsmComponent, const GfAsmCallbackData& InData) override;
	virtual void Cleanup() override;
	void Setup(const GfComBehaviorPcParams& InParams);
	void RegisterFieldStates();
	void RegisterBattleStates();
	void IntegrateMove(const fw::UpdateInfo& InUpdateInfo);
	void IntegrateMoveNormal(const fw::UpdateInfo& InUpdateInfo, GfComPropertyPc* InPropertyComponent);
	void IntegrateMoveWaterDive(const fw::UpdateInfo& InUpdateInfo, GfComPropertyPc* InPropertyComponent);
	void IntegrateMoveWall(const fw::UpdateInfo& InUpdateInfo, GfComPropertyPc* InPropertyComponent);
	bool Warp();
	bool WarpBattle(GfComPropertyPc* InPropertyComponent);
	bool WarpExternal(GfComPropertyPc* InPropertyComponent, const fw::Transform& InTransform);
	bool WarpFallDead(GfComPropertyPc* InPropertyComponent);
	bool WarpNormal(GfComPropertyPc* InPropertyComponent);
	bool WarpWall(GfComPropertyPc* InPropertyComponent);
	void OnWarp(GfComPropertyPc* InPropertyComponent);
	void OnWarpNormal(GfComPropertyPc* InPropertyComponent);
	void OnWarpWall(GfComPropertyPc* InPropertyComponent);
	void OnWarpBattle(GfComPropertyPc* InPropertyComponent);
	void OnWarpFallDead(GfComPropertyPc* InPropertyComponent);
	void OnWarpBeforeTransform(GfComPropertyPc* InPropertyComponent);
	void OnWarpAfterTransform(GfComPropertyPc* InPropertyComponent);
	void OnLandSliding();
	void NotifyGround();
	void NotifyTurn();
	void NotifyJumpEnd();
	void NotifySkillAction(bool bInStart);
	void NotifyRiderEvent(GfPcRiderEventType InType);
	void NotifyDead(GfDeadType InType, bool bInPlayerDeadSequence);
	void NotifyRevival();
	void ApplyFieldDamage(uint32 InDamageRate);
	void RequestGetOffRider();
	void StartWaterWarpFade();
	void SetTarget(GfObjHandle InObjHandle);
	void SendMessageToBuddy(fw::Message& InMsg);
	void SendMessageToRider(fw::Message& InMsg);
	void SendMessageToDrivers(fw::Message& InMsg);
	void SendMessageToBlades(fw::Message& InMsg);
	void SendMessageToOthers(fw::Message& InMsg);
	void SendMessageMainChar(fw::Message& InMsg);
	void SendMessageWallChildren(fw::Message& InMsg);
	void ReflectionAdsorption();
	void ResetCameraForWall(float InDuration);
	void ResetHeadColiPosition(const fw::Transform& InTransform);
	mm::Vec3 CalcHeadColiPosition(float InHeadDistance, const fw::Transform& InTransform);
	void DetectHead(GfComPropertyPc* InPropertyComponent, fw::ColiObj* InColiObj, const mm::Vec3& InGravity, fw::Transform& InOutTransform);
	void ProcMsgPcGetState(fw::MessageObj* InSender, GfMsgPcGetState& InMsg);
	void ProcMsgPcResetState(fw::MessageObj* InSender, GfMsgPcResetState& InMsg);
	void ProcMsgPcGetLookPoint(fw::MessageObj* InSender, GfMsgPcGetLookPoint& InMsg);
	void ProcMsgPcApplyFieldDamage(fw::MessageObj* InSender, GfMsgPcApplyFieldDamage& InMsg);
	void ProcMsgPcFieldWarp(fw::MessageObj* InSender, GfMsgPcFieldWarp& InMsg);
	void ProcMsgPcFieldReqFallDeadMotion(fw::MessageObj* InSender, GfMsgPcFieldReqFallDeadMotion& InMsg);
	void ProcMsgPcFieldNotifyWallEvent(fw::MessageObj* InSender, GfMsgPcFieldNotifyWallEvent& InMsg);
	void ProcMsgPcFieldNotifyWallJumpStart(fw::MessageObj* InSender, GfMsgPcFieldNotifyWallJumpStart& InMsg);
	void ProcMsgPcFieldNotifyBigJumpStart(fw::MessageObj* InSender, GfMsgPcFieldNotifyBigJumpStart& InMsg);
	void ProcMsgPcFieldNotifyWaterWarp(fw::MessageObj* InSender, GfMsgPcFieldNotifyWaterWarp& InMsg);
	void ProcMsgPcFieldNotifyWaterWarpBuddy(fw::MessageObj* InSender, GfMsgPcFieldNotifyWaterWarpBuddy& InMsg);
	void ProcMsgPcFieldGetAccessTarget(fw::MessageObj* InSender, GfMsgPcFieldGetAccessTarget& InMsg);
	void ProcMsgPcFieldElevatorWarp(fw::MessageObj* InSender, GfMsgPcFieldElevatorWarp& InMsg);
	void ProcMsgPcFieldGetFallMaxHeight(fw::MessageObj* InSender, GfMsgPcFieldGetFallMaxHeight& InMsg);
	void ProcMsgPcFieldSetFallMaxHeight(fw::MessageObj* InSender, GfMsgPcFieldSetFallMaxHeight& InMsg);
	void ProcMsgGameChangeTarget(fw::MessageObj* InSender, GfMsgGameChangeTarget& InMsg);
	void ProcMsgPcFieldChangeControlMode(fw::MessageObj* InSender, GfMsgPcFieldChangeControlMode& InMsg);
	void ProcMsgObjNotifyDamage(fw::MessageObj* InSender, GfMsgObjNotifyDamage& InMsg);
	void ProcMsgObjNotifyDead(fw::MessageObj* InSender, GfMsgObjNotifyDead& InMsg);
	void ProcMsgObjGetVelocity(fw::MessageObj* InSender, GfMsgObjGetVelocity& InMsg);
	void AsmCallbackField(GfComAsm* InAsmComponent, const GfAsmCallbackData& InData);
	void AsmCallbackBattle(GfComAsm* InAsmComponent, const GfAsmCallbackData& InData);
	void SoundVolumeCallback(const fw::SoundResSourceData& InSourceData, float& OutVolume);
	void SetEnableLookIk(bool bInEnable);
	void SetEnableDownIk(bool bInEnable);
	void SetEnableSpineIk(bool bInEnable);
	void SetEnableSpineRotate(bool bInEnable, float InFadeDuration);
	void SetEnableLookAt(bool bInEnable);
	void SetEnableAccess(bool bInEnable);
	void SetEnableGravity(bool bInEnable);
	void SetEnableFallIntoCollision(bool bInEnable);
	void SetEnableFallTimer(bool bInEnable);
	void SetEnableAttach(bool bInEnable);
	void SetEnableFootstep(bool bInEnable);
	void SetEnableAgentField(bool bInEnable);
	void SetEnableAgentBattle(bool bInEnable);
	void SetEnableFallDistanceChecker(bool bInEnable);
	void SetEnableFallDamage(bool bInEnable);
	void SetEnableWaterSplash(bool bInEnable);
	void SetEnableLure(bool bInEnable);
	void SetEnableHeadDetect(bool bInEnable);
	void SetIdleStatus(bool bInEnable);
	void SetAirStatus(bool bInAir);
	void SetWaterMode(bool bInEnable);
	void SetWallMoveMode(bool bInEnable);
	void SetFallTimer(bool bInEnable);
	void SetSpecialAction(bool bInEnable);
	void SetSpineRotateAngles(float InPitch, float InYaw);
	void SetGroundAnglesForMotion(const mm::Quat& InRotation);
	void SwitchPlacementIk(bool bInSlope);
	void SetPlacementDownDistance(float InDistance);
	void ResetPlacementDownDistance();
	void ResetHeadCollisionPosition();
	void SetLipSyncSpeed(float InSpeed);
	GfObj* GetAccessTarget() const;
	GfObj* GetLureTarget() const;
	GfObjHandle GetLureTargetHandle() const;
	const void* GetAiParams(uint32 InIndex) const;
	const float* GetFallTimerElapsed() const;
	bool IsBigLandDistance() const;

private:
	mm::UniquePtr<GfPcAgent> Agent;
	ai::Hfsm<GfPcStateBase> StateMachine;
	mm::Ref<fw::ReferenceFrame> LookPointFrame;

	class StateField : public GfPcStateBase
	{
		virtual void OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState) override;
		virtual void OnLeave(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InNextState) override;
		virtual void OnUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo) override;
		virtual bool ReceiveMessage(GfComBehaviorPc* InBehaviorComponent, fw::MessageObj* InSender, fw::Message& InMsg) override;
		void ProcMsgPcBattleStart(GfComBehaviorPc* InBehaviorComponent, fw::MessageObj* InSender, GfMsgPcBattleStart& InMsg);
		void ProcMsgPcFieldRelaySurvive(GfComBehaviorPc* InBehaviorComponent, fw::MessageObj* InSender, GfMsgPcFieldRelaySurvive& InMsg);
		void ProcMsgObjNotifyDamage(GfComBehaviorPc* InBehaviorComponent, fw::MessageObj* InSender, GfMsgObjNotifyDamage& InMsg);
		void ProcMsgObjNotifyDead(GfComBehaviorPc* InBehaviorComponent, fw::MessageObj* InSender, GfMsgObjNotifyDead& InMsg);
		void OnDead(GfComBehaviorPc* InBehaviorComponent, GfDeadType InDeadType);
	};

	class StateFieldOnGround : public GfPcStateBase
	{
		virtual void OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState) override;
		virtual void OnLeave(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InNextState) override;
		virtual void OnUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo) override;

		bool bAccess = false;
		bool bLure = false;
	};

	class StateFieldStart : public GfPcStateBase
	{
		virtual void OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState) override;
		virtual void OnLeave(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InNextState) override;
		virtual void OnUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo) override;
	};

	class StateFieldIdle : public GfPcStateBase
	{
		virtual void OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState) override;
		virtual void OnLeave(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InNextState) override;
		virtual void OnUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo) override;
		virtual bool ReceiveMessage(GfComBehaviorPc* InBehaviorComponent, fw::MessageObj* InSender, fw::Message& InMsg) override;
		void ProcMsgPcFieldBigJump(GfComBehaviorPc* InBehaviorComponent, fw::MessageObj* InSender, GfMsgPcFieldBigJump& InMsg);
		void ProcMsgPcFieldSetUniqueMotion(GfComBehaviorPc* InBehaviorComponent, fw::MessageObj* InSender, GfMsgPcFieldSetUniqueMotion& InMsg);
		void ProcMsgPcFieldTestEnableUniqueMotion(GfComBehaviorPc* InBehaviorComponent, fw::MessageObj* InSender, GfMsgPcFieldTestEnableUniqueMotion& InMsg);
		bool IsEnableUniqueMotion(GfComBehaviorPc* InBehaviorComponent);
		bool CheckUniqueMotionSpace(GfComBehaviorPc* InBehaviorComponent);
	};

	class StateFieldIdleTurn : public GfPcStateBase
	{
		virtual void OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState) override;
		virtual void OnLeave(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InNextState) override;
		virtual void OnUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo) override;

		mm::Vec3 InputDir = mm::Vec3::Zero;
	};

	class StateFieldStopBrake : public GfPcStateBase
	{
		virtual void OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState) override;
		virtual void OnUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo) override;

		bool bEnd = false;
	};

	class StateFieldMoveCommon : public GfPcStateBase
	{
		virtual void OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState) override;
		virtual void OnUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo) override;

		float NoInputElapsed = 0.0f;
	};

	class StateFieldMove : public GfPcStateBase
	{
		virtual void OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState) override;
		virtual void OnLeave(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InNextState) override;
		virtual void OnUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo) override;

		mm::InlineQueue<GfPcInputHistoryInfo, 16> InputHistory;
	};

	class StateFieldTurn : public GfPcStateBase
	{
		virtual void OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState) override;
		virtual void OnLeave(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InNextState) override;
		virtual void OnUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo) override;

		bool bIdleTurn = false;
		mm::Vec3 TargetDir = mm::Vec3::Zero;
	};

	class StateFieldAccess : public GfPcStateBase
	{
		virtual void OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState) override;
		virtual void OnLeave(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InNextState) override;
		virtual void OnUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo) override;

		GfObjHandle TargetObjHandle;
	};

	class StateFieldTalk : public GfPcStateBase
	{
		virtual void OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState) override;
		virtual void OnLeave(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InNextState) override;
		virtual void OnUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo) override;
		virtual bool ReceiveMessage(GfComBehaviorPc* InBehaviorComponent, fw::MessageObj* InSender, fw::Message& InMsg) override;
		void ProcMsgGameTalkAction(GfComBehaviorPc* InBehaviorComponent, fw::MessageObj* InSender, GfMsgGameTalkAction& InMsg);
		void ProcMsgGameLipAction(GfComBehaviorPc* InBehaviorComponent, fw::MessageObj* InSender, GfMsgGameLipAction& InMsg);
		void ProcMsgGameSetLipWeight(GfComBehaviorPc* InBehaviorComponent, fw::MessageObj* InSender, GfMsgGameSetLipWeight& InMsg);

		GfObjHandle TargetObjHandle;
	};

	class StateFieldAir : public GfPcStateBase
	{
		virtual void OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState) override;
		virtual void OnLeave(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InNextState) override;
		virtual void OnUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo) override;
	};

	class StateFieldJump : public GfPcStateBase
	{
		virtual void OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState) override;
		virtual void OnLeave(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InNextState) override;
		virtual void OnUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo) override;

		bool bSlideJump = false;
		float Elapsed = 0.0f;
		float FallSpeed = 0.0f;
	};

	class StateFieldLand : public GfPcStateBase
	{
		virtual void OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState) override;
		virtual void OnLeave(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InNextState) override;
		virtual void OnUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo) override;
	};

	class StateFieldLandBig : public GfPcStateBase
	{
		virtual void OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState) override;
		virtual void OnLeave(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InNextState) override;
		virtual void OnUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo) override;
	};

	class StateFieldFall : public GfPcStateBase
	{
		virtual void OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState) override;
		virtual void OnLeave(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InNextState) override;
		virtual void OnUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo) override;
	};

	class StateFieldPrepareBigJump : public GfPcStateBase
	{
		virtual void OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState) override;
		virtual void OnLeave(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InNextState) override;
		virtual void OnUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo) override;
		virtual bool ReceiveMessage(GfComBehaviorPc* InBehaviorComponent, fw::MessageObj* InSender, fw::Message& InMsg) override;
		void ProcMsgPcFieldNotifyBigJump(GfComBehaviorPc* InBehaviorComponent, fw::MessageObj* InSender, GfMsgPcFieldNotifyBigJump& InMsg);
	};

	class StateFieldBigJump : public GfPcStateBase
	{
		virtual void OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState) override;
		virtual void OnLeave(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InNextState) override;
		virtual void OnUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo) override;

		fw::Transform StartTransform;
		float JumpHeight = 0.0f;
		float ElapsedTime = 0.0f;
		float LandTime = 0.0f;
		float JumpDuration = 0.0f;
		float UpTime = 0.0f;
		bool bJumpAnim = false;
	};

	class StateFieldWater : public GfPcStateBase
	{
		virtual void OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState) override;
		virtual void OnLeave(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InNextState) override;
		virtual void OnUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo) override;
	};

	class StateFieldWaterNormal : public GfPcStateBase
	{
		virtual void OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState) override;
		virtual void OnLeave(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InNextState) override;
		virtual void OnUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo) override;
		virtual bool ReceiveMessage(GfComBehaviorPc* InBehaviorComponent, fw::MessageObj* InSender, fw::Message& InMsg) override;
		void ProcMsgPcFieldWaterWarp(GfComBehaviorPc* InBehaviorComponent, fw::MessageObj* InSender, GfMsgPcFieldWaterWarp& InMsg);
		void ProcMsgPcFieldRelaySurvive(GfComBehaviorPc* InBehaviorComponent, fw::MessageObj* InSender, GfMsgPcFieldRelaySurvive& InMsg);
		void ProcMsgPcFieldWaterWarpBuddy(GfComBehaviorPc* InBehaviorComponent, fw::MessageObj* InSender, GfMsgPcFieldWaterWarpBuddy& InMsg);
		void ProcMsgObjNotifyDead(GfComBehaviorPc* InBehaviorComponent, fw::MessageObj* InSender, GfMsgObjNotifyDead& InMsg);
	};

	class StateFieldWaterIdle : public GfPcStateBase
	{
		virtual void OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState) override;
		virtual void OnLeave(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InNextState) override;
		virtual void OnUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo) override;
	};

	class StateFieldWaterIdleTurn : public GfPcStateBase
	{
		virtual void OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState) override;
		virtual void OnLeave(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InNextState) override;
		virtual void OnUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo) override;

		mm::Vec3 InputDir = mm::Vec3::Zero;
	};

	class StateFieldWaterSwim : public GfPcStateBase
	{
		virtual void OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState) override;
		virtual void OnUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo) override;

		mm::InlineQueue<GfPcInputHistoryInfo, 16> InputHistory;
	};

	class StateFieldWaterBrake : public GfPcStateBase
	{
		virtual void OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState) override;
		virtual void OnUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo) override;

		bool bEnd = false;
	};

	class StateFieldWaterDive : public GfPcStateBase
	{
		virtual void OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState) override;
		virtual void OnLeave(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InNextState) override;
		virtual bool ReceiveMessage(GfComBehaviorPc* InBehaviorComponent, fw::MessageObj* InSender, fw::Message& InMsg) override;
		void ProcMsgPcFieldRelaySurvive(GfComBehaviorPc* InBehaviorComponent, fw::MessageObj* InSender, GfMsgPcFieldRelaySurvive& InMsg);
		void ProcMsgObjNotifyDead(GfComBehaviorPc* InBehaviorComponent, fw::MessageObj* InSender, GfMsgObjNotifyDead& InMsg);
	};

	class StateFieldWaterSink : public GfPcStateBase
	{
		virtual void OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState) override;
		virtual void OnUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo) override;

		float ElapsedTime = 0.0f;
	};

	class StateFieldWaterRise : public GfPcStateBase
	{
		virtual void OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState) override;
		virtual void OnUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo) override;
	};

	class StateFieldWaterSwimSink : public GfPcStateBase
	{
		virtual void OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState) override;
		virtual void OnUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo) override;

		float ElapsedTime = 0.0f;
	};

	class StateFieldWaterSwimRise : public GfPcStateBase
	{
		virtual void OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState) override;
		virtual void OnUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo) override;
	};

	class StateFieldWaterPrepareWarp : public GfPcStateBase
	{
		virtual void OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState) override;
		virtual void OnLeave(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InNextState) override;
		virtual void OnUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo) override;
		virtual bool ReceiveMessage(GfComBehaviorPc* InBehaviorComponent, fw::MessageObj* InSender, fw::Message& InMsg) override;
		void ProcMsgPcFieldNotifyWarp(GfComBehaviorPc* InBehaviorComponent, fw::MessageObj* InSender, GfMsgPcFieldNotifyWarp& InMsg);

		bool bReady = false;
	};

	class StateFieldWaterWarpDive : public GfPcStateBase
	{
		virtual void OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState) override;
		virtual void OnLeave(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InNextState) override;
		virtual void OnUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo) override;

		float Elapsed = 0.0f;
		float Duration = 0.0f;
		bool bFade = false;
	};

	class StateFieldWaterWarpRise : public GfPcStateBase
	{
		virtual void OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState) override;
		virtual void OnLeave(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InNextState) override;
		virtual void OnUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo) override;
	};

	class StateFieldWaterWarpRiseBuddy : public GfPcStateBase
	{
		virtual void OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState) override;
		virtual void OnUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo) override;
	};

	class StateFieldWaterDead : public GfPcStateBase
	{
		virtual void OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState) override;
		virtual bool ReceiveMessage(GfComBehaviorPc* InBehaviorComponent, fw::MessageObj* InSender, fw::Message& InMsg) override;
		void ProcMsgPcFieldRelaySurvive(GfComBehaviorPc* InBehaviorComponent, fw::MessageObj* InSender, GfMsgPcFieldRelaySurvive& InMsg);
		void ProcMsgObjNotifyHealHp(GfComBehaviorPc* InBehaviorComponent, fw::MessageObj* InSender, GfMsgObjNotifyHealHp& InMsg);
		void OnAlive(GfComBehaviorPc* InBehaviorComponent);
	};

	class StateFieldWaterDeadDive : public GfPcStateBase
	{
		virtual void OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState) override;
		virtual void OnLeave(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InNextState) override;
	};

	class StateFieldWaterDeadSink : public GfPcStateBase
	{
		virtual void OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState) override;
		virtual void OnUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo) override;

		float Elapsed = 0.0f;
	};

	class StateFieldWaterDeadRise : public GfPcStateBase
	{
		virtual void OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState) override;
		virtual void OnUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo) override;
	};

	class StateFieldWaterDeadIdle : public GfPcStateBase
	{
		virtual void OnUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo) override;
	};

	class StateFieldWall : public GfPcStateBase
	{
		virtual void OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState) override;
		virtual void OnLeave(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InNextState) override;
		virtual void OnUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo) override;
		void FlushWallType(GfComBehaviorPc* InBehaviorComponent);
	};

	class StateFieldWallPerformance : public GfPcStateBase
	{
		virtual void OnLeave(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InNextState) override;
	};

	class StateFieldWallAdsorptionGround : public GfPcStateBase
	{
		virtual void OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState) override;
		virtual void OnUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo) override;
	};

	class StateFieldWallAdsorptionAir : public GfPcStateBase
	{
		virtual void OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState) override;
		virtual void OnUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo) override;

		float ElapsedTime = 0.0f;
		float StartDistance = 0.0f;
	};

	class StateFieldWallAdsorptionUnderGround : public GfPcStateBase
	{
		virtual void OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState) override;
		virtual void OnLeave(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InNextState) override;
		virtual void OnUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo) override;

		fw::Transform OffsetTransform;
		float StartDistance = 0.0f;
	};

	class StateFieldWallClimbEnd : public GfPcStateBase
	{
		virtual void OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState) override;
		virtual void OnLeave(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InNextState) override;
		virtual void OnUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo) override;
	};

	class StateFieldWallLand : public GfPcStateBase
	{
		virtual void OnUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo) override;
	};

	class StateFieldOnWall : public GfPcStateBase
	{
		virtual void OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState) override;
		virtual void OnLeave(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InNextState) override;
		virtual void OnUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo) override;
		virtual bool ReceiveMessage(GfComBehaviorPc* InBehaviorComponent, fw::MessageObj* InSender, fw::Message& InMsg) override;
		void ProcMsgPcFieldWallJump(GfComBehaviorPc* InBehaviorComponent, fw::MessageObj* InSender, GfMsgPcFieldWallJump& InMsg);

		GfEnvObstacleInfo LastWallInfo;
	};

	class StateFieldWallIdle : public GfPcStateBase
	{
		virtual void OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState) override;
		virtual void OnUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo) override;
	};

	class StateFieldWallMove : public GfPcStateBase
	{
		virtual void OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState) override;
		virtual void OnLeave(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InNextState) override;
		virtual void OnUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo) override;
	};

	class StateFieldWallPrepareJump : public GfPcStateBase
	{
		virtual void OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState) override;
		virtual void OnLeave(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InNextState) override;
		virtual void OnUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo) override;
		virtual bool ReceiveMessage(GfComBehaviorPc* InBehaviorComponent, fw::MessageObj* InSender, fw::Message& InMsg) override;
		void ProcMsgPcFieldNotifyWallJump(GfComBehaviorPc* InBehaviorComponent, fw::MessageObj* InSender, GfMsgPcFieldNotifyWallJump& InMsg);

		bool bReady = false;
	};

	class StateFieldWallJump : public GfPcStateBase
	{
		virtual void OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState) override;
		virtual void OnLeave(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InNextState) override;
	};

	class StateFieldWallJumpStart : public GfPcStateBase
	{
		virtual void OnUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo) override;
	};

	class StateFieldWallJumpMove : public GfPcStateBase
	{
		virtual void OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState) override;
		virtual void OnUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo) override;

		float Elapsed = 0.0f;
		float Duration = 0.0f;
		mm::Vec3 StartPos = mm::Vec3::Zero;
		mm::Vec3 EndPos = mm::Vec3::Zero;
	};

	class StateFieldWallJumpEnd : public GfPcStateBase
	{
		virtual void OnUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo) override;
	};

	class StateFieldSlide : public GfPcStateBase
	{
		virtual void OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState) override;
		virtual void OnLeave(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InNextState) override;
	};

	class StateFieldSlideMove : public GfPcStateBase
	{
		virtual void OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState) override;
		virtual void OnLeave(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InNextState) override;
		virtual void OnUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo) override;
	};

	class StateFieldSlideLandBrake : public GfPcStateBase
	{
		virtual void OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState) override;
		virtual void OnUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo) override;
	};

	class StateFieldLure : public GfPcStateBase
	{
		virtual void OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState) override;
		virtual void OnLeave(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InNextState) override;
		virtual void OnUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo) override;

		GfObjHandle TargetObjHandle;
	};

	class StateFieldRideOn : public GfPcStateBase
	{
		virtual void OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState) override;
		virtual void OnLeave(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InNextState) override;
		virtual void OnUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo) override;
		virtual bool ReceiveMessage(GfComBehaviorPc* InBehaviorComponent, fw::MessageObj* InSender, fw::Message& InMsg) override;
		void ProcMsgPcFieldNotifyRiderEvent(GfComBehaviorPc* InBehaviorComponent, fw::MessageObj* InSender, GfMsgPcFieldNotifyRiderEvent& InMsg);
		void SyncMotion(GfComBehaviorPc* InBehaviorComponent);
		uint32 GetVehicleMotionType(GfComAsm* InAsmComponent);
		uint32 GetRiderMotionType(GfComAsm* InAsmComponent);

		mm::InlineQueue<mm::Str32, 8> AsmCommandQueue;
	};

	class StateFieldDead : public GfPcStateBase
	{
		virtual void OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState) override;
		virtual void OnUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo) override;
		virtual bool ReceiveMessage(GfComBehaviorPc* InBehaviorComponent, fw::MessageObj* InSender, fw::Message& InMsg) override;
		void ProcMsgPcFieldRelaySurvive(GfComBehaviorPc* InBehaviorComponent, fw::MessageObj* InSender, GfMsgPcFieldRelaySurvive& InMsg);
		void ProcMsgObjNotifyHealHp(GfComBehaviorPc* InBehaviorComponent, fw::MessageObj* InSender, GfMsgObjNotifyHealHp& InMsg);
		void OnAlive(GfComBehaviorPc* InBehaviorComponent);

		bool bPlayMot = false;
	};

	class StateFieldAlive : public GfPcStateBase
	{
		virtual void OnUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo) override;
	};

	class StateFieldAirDead : public GfPcStateBase
	{
		virtual void OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState) override;
		virtual void OnUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo) override;

		bool bPlayMot = false;
	};

	class StateFieldExtraControl : public GfPcStateBase
	{
		virtual void OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState) override;
		virtual void OnLeave(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InNextState) override;
		virtual void OnUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo) override;
		void SetMode(GfComBehaviorPc* InBehaviorComponent, uint32 InMode);

		uint8 Mode = 0;
	};

	class StateBattleBase : public GfPcStateBase
	{
	protected:
		virtual void OnUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo) override;
		virtual bool ReceiveMessage(GfComBehaviorPc* InBehaviorComponent, fw::MessageObj* InSender, fw::Message& InMsg) override;
		virtual void PreUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo);
		virtual void Update(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo);
		virtual void PostUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo);
		virtual bool IsActionState();
		void ProcMsgObjNotifyDamage(GfComBehaviorPc* InBehaviorComponent, fw::MessageObj* InSender, GfMsgObjNotifyDamage& InMsg);
		void ProcMsgObjNotifyDead(GfComBehaviorPc* InBehaviorComponent, fw::MessageObj* InSender, GfMsgObjNotifyDead& InMsg);
		void ProcMsgObjNotifyHealHp(GfComBehaviorPc* InBehaviorComponent, fw::MessageObj* InSender, GfMsgObjNotifyHealHp& InMsg);
		void ChangeState(GfComBehaviorPc* InBehaviorComponent, GfPcState InState, uint32 InActionParam);

		bool bChangeState = false;
	};

	class StateBattleActionBase : public StateBattleBase
	{
	protected:
		virtual bool ReceiveMessage(GfComBehaviorPc* InBehaviorComponent, fw::MessageObj* InSender, fw::Message& InMsg) override;
		virtual void OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState) override;
		virtual void PreUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo) override;
		virtual void Update(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo) override;
		virtual void PostUpdate(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo) override;
		virtual bool IsActionState() override;
		void ProcMsgPcBattleEnd(GfComBehaviorPc* InBehaviorComponent, fw::MessageObj* InSender, const GfMsgPcBattleEnd& InMsg);
		void ProcMsgObjNotifyAsmCallback(GfComBehaviorPc* InBehaviorComponent, fw::MessageObj* InSender, const GfMsgObjNotifyAsmCallback& InMsg);
	};

	class StateBattle : public StateBattleBase
	{
		virtual void OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState) override;
		virtual void OnLeave(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InNextState) override;
		virtual void Update(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo) override;
	};

	class StateBattleStart : public StateBattleActionBase
	{
		virtual void OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState) override;
		virtual void Update(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo) override;
	};

	class StateBattleDead : public StateBattleActionBase
	{
		virtual void OnEnter(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InPrevState) override;
		virtual void OnLeave(GfComBehaviorPc* InBehaviorComponent, GfPcStateBase* InNextState) override;
		virtual void Update(GfComBehaviorPc* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo) override;

		bool bNotify = false;
	};
};

MM_NAMESPACE_END()
