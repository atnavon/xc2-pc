#pragma once

#include "gf.h"

MM_NAMESPACE(gf)

enum GfPcAccessType : uint8
{
	GfPcAccessType_None,
	GfPcAccessType_Open,
	GfPcAccessType_Talk,
	GfPcAccessType_Jump,
	GfPcAccessType_Warp,
	GfPcAccessType_Use,
};

enum GfPcFieldActionType : uint8
{
	GfPcFieldActionType_Start,
	GfPcFieldActionType_Stop,
};

enum GfPcSkillEventType : uint8
{
	GfPcSkillEventType_Start,
	GfPcSkillEventType_Stop,
};

enum GfPcWallEventType : uint8
{
	GfPcWallEventType_Enter,
	GfPcWallEventType_Leave,
	GfPcWallEventType_Fall,
	GfPcWallEventType_Move,
};

enum GfPcExtraEventType : uint8
{
	GfPcExtraEventType_JumpEnd,
};

enum GfPcRiderEventType : uint8
{
	GfPcRiderEventType_WallEnter,
	GfPcRiderEventType_WallLeave,
	GfPcRiderEventType_Warp,
};

enum GfPcBattleStartCondition : uint8
{
	GfPcBattleStartCondition_DrawWeapon,
	GfPcBattleStartCondition_Idle,
	GfPcBattleStartCondition_Dead,
	GfPcBattleStartCondition_Reaction,
};

enum GfPcControlMode : uint8
{
	GfPcControlMode_Pad,
	GfPcControlMode_Ai,
	GfPcControlMode_Ride,
};

enum GfPcWallMoveDir : uint8
{
	GfPcWallMoveDir_Up,
	GfPcWallMoveDir_UpRight,
	GfPcWallMoveDir_Right,
	GfPcWallMoveDir_DownRight,
	GfPcWallMoveDir_Down,
	GfPcWallMoveDir_DownLeft,
	GfPcWallMoveDir_Left,
	GfPcWallMoveDir_UpLeft,
	GfPcWallMoveDir_COUNT,
	GfPcWallMoveDir_INVALID = UINT8_MAX,
};

enum GfPcWaterState : uint8
{
	GfPcWaterState_None,
	GfPcWaterState_Walk,
	GfPcWaterState_Wade,
	GfPcWaterState_Swim,
};

enum GfPcInput : uint8
{
	GfPcInput_FieldDecide,
	GfPcInput_FieldLock,
	GfPcInput_FieldJump,
	GfPcInput_FieldWallRelease,
	GfPcInput_FieldLure,
	GfPcInput_BattleStart,
	GfPcInput_BattleEnd,
	GfPcInput_BattleArt1,
	GfPcInput_BattleArt2,
	GfPcInput_BattleArt3,
	GfPcInput_BattleBladeChange1,
	GfPcInput_BattleBladeChange2,
	GfPcInput_BattleBladeChange3,
	GfPcInput_BattleKakusei,
	GfPcInput_RequestPermit1,
	GfPcInput_RequestPermit2,
	GfPcInput_BladeArts,
	GfPcInput_ChainAttack,
	GfPcInput_Rescue,
	GfPcInput_ChangeCameraMode,
	GfPcInput_OrderRally,
	GfPcInput_ChangeTargetR,
	GfPcInput_ChangeTargetL,
	GfPcInput_SwitchAuto,
	GfPcInput_MindEye,
	GfPcInput_OCG,
	GfPcInput_COUNT,
};

struct GfPcInputParams
{
	float Threshold;
};

struct GfPcWallJumpInfo
{
	mm::Vec3 TargetPosition;
	uint32 Id;
};

struct GfPcWarpInfo
{
	mm::Vec3 TargetPosition;
	float TargetRotation;
	uint32 Id;
};

struct GfPcBigJumpInfo
{
	mm::Vec3 TargetPosition;
	float TargetRotation;
	float Height;
	float Duration;
	uint32 Id;
};

struct GfPcAiSensorParams
{
	float StuckThreshold;
	float ObstacleAngle;
	float EnableJumpOffset;
	float EnableJumpCeil;
};

struct GfPcAccessParams
{
	float OffsetFront;
	float AccessRadius;
	float AccessUpper;
	float AccessDown;
};

struct GfPcLookParams
{
	float LookAngle;
	float TargetMoveTime;
	float FadeInTime;
	float ChangeTargetTime;
	float FadeOutTime;
	float ChangeBehaviorTime;
};

