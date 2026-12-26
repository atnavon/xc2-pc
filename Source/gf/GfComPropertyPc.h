#pragma once

#include "gf.h"

#include "GfComProperty.h"
#include "GfPcCommon.h"

#include "btl/Character.h"

MM_NAMESPACE(gf)

enum GfPcMoveType : uint32
{
	GfPcMoveType_Normal,
	GfPcMoveType_WaterDive,
	GfPcMoveType_Wall,
};

enum GfPcWarpType : uint32
{
	GfPcWarpType_Normal,
	GfPcWarpType_Wall,
	GfPcWarpType_Battle,
	GfPcWarpType_FallDead,
};

enum GfComPropertyPcFlag : uint8
{
	GfComPropertyPcFlag_Field,
	GfComPropertyPcFlag_Battle,
	GfComPropertyPcFlag_Locomotion,
	GfComPropertyPcFlag_Gravity,
	GfComPropertyPcFlag_Landing,
	GfComPropertyPcFlag_Water,
	GfComPropertyPcFlag_InvalidWater,
	GfComPropertyPcFlag_OnSlide,
	GfComPropertyPcFlag_LookIk,
	GfComPropertyPcFlag_Ride,
	GfComPropertyPcFlag_PadControl,
	GfComPropertyPcFlag_Dead,
	GfComPropertyPcFlag_PlayerDeadSequence,
	GfComPropertyPcFlag_EnvDamage,
	GfComPropertyPcFlag_HeadDetect,
	GfComPropertyPcFlag_NoSlide,
	GfComPropertyPcFlag_Salvage,
	GfComPropertyPcFlag_Warp,
	GfComPropertyPcFlag_Dog,
	GfComPropertyPcFlag_LookAt,
	GfComPropertyPcFlag_Idle,
	GfComPropertyPcFlag_WallEnable,
	GfComPropertyPcFlag_Wall,
	GfComPropertyPcFlag_OnWall,
	GfComPropertyPcFlag_OnWallInfo,
	GfComPropertyPcFlag_WallPreventUp,
	GfComPropertyPcFlag_AutoRun,
	GfComPropertyPcFlag_Air,
	GfComPropertyPcFlag_SpecialAction,
	GfComPropertyPcFlag_Slide,
	GfComPropertyPcFlag_BigJumpInfo,
	GfComPropertyPcFlag_WarpInfo,
	GfComPropertyPcFlag_WallJumpInfo,
	GfComPropertyPcFlag_WallDescend,
	GfComPropertyPcFlag_JumpEnable,
	GfComPropertyPcFlag_COUNT,
};

MM_ENUM_BITMAP(GfComPropertyPcFlag, GfComPropertyPcFlags);

enum GfComPropertyPcType : uint32
{
	GfComPropertyPcType_None,
	GfComPropertyPcType_Driver,
	GfComPropertyPcType_Blade,
};

struct GfComPropertyPcParams
{
	GfComPropertyPcType Type = GfComPropertyPcType_None;
	uint32 FormationIndex = NO_INDEX;
	bool bDog = false;
	float HeadDistance = 0.0f;
};

class GfComPropertyPc : public GfComProperty
{
public:
	MM_RTTI_CHILD(GfComPropertyPc, GfComProperty);