struct GfPcGetItemParams
{
	float Radius;
	float Upper;
	float Lower;
};

struct GfPcMoveParams
{
	float Gravity;
	float AdsorptionMin;
	float AdsorptionMax;
	float AdsorptionMaxAngle;
	float CollisionVelocityDamping;
	float CollisionVelocityLaunchMax;
	float BigLandDistance;
	float BigSplashSpeed;
	float JumpRatio;
	float AddMaxSpeedBuddy;
	float AddMaxSpeedBuddySwim;
};

struct GfPcWarpParams
{
	float DistanceHorz;
	float DistanceVert;
	float StuckTime;
	float NaviSearchUp;
	float NaviSearchDown;
	float FadeTime;
	float WallSearchDistance;
	float DistanceHorzWall;
	float DistanceVertWall;
};

struct GfPcSlideParams
{
	float AngleMin;
	float SpeedMax;
	float Gravity;
	float Friction;
	float SlideFriction;
	float StopSpeed;
	float StartTime;
	float StartSpeed;
	float EndSpeed;
	float FallDistance;
	float LandHeight;
	float IgnoreLandTime;
};

struct GfPcCollisionParams
{
	float CapsuleRadius;
	float CapsuleHeight;
	float SphereRadius;
	uint32 Type;
	float HeadDistance;
};

struct GfPcInputHistoryInfo
{
	mm::Vec2 Input;
	float Elapsed = 0.0f;
};

struct GfPcFieldCommonParams
{
	float AccelerationThreshold;
	uint32 StopFrameCount;
	float TurnAngle;
	float TurnEndAngle;
	float TurnInputThreshold;
	float BackAngle;
	float IgnoreTimeJump;
	float WaterSlow;
	float PoisonSlow;
	float StopMotionThreshold;
	float StopMotionThresholdWater;
};

struct GfPcFieldBrakeParams
{
	float Brake;
};

struct GfPcFieldRunParams
{
	float SpeedMin;
	float SpeedMax;
	float Acceleration;
	float Braking;
	float AngularVelocityMin;
	float AngularVelocityMax;
};

struct GfPcFieldTurnParams
{
	float AngularVelocityMin;
	float AngularVelocityMax;
};

struct GfPcFieldJumpParams
{
	float SpeedMax;
	float Acceleration;
	float AngularVelocityMax;
	float AngularAcceleration;
};

struct GfPcFieldJumpBackParams
{
	float SpeedMax;
	float Acceleration;
};

struct GfPcFieldFallDownParams
{
	float Acceleration;
	float SpeedMax;
};

struct GfPcFieldWallParams
{
	float AdsorptionAngle;
	float AdsorptionAngleDescend;
	float AdsorptionOffset;
	float WallFloat;
	float MoveSearchLength;
	float AdsorptionTime;
	float NoAdsorptionTime;
	float RotSpeedX;
	float RotSpeedY;
	float RotSpeedZ;
	float RotThresholdX;
	float RotThresholdY;
	float RotThresholdZ;
	float JumpSpeed;
	float WallHeightRatio;
};

struct GfPcFieldWallMoveParams
{
	float UpSpeed;
	float SideSpeed;
	float DownSpeed;
};

struct GfPcFieldSlideMoveParams
{
	float SideSpeed;
	float FrontBrake;
	float AngularVelocityMin;
	float AngularVelocityMax;
};

struct GfPcFieldWaterCommonParams
{
	float SinkTime;
	float SinkDepth;
	float SwimEnableSpeed;
	float SwimSinkTime;
	float RiseBrakeHeight;
	float SwimMotionMin;
	float WaterHoleDiveTime;
	float WaterDeadSpeedMin;
	float WaterDiveSpeedMin;
};

struct GfPcFieldWaterSinkParams
{
	float Brake;
	float SpeedMin;
};

struct GfPcFieldWaterRiseParams
{
	float Acceleration;
	float SpeedMax;
	float Brake;
	float SpeedMin;
};

struct GfPcFieldWaterFadeParams
{
	float FadeInTime;
	float BlackOutTime;
	float FadeOutTime;
};

struct GfPcUniqueIdleParams
{
	float Interval;
	float Probability;
};

struct GfPcSoundParams
{
	float Volume[5];
};

struct GfPcBattleCommonParams
{
	float WaterWarpTime;
};

MM_NAMESPACE_END()