	GfComPropertyPc();
	virtual ~GfComPropertyPc() override;
	virtual bool ReceiveMessage(fw::MessageObj* InSender, fw::Message& InMsg) override;
	virtual void Cleanup() override;
	void Setup(const GfComPropertyPcParams& InParams);
	void Flush();
	void FlushWallInfo();
	void WriteBack();
	void ResetParams();
	void ResetStatus();
	void SyncDirection();
	void SetPosition(const mm::Vec3& InPosition);
	void SetRotation(const mm::Quat& InRotation);
	void SetTransform(const fw::Transform& InTransform);
	void SetViewMatrix(const mm::Mat44& InViewMatrix);
	void UpdateWorldDirs();
	void SetEnvSensorCheck(GfEnvSensorFlag InFlag, bool bInEnable);
	void SetPadControl(bool bInEnable);
	void SetField(bool bInEnable);
	void SetDead(bool bInEnable);
	void SetPlayerDeadSequence(bool bInEnable);
	void SetSalvage(bool bInEnable);
	void SetHeadDetect(bool bInEnable);
	void SetGravity(bool bInEnable);
	void SetLookAt(bool bInEnable);
	void SetLookIk(bool bInEnable);
	void SetIdle(bool bInEnable);
	void SetLanding(bool bInEnable);
	void SetSpecialAction(bool bInEnable);
	void SetInvalidWater(bool bInEnable);
	void SetRide(bool bInEnable);
	void SetWarp(bool bInEnable);
	void SetSlide(bool bInEnable);
	void SetOnSlide(bool bInEnable);
	void SetNoSlide(bool bInEnable);
	void SetAir(bool bInEnable);
	void SetWater(bool bInEnable);
	void SetWallEnable(bool bInEnable);
	void SetWall(bool bInEnable);
	void SetOnWall(bool bInEnable);
	void SetWallDescend(bool bInEnable);
	void SetWallPreventUp(bool bInEnable);
	void SetOnWallInfo(const GfEnvObstacleInfo* InWallInfo);
	void SetBigJumpInfo(const GfPcBigJumpInfo* InBigJumpInfo);
	void SetWarpInfo(const GfPcWarpInfo* InWarpInfo);
	void SetWallJumpInfo(const GfPcWallJumpInfo* InWallJumpInfo);
	void PlayVibration(fw::PadVibration InVibration);
	GfPcWallMoveDir DecideWallMoveDir();
	void SetAutoRun(bool bInEnable);
	void ToggleAutoRun();
	void ResetInput();
	void BeginInput();
	void SetInputFlag(GfPcInput InInput);
	void SetInputXY(const mm::Vec2& InValue);
	void SetInputX(float InValue);
	void SetInputY(float InValue);
	void SetInputDirPow(const mm::Vec3& InDirection, float InPower);
	void SetInputAutoRun();
	void SetInputAiIdle();
	float SetInputAiFollow(navi::Obj* InNaviObj, float InGoalDist);
	void SetInputAiFollowWallEnd(const mm::Vec3& InPosition);
	void ProcMsgPcFieldNotifyChangePlayerId(fw::MessageObj* InSender, GfMsgPcFieldNotifyChangePlayerId& InMsg);
	void ProcMsgObjFlushProperty(fw::MessageObj* InSender, GfMsgObjFlushProperty& InMsg);
	void ProcMsgObjGetVelocity(fw::MessageObj* InSender, GfMsgObjGetVelocity& InMsg);
	void SetAsmSpeedMove();
	void SetAsmSpeedSlideBrake();
	void SetAsmSpeedSwim();
	void SetChildFrameHeight(float InHeight);
	void SetWarp(GfPcWarpType InType, const fw::Transform& InTransform);
	void SetWaterDiveMove(bool bInEnable);
	void SetSlideSpeed(float InSpeed);
	void SetSlideDir(const mm::Vec3& InDirection);
	void SetSlideDirForce();
	void SetVelocity(const mm::Vec3& InVelocity);
	void SetCollisionVelocity(const mm::Vec3& InVelocity);
	void SetLocomotion(const fw::Transform& InTransform);
	void ClearLocomotion();
	void SetMoveRunPacket(GfPcMoveRunPacket& InPacket);
	void SetMoveBrakePacket(GfPcMoveBrakePacket& InPacket);
	void SetMoveTurnPacket(GfPcMoveTurnPacket& InPacket, const mm::Vec3& InInputDir);
	void SetMoveIdleTurnPacket(GfPcMoveTurnPacket& InPacket, const mm::Vec3& InInputDir);
	void SetMoveJumpPacket(GfPcMoveJumpPacket& InPacket);
	void SetMoveJumpBackPacket(GfPcMoveJumpBackPacket& InPacket);
	void SetMoveFallPacket(GfPcMoveFallPacket& InPacket);
	void SetMoveLandBrakePacket(GfPcMoveLandBrakePacket& InPacket);
	void SetMoveSlidePacket(GfPcMoveSlidePacket& InPacket);
	void SetMoveSwimPacket(GfPcMoveRunPacket& InPacket);
	void SetMoveWaterTurnPacket(GfPcMoveTurnPacket& InPacket, const mm::Vec3& InInputDir);
	void SetMoveWaterSinkPacket(GfPcMoveWaterSinkPacket& InPacket);
	void SetMoveWaterRisePacket(GfPcMoveWaterRisePacket& InPacket);
	void SetMoveWaterHoleRisePacket(GfPcMoveWaterRisePacket& InPacket);
	void EnterMoveRun();
	void EnterMoveSwim();
	void UpdateMoveRun(const fw::UpdateInfo& InUpdateInfo);
	void UpdateMoveBrake(const fw::UpdateInfo& InUpdateInfo);
	void UpdateMoveTurn(const fw::UpdateInfo& InUpdateInfo, const mm::Vec3& InInputDir);
	void UpdateMoveIdleTurn(const fw::UpdateInfo& InUpdateInfo, const mm::Vec3& InInputDir);
	void UpdateMoveJump(const fw::UpdateInfo& InUpdateInfo);
	void UpdateMoveJumpBack(const fw::UpdateInfo& InUpdateInfo);
	void UpdateMoveFall(const fw::UpdateInfo& InUpdateInfo);
	void UpdateMoveLandBrake(const fw::UpdateInfo& InUpdateInfo);
	void UpdateMoveSlide(const fw::UpdateInfo& InUpdateInfo);
	void UpdateMoveSwim(const fw::UpdateInfo& InUpdateInfo);
	void UpdateMoveWaterTurn(const fw::UpdateInfo& InUpdateInfo, const mm::Vec3& InInputDir);
	void UpdateMoveWaterSink(const fw::UpdateInfo& InUpdateInfo);
	void UpdateMoveWaterRise(const fw::UpdateInfo& InUpdateInfo);
	void UpdateMoveWaterHoleRise(const fw::UpdateInfo& InUpdateInfo);
	void UpdateMoveWall(const fw::UpdateInfo& InUpdateInfo);
	bool IsActiveRangeAccess(const GfPcAccessParams* InParams, GfObjHandle InObjHandle);
	bool IsActiveRangeLure(const GfPcAccessParams* InParams, GfObjHandle InObjHandle);
	bool IsField() const;
	bool IsBattle() const;
	bool IsSalvage() const;
	bool IsMainPc() const;
	bool IsBuddy() const;
	bool IsDog() const;
	bool IsRide() const;
	bool IsPadControl() const;
	bool IsDead() const;
	bool IsPlayerDeadSequence() const;
	bool IsLanding() const;
	bool IsGravity() const;
	bool IsLookAt() const;
	bool IsLookIk() const;
	bool IsIdle() const;
	bool IsWarp() const;
	bool IsHeadDetect() const;
	bool IsWater() const;
	bool IsAir() const;
	bool IsCloud() const;
	bool IsInvalidWater() const;
	bool IsSpecialAction() const;
	bool IsAutoRun() const;
	bool IsJumpEnable() const;
	bool IsSlide() const;
	bool IsOnSlide() const;
	bool IsNoSlide() const;
	bool IsSlideSlope() const;
	bool IsSlideGroundLanding() const;
	bool IsSlideStop() const;
	bool IsStartSlidePosture() const;
	bool IsEndSlidePosture() const;
	bool IsFallFromSlide() const;
	bool IsOnSlideGround() const;
	bool IsBackRangeAir() const;
	bool IsWallEnable() const;
	bool IsWall() const;
	bool IsOnWall() const;
	bool IsOnWallInfo() const;
	bool IsWallDescend() const;
	bool IsWallAdsorption();
	bool IsWallAdsorptionAir();
	bool IsWallAdsorptionUnderWall();
	bool IsWallDetach() const;
	bool IsWallFall() const;
	bool IsWallClimbEnd() const;
	bool IsMovableWall(GfPcWallMoveDir InMoveDir) const;
	bool IsWallUpMove(GfPcWallMoveDir InMoveDir) const;
	bool IsEnableAiWallMove(const mm::Vec2& InInput) const;
	bool IsEnableAiWallPrepare() const;
	bool IsAiWallPreparePosition(const mm::Vec3& InPreparePos) const;
	bool IsEnableAiWallAdsorptionStart(const mm::Vec3& InEnterPos, const mm::Vec3& InPreparePos) const;
	bool IsWallNearPlayer(const mm::Vec3& InPosition) const;
	bool IsWallJumpAnyPlayer() const;
	bool CalcParentPlayerPush(const mm::Vec3& InPosition, float InRange, mm::Vec3& OutVector) const;
	mm::Vec3 CalcAiWallPreparePosition(const mm::Vec3& InPosition, const mm::Plane& InPlane) const;
	mm::Vec2 CalcAiWallFollowInput(const mm::Vec3& InPosition) const;
	bool IsWaterInterruption() const;
	bool IsWaterDiveMove() const;
	bool IsBigSplashFallSpeed() const;
	bool IsSwimFromAir() const;
	bool IsSwimMoveFromAir() const;
	bool IsTurnEndRange(const mm::Vec3& InInputDir) const;
	bool IsTurnRange(mm::InlineQueue<GfPcInputHistoryInfo, 16>& InInputHistory, float InDeltaFrame) const;
	bool IsMove() const;
	bool IsStop(float InNoInputElapsed) const;
	bool IsStuck(float InElapsedTime, float InThreshold) const;
	bool IsMainPcMove() const;
	bool IsBuddyPcMove() const;
	bool IsFollowMainPc(float InFollowDist, float InGoalDist) const;
	bool IsFollowBuddyPc(float InGoalDist) const;
	bool IsNearPlayer(const mm::Vec3& InPosition, float InRange) const;
	bool IgnoreOnGroundJump(float InElapsedTime) const;
	bool IsInputFlag(GfPcInput InInput) const;
	bool HasInputXY() const;
	bool IsInputInverseDir() const;
	bool IsInputInverseDirAutoRun() const;
	mm::Vec2 GetInputXY() const;
	mm::Vec3 GetInputVector() const;
	float GetInputFrontAngle() const;
	float GetInputMoveAngle() const;
	float GetGravity() const;
	float GetSpeedEffect() const;
	float GetSlideSpeed() const;
	const mm::Vec3& GetSlideDir() const;
	const mm::Vec3& GetCollisionVelocity() const;
	const mm::Vec3& GetVelocity() const;
	const mm::Vec3& GetLocalFrontDir() const;
	const mm::Vec3& GetWorldUpDir() const;
	const mm::Vec3& GetWorldRightDir() const;
	float GetChildFrameHeight() const;
	float GetChestHeight() const;
	float GetWaterDepth() const;
	GfPcWaterState GetWaterState() const;
	uint32 GetFormationIndex() const;
	GfPcWallMoveDir GetWallMoveDir() const;
	const GfPcInputParams* GetInputParams() const;
	const GfPcMoveParams* GetMoveParams() const;
	const GfPcWarpParams* GetWarpParams() const;
	const GfPcSlideParams* GetSlideParams() const;
	const GfPcFieldCommonParams* GetCommonParams() const;
	const GfPcFieldBrakeParams* GetBrakeParams() const;
	const GfPcFieldRunParams* GetRunParams() const;
	const GfPcFieldTurnParams* GetTurnParams() const;
	const GfPcFieldTurnParams* GetIdleTurnParams() const;
	const GfPcFieldJumpParams* GetJumpParams() const;
	const GfPcFieldJumpBackParams* GetJumpBackParams() const;
	const GfPcFieldFallDownParams* GetFallDownParams() const;
	const GfPcFieldWaterCommonParams* GetWaterCommonParams() const;
	const GfPcFieldRunParams* GetSwimParams() const;
	const GfPcFieldTurnParams* GetWaterTurnParams();
	const GfPcFieldWaterSinkParams* GetWaterSinkParams() const;
	const GfPcFieldWaterRiseParams* GetWaterRiseParams() const;
	const GfPcFieldWaterRiseParams* GetWaterHoleRiseParams() const;
	const GfPcFieldWallParams* GetWallParams() const;
	const GfPcFieldWallMoveParams* GetWallMoveParams() const;
	const GfPcFieldSlideMoveParams* GetSlideMoveParams() const;
	const GfPcFieldWaterFadeParams* GetWaterFadeParams() const;
	const GfPcAiSensorParams* GetAiSensorParams() const;
	const void* GetAiParams(uint32 InIndex) const;
	const GfPcAiFollowMainParams* GetAiFollowMainParams() const;
	const GfPcAiFollowBuddyParams* GetAiFollowBuddyParams() const;
	const GfPcAiJumpParams* GetAiJumpParams() const;
	const GfPcAiWallParams* GetAiWallParams() const;
	GfObjHandle GetTarget() const;
	GfObjHandle GetBuddyObjHandle() const;
	const fw::Transform& GetTransform() const;
	const fw::Transform& GetPrevTransform() const;
	const fw::Transform& GetPrevPrevTransform() const;
	const fw::Transform& GetLocomotion() const;
	const GfEnvGroundInfo* GetGroundInfo() const;
	const GfEnvWaterInfo* GetWaterInfo() const;
	const GfEnvKillInfo* GetKillPlaneInfo() const;
	const GfEnvObstacleInfo* GetOnWallInfo() const;
	const GfEnvObstacleInfo* GetWallInfoBase() const;
	const GfEnvObstacleInfo* GetClimbWallInfo() const;
	const GfEnvObstacleInfo* GetDescendWallInfo() const;
	const GfEnvGroundInfo* GetClimbEndGroundInfo() const;
	const GfPcBigJumpInfo* GetBigJumpInfo() const;
	const GfPcWarpInfo* GetWarpInfo() const;
	const GfPcWallJumpInfo* GetWallJumpInfo() const;
	GfEnvSensor& GetEnvSensor();
	const GfEnvSensor& GetEnvSensor() const;
	btl::Character* GetBattleCharacter() const;
	btl::CharacterParameter* GetBattleCharacterParameter() const;

private:
	GfComPropertyPcFlags Flags;
	GfComPropertyPcType Type = GfComPropertyPcType_None;
	uint32 FormationIndex = NO_INDEX;
	btl::CharacterHandle BattleCharacterHandle;
	mm::Vec3 Velocity = mm::Vec3::Zero;
	mm::Vec3 CollisionVelocity = mm::Vec3::Zero;
	float VerticalSpeed = 0.0f;
	float AngularVelocity = 0.0f;
	float SlideSpeed = 0.0f;
	float HeadDistance = 0.0f;
	float ChestHeight = 0.0f;
	float AnkleHeight = 0.0f;
	float LandingHeight = 0.0f;
	float WaterHeight = 0.0f;
	float WaterDepth = 0.0f;
	float WallClimbDistance = 0.25f;
	float WallClimbOffset = 0.25f;
	float WallAscendStartHeight = 0.0f;
	float WallAscendStartDistance = 0.0f;
	float WallAscendEndHeight = 0.0f;
	float WallAscendEndDistance = 0.0f;
	float WallDescendStartHeight = 0.0f;
	float WallDescendStartDistance = 0.0f;
	float WallDescendEndHeight = 0.0f;
	float WallDescendEndDistance = 0.0f;
	float WallClimbUpDistance = 0.0f;
	float WallClimbDownDistance = 0.0f;
	float WallClimbSideDistance = 0.0f;
	float ClimbJumpHeight = 0.0f;
	float WaterHoleHeight = 5.0f;
	float UniqueIdleSpace = 0.0f;
	float BattleSpeed = 0.0f;
	bool bBattleKillPlane = false;
	bool bBattleNotLanding = false;
	GfPcWallMoveDir WallMoveDir = GfPcWallMoveDir_INVALID;
	GfEnvObstacleInfo OnWallInfo;
	GfPcBigJumpInfo BigJumpInfo;
	GfPcWarpInfo WarpInfo;
	GfPcWallJumpInfo WallJumpInfo;
	GfObjHandle SkillActionObjHandle;
	GfPcMoveType MoveType = GfPcMoveType_Normal;
	GfPcWaterState WaterState = GfPcWaterState_None;
	GfPcBattleStartCondition BattleStartCondition = GfPcBattleStartCondition_DrawWeapon;
	btl::ReactionType BattleStartReactionType = btl::ReactionType_None;
	uint8 BattleStartReactionLevel = 0;
	uint32 BattleActionParam = 0;
	mm::Vec3 HeadColiPosition = mm::Vec3::Zero;
	mm::Vec3 SlideDir = mm::Vec3::Zero;
	mm::Vec2 InputXY = mm::Vec2::Zero;
	mm::Vec2 PrevInputXY = mm::Vec2::Zero;
	mm::Vec3 AutoRunDir = mm::Vec3::Zero;
	float AutoRunPower = 0.0f;
	uint32 InputBitmap = 0;
	uint32 PrevInputBitmap = 0;
	GfPcWarpType WarpType = GfPcWarpType_Normal;
	fw::Transform WarpTransform;
	fw::Transform LocomotionTransform;
	fw::Transform Transform;
	fw::Transform PrevTransform;
	fw::Transform PrevPrevTransform;
	mm::Vec3 LocalFrontDir = mm::Vec3::Zero;
	mm::Vec3 LocalBackDir = mm::Vec3::Zero;
	mm::Vec3 LocalUpDir = mm::Vec3::Zero;
	mm::Vec3 LocalDownDir = mm::Vec3::Zero;
	mm::Vec3 LocalLeftDir = mm::Vec3::Zero;
	mm::Vec3 LocalRightDir = mm::Vec3::Zero;
	mm::Vec3 CameraFrontDir = mm::Vec3::Zero;
	mm::Vec3 CameraBackDir = mm::Vec3::Zero;
	mm::Vec3 CameraUpDir = mm::Vec3::Zero;
	mm::Vec3 CameraDownDir = mm::Vec3::Zero;
	mm::Vec3 CameraLeftDir = mm::Vec3::Zero;
	mm::Vec3 CameraRightDir = mm::Vec3::Zero;
	mm::Vec3 WorldFrontDir = mm::Vec3::Zero;
	mm::Vec3 WorldBackDir = mm::Vec3::Zero;
	mm::Vec3 WorldUpDir = mm::Vec3::Zero;
	mm::Vec3 WorldDownDir = mm::Vec3::Zero;
	mm::Vec3 WorldLeftDir = mm::Vec3::Zero;
	mm::Vec3 WorldRightDir = mm::Vec3::Zero;
	mm::Ref<const fw::ParamList> CommonParamList;
	mm::Ref<const fw::ParamList> FieldParamList;

	friend class GfComBehaviorPc;
};

MM_NAMESPACE_END()
