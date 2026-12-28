#include "GfComPropertyPc.h"

#include "GfComAsm.h"
#include "GfComBehaviorPc.h"
#include "GfComCollider.h"
#include "GfComEnvSensor.h"
#include "GfComTransform.h"
#include "GfDataObjAcc.h"
#include "GfGameManager.h"
#include "GfGameParty.h"
#include "GfGamePlayerFormation.h"
#include "GfGameRide.h"
#include "GfManager.h"
#include "GfMessage.h"
#include "GfObj.h"
#include "GfObjAcc.h"
#include "GfObjProperty.h"
#include "GfObjPropertyCharacter.h"
#include "GfObjPropertyPc.h"
#include "GfObjSetupBlade.h"
#include "GfObjSetupDriver.h"
#include "GfObjUtil.h"
#include "GfPcAiCommon.h"
#include "GfPcAttachPlugin.h"
#include "GfPcCommon.h"
#include "GfPcMoveBrakeController.h"
#include "GfPcMoveFallController.h"
#include "GfPcMoveJumpBackController.h"
#include "GfPcMoveJumpController.h"
#include "GfPcMoveLandBrakeController.h"
#include "GfPcMoveRunController.h"
#include "GfPcMoveSlideController.h"
#include "GfPcMoveTurnController.h"
#include "GfPcMoveWaterRiseController.h"
#include "GfPcMoveWaterSinkController.h"

#include "anm/Transform.h"

#include "btl/CharacterManager.h"

#include "fw/CameraManager.h"
#include "fw/ColiObj.h"
#include "fw/PadManager.h"
#include "fw/ParamList.h"
#include "fw/ReferenceFrame.h"

#include "mm/InlineQueue.h"

#include "navi/Obj.h"

GfComPropertyPc::GfComPropertyPc()
{
}

GfComPropertyPc::~GfComPropertyPc()
{
}

bool GfComPropertyPc::ReceiveMessage(fw::MessageObj* InSender, fw::Message& InMsg)
{
	switch (InMsg.Id)
	{
		case GfMsgPcFieldNotifyChangePlayerId::MessageId:
			ProcMsgPcFieldNotifyChangePlayerId(InSender, InMsg.As<GfMsgPcFieldNotifyChangePlayerId>());
			return true;
		case GfMsgObjFlushProperty::MessageId:
			ProcMsgObjFlushProperty(InSender, InMsg.As<GfMsgObjFlushProperty>());
			return true;
		case GfMsgObjGetVelocity::MessageId:
			ProcMsgObjGetVelocity(InSender, InMsg.As<GfMsgObjGetVelocity>());
			return true;
	}

	return GfComProperty::ReceiveMessage(InSender, InMsg);
}

void GfComPropertyPc::Cleanup()
{
	if (BattleCharacterHandle)
	{
		btl::CharacterManager::ReleaseCharacter(BattleCharacterHandle, GetObjHandle());

		BattleCharacterHandle = btl::CharacterHandle();
	}

	mm::SafeRelease(CommonParamList);
	mm::SafeRelease(FieldParamList);

	FormationIndex = NO_INDEX;
}

void GfComPropertyPc::Setup(const GfComPropertyPcParams& InParams)
{
	FormationIndex = InParams.FormationIndex;
	Type = InParams.Type;
	HeadDistance = InParams.HeadDistance;

	if (InParams.bDog)
	{
		Flags.Set(GfComPropertyPcFlag_Dog);
		Flags.Set(GfComPropertyPcFlag_HeadDetect);
	}
	else
	{
		Flags.Clear(GfComPropertyPcFlag_Dog);
		Flags.Clear(GfComPropertyPcFlag_HeadDetect);
	}

	if (InParams.FormationIndex == 0)
	{
		Flags.Set(GfComPropertyPcFlag_PadControl);
	}
	else
	{
		Flags.Clear(GfComPropertyPcFlag_PadControl);
	}

	Flags.Set(GfComPropertyPcFlag_Landing);
	Flags.Set(GfComPropertyPcFlag_Gravity);
	Flags.Set(GfComPropertyPcFlag_LookIk);

	GfComTransform* TransformComponent = GetObj()->GetTransformComponent();
	fw::ReferenceFrame* Frame = TransformComponent->GetFrame();

	PrevPrevTransform = Frame->GetWorldTransform();

	SetTransform(Frame->GetWorldTransform());
	SetViewMatrix(mm::Mat44::View(mm::Vec3(0.0f, 5.0f, 20.0f), mm::Vec3::Zero, 0.0f));
	UpdateWorldDirs();

	if (HeadDistance > FLT_EPSILON)
	{
		HeadColiPosition = Transform.Position + (LocalFrontDir * HeadDistance);
	}

	ResetParams();

	GfDataObjAcc DataAcc(GetObjHandle());

	ChestHeight = DataAcc.GetChestHeight() / 100.0f;
	AnkleHeight = (ChestHeight * 2.0f) / 3.0f;
	LandingHeight = DataAcc.GetLandingHeight() / 100.0f;

	if (Flags.Test(GfComPropertyPcFlag_PadControl))
	{
		Flags.Set(GfComPropertyPcFlag_WallEnable);
	}

	Flags.Set(GfComPropertyPcFlag_JumpEnable);

	GfComAsm* AsmComponent = GetObj()->GetAsmComponent();
	float AnimationTime;
	anm::Transform AnimationTransform;

	if (AsmComponent->GetDuration("S_uplanding_00", AnimationTime) and AsmComponent->GetLocomotionReference("S_uplanding_00", AnimationTime, AnimationTransform))
	{
		WallAscendStartHeight = AnimationTransform.Position.Y;
		WallAscendStartDistance = mm::Vec3::LengthXZ(AnimationTransform.Position);
	}

	if (AsmComponent->GetDuration("S_uplanding_01", AnimationTime) and AsmComponent->GetLocomotionReference("S_uplanding_01", AnimationTime, AnimationTransform))
	{
		WallAscendEndHeight = AnimationTransform.Position.Y;
		WallAscendEndDistance = mm::Vec3::LengthXZ(AnimationTransform.Position);
	}

	if (AsmComponent->GetDuration("S_downlanding_00", AnimationTime) and AsmComponent->GetLocomotionReference("S_downlanding_00", AnimationTime, AnimationTransform))
	{
		WallDescendStartHeight = AnimationTransform.Position.Y;
		WallDescendStartDistance = mm::Vec3::LengthXZ(AnimationTransform.Position);
	}

	if (AsmComponent->GetDuration("S_downlanding_01", AnimationTime) and AsmComponent->GetLocomotionReference("S_downlanding_01", AnimationTime, AnimationTransform))
	{
		WallDescendEndHeight = AnimationTransform.Position.Y + 0.01f;
		WallDescendEndDistance = mm::Vec3::LengthXZ(AnimationTransform.Position);
	}

	const GfPcFieldWallMoveParams* WallMoveParams = GetWallMoveParams();

	if (AsmComponent->GetDuration("S_climbup_base", AnimationTime))
	{
		WallClimbUpDistance = AnimationTime * WallMoveParams->UpSpeed;
	}

	if (AsmComponent->GetDuration("S_climbdown_base", AnimationTime))
	{
		WallClimbDownDistance = AnimationTime * WallMoveParams->DownSpeed;
	}

	if (AsmComponent->GetDuration("S_climbright_base", AnimationTime))
	{
		WallClimbSideDistance = AnimationTime * WallMoveParams->SideSpeed;
	}

	if (AsmComponent->GetDuration("S_climbjump_base_02", AnimationTime) and AsmComponent->GetLocomotionReference("S_climbjump_base_02", AnimationTime, AnimationTransform))
	{
		ClimbJumpHeight = AnimationTransform.Position.Y;
	}

	if (AsmComponent->GetDuration("S_waterhole_01", AnimationTime) and AsmComponent->GetLocomotionReference("S_waterhole_01", AnimationTime, AnimationTransform))
	{
		WaterHoleHeight = AnimationTransform.Position.Y;
	}

	if (const char* Appendix = AsmComponent->GetAppendix("wallOffset"))
	{
		WallClimbOffset = mm::String::ToFloat(Appendix);
	}

	if (const char* Appendix = AsmComponent->GetAppendix("uniqueIdleSpace"))
	{
		UniqueIdleSpace = mm::String::ToFloat(Appendix);
	}

	BattleCharacterHandle = btl::CharacterManager::RegisterCharacter(GetObjHandle(), false);

	GetObj()->GetEnvSensorComponent()->GetSensor().SetWallHeight(WallAscendEndHeight * GetWallParams()->WallHeightRatio);

	GfMsgObjFlushProperty FlushPropertyMsg;

	ReceiveMessage(GetObj(), FlushPropertyMsg);
}

void GfComPropertyPc::Flush()
{
	GfComTransform* TransformComponent = GetObj()->GetTransformComponent();
	fw::ReferenceFrame* RootFrame = TransformComponent->GetRootFrame();

	if (RootFrame->GetParent())
	{
		RootFrame->MakeLocalTransform();
	}

	PrevTransform = Transform;

	SetTransform(RootFrame->GetSyncedWorldTransform());

	LocomotionTransform = fw::Transform::Identity;
	Flags.Clear(GfComPropertyPcFlag_Locomotion);

	GfComCollider* ColliderComponent = GetObj()->GetColliderComponent();

	if (fw::ColiObj* ColiObj = ColliderComponent->GetColiObj(0))
	{
		if (ColiObj->TestAttr(fw::ColiObjAttr_Landing))
		{
			Flags.Set(GfComPropertyPcFlag_Landing);
		}
		else
		{
			Flags.Clear(GfComPropertyPcFlag_Landing);
		}
	}

	const GfEnvSensor& EnvSensor = GetObj()->GetEnvSensorComponent()->GetSensor();
	const GfEnvGroundInfo* GroundInfo = EnvSensor.GetGroundInfo();

	if (const GfEnvWaterInfo* WaterInfo = EnvSensor.GetWaterInfo())
	{
		WaterHeight = WaterInfo->Height;

		float WaterHeightOverPc = WaterHeight - Transform.Position.Y;

		if (WaterHeightOverPc <= 0.0f)
		{
			WaterState = GfPcWaterState_None;
		}
		else if (WaterHeightOverPc < AnkleHeight)
		{
			WaterState = GfPcWaterState_Walk;
		}
		else if (WaterHeightOverPc < (ChestHeight - 0.0001f))
		{
			WaterState = GfPcWaterState_Wade;
		}
		else
		{
			WaterState = GfPcWaterState_Swim;
		}

		if (GroundInfo)
		{
			WaterDepth = WaterHeight - GroundInfo->Position.Y;
		}
		else
		{
			WaterDepth = FLT_MAX;
		}

		if (WaterHeightOverPc > 0.0f and WaterInfo->DamageId != NO_INDEX)
		{
			Flags.Set(GfComPropertyPcFlag_EnvDamage);
		}
		else
		{
			Flags.Clear(GfComPropertyPcFlag_EnvDamage);
		}
	}
	else
	{
		WaterState = GfPcWaterState_None;
		WaterDepth = 0.0f;
	}

	if (Flags.Test(GfComPropertyPcFlag_Landing) and GroundInfo and (GroundInfo->MaterialFlags & fw::ColiMaterialFlag_Slide))
	{
		Flags.Set(GfComPropertyPcFlag_OnSlide);
	}
	else
	{
		Flags.Clear(GfComPropertyPcFlag_OnSlide);
	}

	if (fw::CameraManager* CameraManager = fw::CameraManager::GetPtr())
	{
		SetViewMatrix(CameraManager->GetLayer(0).GetViewMatrix());
		UpdateWorldDirs();
	}

	if (Flags.Test(GfComPropertyPcFlag_Field))
	{
		if (fw::ColiObj* ColiObj = ColliderComponent->GetColiObj(0))
		{
			if (ColiObj->TestAttr(fw::ColiObjAttr_ContactGround))
			{
				Flags.Set(GfComPropertyPcFlag_JumpEnable);
			}
			else
			{
				Flags.Clear(GfComPropertyPcFlag_JumpEnable);
			}
		}

		if (Flags.Test(GfComPropertyPcFlag_Slide))
		{
			Flags.Set(GfComPropertyPcFlag_Landing);
			Flags.Set(GfComPropertyPcFlag_OnSlide);
		}
	}
}

void GfComPropertyPc::FlushWallInfo()
{
	if (GfObjPropertyPc* ObjPropertyPc = GfObjUtil::GetPropertyPc(GetObjHandle()))
	{
		if (Flags.Test(GfComPropertyPcFlag_OnWallInfo))
		{
			ObjPropertyPc->WallPlane = OnWallInfo.Plane;
			ObjPropertyPc->bWall = true;
		}
		else
		{
			ObjPropertyPc->WallPlane = mm::Plane::UnitY;
			ObjPropertyPc->bWall = false;
		}
	}
}

void GfComPropertyPc::WriteBack()
{
	GfComTransform* TransformComponent = GetObj()->GetTransformComponent();
	fw::ReferenceFrame* RootFrame = TransformComponent->GetRootFrame();

	RootFrame->SetWorldTransform(Transform);

	if (RootFrame->GetParent())
	{
		RootFrame->SyncLocalTransform();
	}

	if (fw::ReferenceFrame* ChildFrame = TransformComponent->GetChildFrame())
	{
		ChildFrame->MakeLocalTransform();
		ChildFrame->SyncWorldTransform();
	}

	PrevPrevTransform = PrevTransform;
}

void GfComPropertyPc::ResetParams()
{
	CommonParamList = GfManager::GetParamList(GfParamList_PcCommon);

	if (Flags.Test(GfComPropertyPcFlag_PadControl))
	{
		FieldParamList = GfManager::GetParamList(GfParamList_PcActField);
	}
	else
	{
		FieldParamList = GfManager::GetParamList(GfParamList_PcActFieldAi);
	}
}

void GfComPropertyPc::ResetStatus()
{
	if (Flags.Test(GfComPropertyPcFlag_PadControl))
	{
		Flags.Set(GfComPropertyPcFlag_WallEnable);
	}

	Flags.Set(GfComPropertyPcFlag_JumpEnable);
}

void GfComPropertyPc::SyncDirection()
{
	LocalUpDir = mm::Quat::Rotate(Transform.Rotation, mm::Vec3::UnitY);
	LocalDownDir = -LocalUpDir;
	LocalFrontDir = mm::Quat::Rotate(Transform.Rotation, mm::Vec3::UnitZ);
	LocalBackDir = -LocalFrontDir;
	LocalLeftDir = mm::Quat::Rotate(Transform.Rotation, mm::Vec3::UnitX);
	LocalRightDir = -LocalLeftDir;
}

void GfComPropertyPc::SetPosition(const mm::Vec3& InPosition)
{
	Transform.Position = InPosition;
}

void GfComPropertyPc::SetRotation(const mm::Quat& InRotation)
{
	Transform.Rotation = InRotation;

	SyncDirection();
}

void GfComPropertyPc::SetTransform(const fw::Transform& InTransform)
{
	Transform = InTransform;

	SyncDirection();
}

void GfComPropertyPc::SetViewMatrix(const mm::Mat44& InViewMatrix)
{
	mm::Mat44 InvViewMatrix = mm::Mat44::Invert(InViewMatrix);

	CameraUpDir = mm::Mat44::GetUp(InvViewMatrix);
	CameraDownDir = -CameraUpDir;
	CameraBackDir = mm::Mat44::GetForward(InvViewMatrix);
	CameraFrontDir = -CameraBackDir;
	CameraRightDir = mm::Mat44::GetSide(InvViewMatrix);
	CameraLeftDir = -CameraRightDir;
}

void GfComPropertyPc::UpdateWorldDirs()
{
	WorldUpDir = mm::Vec3::UnitY;
	WorldFrontDir = mm::Vec3::ProjectOnPlane(CameraFrontDir, WorldUpDir);

	if (mm::Vec3::IsNearlyZero(WorldFrontDir))
	{
		WorldFrontDir = mm::Vec3::ProjectOnPlane(LocalFrontDir, WorldUpDir);
	}

	WorldFrontDir = mm::Vec3::Normalize(WorldFrontDir);
	WorldRightDir = mm::Vec3::ProjectOnPlane(CameraRightDir, WorldUpDir);

	if (mm::Vec3::IsNearlyZero(WorldRightDir))
	{
		WorldRightDir = mm::Vec3::ProjectOnPlane(LocalRightDir, WorldUpDir);
	}

	WorldRightDir = mm::Vec3::Normalize(WorldRightDir);
	WorldDownDir = -WorldUpDir;
	WorldBackDir = -WorldFrontDir;
	WorldLeftDir = -WorldRightDir;
}

void GfComPropertyPc::SetEnvSensorCheck(GfEnvSensorFlag InFlag, bool bInEnable)
{
	GetEnvSensor().SetCheckFlag(InFlag, bInEnable);
}

void GfComPropertyPc::SetPadControl(bool bInEnable)
{
	Flags.Set(GfComPropertyPcFlag_PadControl, bInEnable);

	ResetParams();
	ResetStatus();
}

void GfComPropertyPc::SetField(bool bInEnable)
{
	Flags.Set(GfComPropertyPcFlag_Field, bInEnable);
}

void GfComPropertyPc::SetDead(bool bInEnable)
{
	Flags.Set(GfComPropertyPcFlag_Dead, bInEnable);
}

void GfComPropertyPc::SetPlayerDeadSequence(bool bInEnable)
{
	Flags.Set(GfComPropertyPcFlag_PlayerDeadSequence, bInEnable);
}

void GfComPropertyPc::SetSalvage(bool bInEnable)
{
	Flags.Set(GfComPropertyPcFlag_Salvage, bInEnable);
}

void GfComPropertyPc::SetHeadDetect(bool bInEnable)
{
	Flags.Set(GfComPropertyPcFlag_HeadDetect, bInEnable);
}

void GfComPropertyPc::SetGravity(bool bInEnable)
{
	Flags.Set(GfComPropertyPcFlag_Gravity, bInEnable);
}

void GfComPropertyPc::SetLookAt(bool bInEnable)
{
	Flags.Set(GfComPropertyPcFlag_LookAt, bInEnable);
}

void GfComPropertyPc::SetLookIk(bool bInEnable)
{
	Flags.Set(GfComPropertyPcFlag_LookIk, bInEnable);
}

void GfComPropertyPc::SetIdle(bool bInEnable)
{
	Flags.Set(GfComPropertyPcFlag_Idle, bInEnable);
}

void GfComPropertyPc::SetLanding(bool bInEnable)
{
	Flags.Set(GfComPropertyPcFlag_Landing, bInEnable);
}

void GfComPropertyPc::SetSpecialAction(bool bInEnable)
{
	Flags.Set(GfComPropertyPcFlag_SpecialAction, bInEnable);
}

void GfComPropertyPc::SetInvalidWater(bool bInEnable)
{
	Flags.Set(GfComPropertyPcFlag_InvalidWater, bInEnable);
}

void GfComPropertyPc::SetRide(bool bInEnable)
{
	Flags.Set(GfComPropertyPcFlag_Ride, bInEnable);
}

void GfComPropertyPc::SetWarp(bool bInEnable)
{
	Flags.Set(GfComPropertyPcFlag_Warp, bInEnable);
}

void GfComPropertyPc::SetSlide(bool bInEnable)
{
	Flags.Set(GfComPropertyPcFlag_Slide, bInEnable);
}

void GfComPropertyPc::SetOnSlide(bool bInEnable)
{
	Flags.Set(GfComPropertyPcFlag_OnSlide, bInEnable);
}

void GfComPropertyPc::SetNoSlide(bool bInEnable)
{
	Flags.Set(GfComPropertyPcFlag_NoSlide, bInEnable);
}

void GfComPropertyPc::SetAir(bool bInEnable)
{
	Flags.Set(GfComPropertyPcFlag_Air, bInEnable);
}

void GfComPropertyPc::SetWater(bool bInEnable)
{
	Flags.Set(GfComPropertyPcFlag_Water, bInEnable);
}

void GfComPropertyPc::SetWallEnable(bool bInEnable)
{
	Flags.Set(GfComPropertyPcFlag_WallEnable, bInEnable);
}

void GfComPropertyPc::SetWall(bool bInEnable)
{
	Flags.Set(GfComPropertyPcFlag_Wall, bInEnable);
}

void GfComPropertyPc::SetOnWall(bool bInEnable)
{
	Flags.Set(GfComPropertyPcFlag_OnWall, bInEnable);
}

void GfComPropertyPc::SetWallDescend(bool bInEnable)
{
	Flags.Set(GfComPropertyPcFlag_WallDescend, bInEnable);
}

void GfComPropertyPc::SetWallPreventUp(bool bInEnable)
{
	Flags.Set(GfComPropertyPcFlag_WallPreventUp, bInEnable);
}

void GfComPropertyPc::SetOnWallInfo(const GfEnvObstacleInfo* InWallInfo)
{
	if (InWallInfo)
	{
		OnWallInfo = *InWallInfo;

		Flags.Set(GfComPropertyPcFlag_OnWallInfo);
	}
	else
	{
		Flags.Clear(GfComPropertyPcFlag_OnWallInfo);
	}
}

void GfComPropertyPc::SetBigJumpInfo(const GfPcBigJumpInfo* InBigJumpInfo)
{
	if (InBigJumpInfo)
	{
		BigJumpInfo = *InBigJumpInfo;

		Flags.Set(GfComPropertyPcFlag_BigJumpInfo);
	}
	else
	{
		Flags.Clear(GfComPropertyPcFlag_BigJumpInfo);
	}
}

void GfComPropertyPc::SetWarpInfo(const GfPcWarpInfo* InWarpInfo)
{
	if (InWarpInfo)
	{
		WarpInfo = *InWarpInfo;

		Flags.Set(GfComPropertyPcFlag_WarpInfo);
	}
	else
	{
		Flags.Clear(GfComPropertyPcFlag_WarpInfo);
	}
}

void GfComPropertyPc::SetWallJumpInfo(const GfPcWallJumpInfo* InWallJumpInfo)
{
	if (InWallJumpInfo)
	{
		WallJumpInfo = *InWallJumpInfo;

		Flags.Set(GfComPropertyPcFlag_WallJumpInfo);
	}
	else
	{
		Flags.Clear(GfComPropertyPcFlag_WallJumpInfo);
	}
}

void GfComPropertyPc::PlayVibration(fw::PadVibration InVibration)
{
	if (IsPadControl() and not GfGameManager::IsVibrationDisable())
	{
		fw::PadManager::PlayVibration(InVibration);
	}
}

GfPcWallMoveDir GfComPropertyPc::DecideWallMoveDir()
{
	if (not HasInputXY())
	{
		return GfPcWallMoveDir_INVALID;
	}

	mm::Vec2 InputDir = mm::Vec2::Normalize(InputXY);
	float InputCosAngle = mm::Vec2::Dot(InputDir, mm::Vec2::UnitY);

	if (IsPadControl() and IsOnWallInfo() and (GetOnWallInfo()->MaterialFlags & fw::ColiMaterialFlag_Ladder))
	{
		if (InputCosAngle < 0.0f)
		{
			return GfPcWallMoveDir_Down;
		}
		else
		{
			return GfPcWallMoveDir_Up;
		}
	}
	else
	{
		float InputAngle = mm::Math::ACos(InputCosAngle);

		if (InputDir.X < 0.0f)
		{
			InputAngle = -InputAngle;
		}

		constexpr float SliceAngle = mm::Math::DegToRad(45.0f);

		InputAngle += SliceAngle * 0.5f;

		if (InputAngle < 0.0f)
		{
			InputAngle += MM_PI2;
		}

		return GfPcWallMoveDir(mm::Math::Trunc(InputAngle / SliceAngle));
	}
}

void GfComPropertyPc::SetAutoRun(bool bInEnable)
{
	if (bInEnable)
	{
		Flags.Set(GfComPropertyPcFlag_AutoRun);

		mm::Vec3 InputVector = GetInputVector();

		if (mm::Vec3::IsNearlyZero(InputVector))
		{
			AutoRunDir = LocalFrontDir;
			AutoRunPower = 0.0f;
		}
		else
		{
			AutoRunDir = mm::Vec3::Normalize(InputVector, AutoRunPower);
		}
	}
	else
	{
		Flags.Clear(GfComPropertyPcFlag_AutoRun);
	}
}

void GfComPropertyPc::ToggleAutoRun()
{
	if (Flags.Test(GfComPropertyPcFlag_AutoRun))
	{
		SetAutoRun(false);
	}
	else if (not mm::Vec3::IsNearlyZero(Velocity))
	{
		SetAutoRun(true);
	}
}

void GfComPropertyPc::ResetInput()
{
	PrevInputXY = mm::Vec2::Zero;
	PrevInputBitmap = 0;
	InputXY = mm::Vec2::Zero;
	InputBitmap = 0;
}

void GfComPropertyPc::BeginInput()
{
	PrevInputXY = InputXY;
	PrevInputBitmap = InputBitmap;
	InputXY = mm::Vec2::Zero;
	InputBitmap = 0;
}

void GfComPropertyPc::SetInputFlag(GfPcInput InInput)
{
	mm::Bit::Set(InputBitmap, InInput);
}

void GfComPropertyPc::SetInputXY(const mm::Vec2& InValue)
{
	InputXY = InValue;
}

void GfComPropertyPc::SetInputX(float InValue)
{
	InputXY.X = InValue;
}

void GfComPropertyPc::SetInputY(float InValue)
{
	InputXY.Y = InValue;
}

void GfComPropertyPc::SetInputDirPow(const mm::Vec3& InDirection, float InPower)
{
	mm::Vec3 LocalDirection = mm::Mat44::TransformDir(mm::Mat44::Invert(mm::Mat44(WorldLeftDir, WorldUpDir, WorldFrontDir)), InDirection);
	mm::Vec2 InputDirection = mm::Vec2::Normalize(mm::Vec2(LocalDirection));

	InputXY.X = -(InputDirection.X * InPower);
	InputXY.Y = InputDirection.Y * InPower;
}

void GfComPropertyPc::SetInputAutoRun()
{
	if (HasInputXY())
	{
		AutoRunDir = mm::Vec3::Normalize(GetInputVector());
	}

	SetInputDirPow(AutoRunDir, AutoRunPower);
}

void GfComPropertyPc::SetInputAiIdle()
{
	InputXY = mm::Vec2::Zero;
}

float GfComPropertyPc::SetInputAiFollow(navi::Obj* InNaviObj, float InGoalDist)
{
	float PowDistMin;
	float PowDistMax;

	if (GfGamePlayerFormation::IsMainChar(FormationIndex))
	{
		const GfPcAiFollowMainParams* FollowParams = GetAiFollowMainParams();

		PowDistMin = FollowParams->PowDistMin;
		PowDistMax = FollowParams->PowDistMax;
	}
	else
	{
		const GfPcAiFollowBuddyParams* FollowParams = GetAiFollowBuddyParams();

		PowDistMin = FollowParams->PowDistMin;
		PowDistMax = FollowParams->PowDistMax;
	}

	float Pow = mm::Math::Sat(mm::Math::AlphaSafe(InGoalDist, PowDistMin, PowDistMax));

	SetInputDirPow(InNaviObj->GetMoveVec(), Pow);

	return Pow;
}

void GfComPropertyPc::SetInputAiFollowWallEnd(const mm::Vec3& InPosition)
{
	InputXY = mm::Vec2::Zero;

	mm::Vec3 Vector = InPosition - Transform.Position;
	float CosAngleUp = mm::Vec3::Dot(Vector, LocalUpDir);

	if (CosAngleUp < 0.0f)
	{
		InputXY.Y = -1.0f;
	}
	else
	{
		InputXY.Y = 1.0f;
	}

	float CosAngleSide = mm::Vec3::Dot(Vector, LocalRightDir);

	if (CosAngleSide < 0.0f)
	{
		if (CosAngleSide <= -WallClimbSideDistance)
		{
			InputXY.X = -1.0f;
		}
	}
	else
	{
		if (CosAngleSide >= WallClimbSideDistance)
		{
			InputXY.X = 1.0f;
		}
	}
}

void GfComPropertyPc::ProcMsgPcFieldNotifyChangePlayerId(fw::MessageObj* InSender, GfMsgPcFieldNotifyChangePlayerId& InMsg)
{
	FormationIndex = InMsg.FormationIndex;

	GfObjAcc ObjAcc(GetObjHandle());

	if (ObjAcc.IsRebuild())
	{
		if (ObjAcc.GetType() == GfObjType_Driver)
		{
			if (GfComPropertyPc* PropertyPcComponent = ObjAcc.GetObj()->GetPropertyPcComponent())
			{
				GfObjUtil::GetSetupDriver(GetObjHandle())->FormationIndex = PropertyPcComponent->GetFormationIndex();
			}
		}
		else if (ObjAcc.GetType() == GfObjType_Blade)
		{
			if (GfComPropertyPc* PropertyPcComponent = ObjAcc.GetObj()->GetPropertyPcComponent())
			{
				GfObjUtil::GetSetupBlade(GetObjHandle())->FormationIndex = PropertyPcComponent->GetFormationIndex();
			}
		}
	}
}

void GfComPropertyPc::ProcMsgObjFlushProperty(fw::MessageObj* InSender, GfMsgObjFlushProperty& InMsg)
{
	GfObjProperty* ObjProperty = GfObjUtil::GetProperty(GetObjHandle());

	if (GfObjPropertyPc* ObjPropertyPc = ObjProperty->Pc)
	{
		ObjPropertyPc->Transform = Transform;

		if (GfComTransform* TransformComponent = GetObj()->GetTransformComponent())
		{
			if (fw::ReferenceFrame* Frame = TransformComponent->GetFrame())
			{
				ObjPropertyPc->AttachTransform = Frame->GetWorldTransform();
			}
		}

		bool bLanding = Flags.Test(GfComPropertyPcFlag_Landing);

		ObjPropertyPc->bLanding = bLanding;

		if (bLanding)
		{
			if (const GfEnvGroundInfo* GroundInfo = GetGroundInfo())
			{
				ObjPropertyPc->GroundHeight = GroundInfo->Position.Y;
				ObjPropertyPc->GroundPlane = GroundInfo->Plane;
			}
		}

		if (IsDead())
		{
			ObjPropertyPc->State = GfPropertyPcState_Dead;
		}
		else if (IsWater())
		{
			ObjPropertyPc->State = GfPropertyPcState_Water;
		}
		else if (IsWall())
		{
			ObjPropertyPc->State = GfPropertyPcState_Wall;
		}
		else if (IsAir())
		{
			ObjPropertyPc->State = GfPropertyPcState_Air;
		}
		else if (IsSpecialAction())
		{
			ObjPropertyPc->State = GfPropertyPcState_SpecialAction;
		}
		else if (IsSlide())
		{
			ObjPropertyPc->State = GfPropertyPcState_Slide;
		}
		else if (IsBattle() and bBattleNotLanding)
		{
			ObjPropertyPc->State = GfPropertyPcState_Air;
		}
		else
		{
			ObjPropertyPc->State = GfPropertyPcState_Land;
		}

		if (not mm::Vec3::IsNearlyZero(Velocity)
			or not mm::Math::IsNearlyZero(AngularVelocity, FLT_EPSILON)
			or not mm::Math::IsNearlyZero(VerticalSpeed, FLT_EPSILON)
			or not mm::Math::IsNearlyZero(SlideSpeed, FLT_EPSILON))
		{
			ObjPropertyPc->bMoving = true;
		}
		else if (not mm::Vec3::IsNearlyZero(LocomotionTransform.Position) or not mm::Quat::IsNearlyEqual(LocomotionTransform.Rotation, mm::Quat::Identity))
		{
			ObjPropertyPc->bMoving = true;
		}
		else
		{
			ObjPropertyPc->bMoving = false;
		}

		ObjPropertyPc->bDiving = IsWaterDiveMove();

		if (EnvProperty)
		{
			if (EnvProperty->Flags.Test(GfEnvPropertyFlag_Ground))
			{
				ObjPropertyPc->GroundMaterialId = EnvProperty->Ground[GfEnvGroundType_Root].MaterialId;
			}
			else
			{
				ObjPropertyPc->GroundMaterialId = GfEnvMaterialId_None;
			}

			if (EnvProperty->Flags.Test(GfEnvPropertyFlag_Water))
			{
				ObjPropertyPc->WaterMaterialId = EnvProperty->Water.MaterialId;
				ObjPropertyPc->WaterHeight = EnvProperty->Water.Height;
				ObjPropertyPc->WaterDepth = EnvProperty->Water.Depth;
			}
			else
			{
				ObjPropertyPc->WaterMaterialId = GfEnvMaterialId_Water;
				ObjPropertyPc->WaterHeight = 0.0f;
				ObjPropertyPc->WaterDepth = 0.0f;
			}
		}

		ObjPropertyPc->ChestHeight = ChestHeight;
		ObjPropertyPc->AttachParentObjHandle = GfObjHandle();

		if (GfComBehavior* BehaviorComponent = GetObj()->GetBehaviorComponent())
		{
			if (GfPcAttachPlugin* AttachPlugin = BehaviorComponent->GetPluginManager().GetPlugin<GfPcAttachPlugin>())
			{
				ObjPropertyPc->AttachParentObjHandle = AttachPlugin->GetParentObjHandle();
			}
		}

		ObjPropertyPc->SlideSpeed = SlideSpeed;
	}

	if (GfObjPropertyCharacter* ObjPropertyCharacter = ObjProperty->Character)
	{
		ObjPropertyCharacter->bBattle = IsBattle();
	}

	if (Flags.Test(GfComPropertyPcFlag_Field))
	{
		FlushWallInfo();

		if (GfObjPropertyPc* ObjPropertyPc = GfObjUtil::GetPropertyPc(GetObjHandle()))
		{
			ObjPropertyPc->bAutoRun = Flags.Test(GfComPropertyPcFlag_AutoRun);
		}
	}
}

void GfComPropertyPc::ProcMsgObjGetVelocity(fw::MessageObj* InSender, GfMsgObjGetVelocity& InMsg)
{
	InMsg.Velocity = Velocity + (mm::Vec3::UnitY * VerticalSpeed);
}

void GfComPropertyPc::SetAsmSpeedMove()
{
	float Speed = mm::Vec3::Length(Velocity);

	if (IsBuddy())
	{
		const GfPcFieldRunParams* RunParams = GetRunParams();
		float SpeedFactor = 1.0f + GetSpeedEffect();

		Speed = SpeedFactor * mm::Math::Min(Speed / SpeedFactor, RunParams->SpeedMax);
	}

	GetObj()->GetAsmComponent()->SetVariableFloat("V_speed", mm::Math::MpsToKmph(Speed));
}

void GfComPropertyPc::SetAsmSpeedSlideBrake()
{
	GetObj()->GetAsmComponent()->SetVariableFloat("V_speed", mm::Math::MpsToKmph(SlideSpeed));
}

void GfComPropertyPc::SetAsmSpeedSwim()
{
	const GfPcFieldWaterCommonParams* WaterCommonParams = GetWaterCommonParams();
	const GfPcFieldRunParams* SwimParams = GetSwimParams();
	float Speed = mm::Vec3::Length(Velocity);
	float Alpha = mm::Math::Sat(mm::Math::AlphaSafe(Speed, SwimParams->SpeedMin, SwimParams->SpeedMax));
	float MotionSpeed = mm::Math::LerpStable(WaterCommonParams->SwimMotionMin, 1.0f, Alpha);

	GetObj()->GetAsmComponent()->SetSpeed(MotionSpeed);
}

void GfComPropertyPc::SetChildFrameHeight(float InHeight)
{
	fw::Transform& ChildTransform = GetObj()->GetTransformComponent()->GetChildFrame()->MakeLocalTransform();

	ChildTransform.Position.Y = InHeight;
}

void GfComPropertyPc::SetWarp(GfPcWarpType InType, const fw::Transform& InTransform)
{
	WarpType = InType;
	WarpTransform = InTransform;
	Flags.Set(GfComPropertyPcFlag_Warp);
}

void GfComPropertyPc::SetWaterDiveMove(bool bInEnable)
{
	fw::ReferenceFrame* ChildFrame = GetObj()->GetTransformComponent()->GetChildFrame();

	if (bInEnable)
	{
		float Offset = WaterHeight - ChestHeight;

		ChildFrame->SetLocalPosition(mm::Vec3(0.0f, Transform.Position.Y - Offset, 0.0f));

		Transform.Position.Y = Offset;
		MoveType = GfPcMoveType_WaterDive;
	}
	else
	{
		ChildFrame->SetLocalTransform(fw::Transform::Identity);

		GetObj()->GetBehaviorPcComponent()->ResetHeadCollisionPosition();

		MoveType = GfPcMoveType_Normal;
	}

	ChildFrame->SyncWorldTransform();
}

void GfComPropertyPc::SetSlideSpeed(float InSpeed)
{
	SlideSpeed = InSpeed;
}

void GfComPropertyPc::SetSlideDir(const mm::Vec3& InDirection)
{
	SlideDir = InDirection;
}

void GfComPropertyPc::SetSlideDirForce()
{
	if (const GfEnvGroundInfo* GroundInfo = GetGroundInfo())
	{
		if (not mm::Vec3::IsNearlyZero(GroundInfo->Force))
		{
			SlideDir = mm::Vec3::Normalize(GroundInfo->Force);

			return;
		}

		mm::Vec3 GroundVec = mm::Vec3::ProjectOnPlane(-mm::Vec3::UnitY, mm::Plane::GetNormal(GroundInfo->Plane));

		if (not mm::Vec3::IsNearlyZero(GroundVec))
		{
			SlideDir = mm::Vec3::Normalize(GroundVec);

			return;
		}
	}

	SlideDir = LocalFrontDir;
}

void GfComPropertyPc::SetVelocity(const mm::Vec3& InVelocity)
{
	Velocity = InVelocity;
}

void GfComPropertyPc::SetCollisionVelocity(const mm::Vec3& InVelocity)
{
	CollisionVelocity = InVelocity;
}

void GfComPropertyPc::SetLocomotion(const fw::Transform& InTransform)
{
	LocomotionTransform = InTransform;
	Flags.Set(GfComPropertyPcFlag_Locomotion);
}

void GfComPropertyPc::ClearLocomotion()
{
	Flags.Clear(GfComPropertyPcFlag_Locomotion);
}

void GfComPropertyPc::SetMoveRunPacket(GfPcMoveRunPacket& InPacket)
{
	InPacket.Velocity = Velocity;
	InPacket.AngularVelocity = AngularVelocity;
	InPacket.Params = GetRunParams();

	const GfPcFieldCommonParams* CommonParams = GetCommonParams();

	mm::Vec3 InputVec = GetInputVector();

	if (mm::Vec3::IsNearlyZero(InputVec))
	{
		InPacket.InputDir = LocalFrontDir;
		InPacket.InputStrength = 0.0f;
	}
	else
	{
		float InputLength = mm::Math::Sat(mm::Vec3::Length(InputVec));

		InPacket.InputDir = InputVec / InputLength;
		InPacket.InputStrength = mm::Math::Max(InputLength - CommonParams->AccelerationThreshold, 0.0f) / mm::Math::Max(1.0f - CommonParams->AccelerationThreshold, 0.0001f);
	}

	InPacket.FrontDir = LocalFrontDir;
	InPacket.SpeedFactor = 1.0f + GetSpeedEffect();

	if (IsBuddy())
	{
		const GfPcMoveParams* MoveParams = GetMoveParams();

		InPacket.AddMaxSpeed = MoveParams->AddMaxSpeedBuddy;
	}
}

void GfComPropertyPc::SetMoveBrakePacket(GfPcMoveBrakePacket& InPacket)
{
	InPacket.Velocity = Velocity;
	InPacket.Params = GetBrakeParams();
}

void GfComPropertyPc::SetMoveTurnPacket(GfPcMoveTurnPacket& InPacket, const mm::Vec3& InInputDir)
{
	InPacket.AngularVelocity = AngularVelocity;
	InPacket.Params = GetTurnParams();
	InPacket.InputDir = InInputDir;
	InPacket.FrontDir = LocalFrontDir;
}

void GfComPropertyPc::SetMoveIdleTurnPacket(GfPcMoveTurnPacket& InPacket, const mm::Vec3& InInputDir)
{
	InPacket.AngularVelocity = AngularVelocity;
	InPacket.Params = GetIdleTurnParams();
	InPacket.InputDir = InInputDir;
	InPacket.FrontDir = LocalFrontDir;
}

void GfComPropertyPc::SetMoveJumpPacket(GfPcMoveJumpPacket& InPacket)
{
	InPacket.Velocity = Velocity;
	InPacket.AngularVelocity = AngularVelocity;
	InPacket.Params = GetJumpParams();

	mm::Vec3 InputVec = GetInputVector();

	if (mm::Vec3::IsNearlyZero(InputVec))
	{
		InPacket.InputDir = LocalFrontDir;
		InPacket.InputStrength = 0.0f;
	}
	else
	{
		float InputLength = mm::Vec3::Length(InputVec);

		InPacket.InputDir = InputVec / InputLength;
		InPacket.InputStrength = mm::Math::Sat(InputLength);
	}

	InPacket.FrontDir = LocalFrontDir;
}

void GfComPropertyPc::SetMoveJumpBackPacket(GfPcMoveJumpBackPacket& InPacket)
{
	InPacket.Velocity = Velocity;
	InPacket.Params = GetJumpBackParams();

	mm::Vec3 InputVec = GetInputVector();

	if (mm::Vec3::IsNearlyZero(InputVec))
	{
		InPacket.InputStrength = 0.0f;
	}
	else
	{
		InPacket.InputStrength = mm::Math::Sat(mm::Vec3::Length(InputVec));
	}

	InPacket.FrontDir = LocalFrontDir;
}

void GfComPropertyPc::SetMoveFallPacket(GfPcMoveFallPacket& InPacket)
{
	InPacket.Speed = VerticalSpeed;
	InPacket.Params = GetFallDownParams();
}

void GfComPropertyPc::SetMoveLandBrakePacket(GfPcMoveLandBrakePacket& InPacket)
{
	InPacket.Velocity = Velocity;
	InPacket.Params = GetRunParams();
	InPacket.InputVec = GetInputVector();
	InPacket.FrontDir = LocalFrontDir;
}

void GfComPropertyPc::SetMoveSlidePacket(GfPcMoveSlidePacket& InPacket)
{
	InPacket.Velocity = Velocity;
	InPacket.AngularVelocity = AngularVelocity;
	InPacket.Params = GetSlideMoveParams();

	const GfPcFieldCommonParams* CommonParams = GetCommonParams();

	mm::Vec3 InputVec = GetInputVector();

	if (mm::Vec3::IsNearlyZero(InputVec))
	{
		InPacket.InputDir = mm::Vec3::Zero;
		InPacket.InputStrength = 0.0f;
	}
	else
	{
		float InputLength = mm::Math::Sat(mm::Vec3::Length(InputVec));

		InPacket.InputDir = InputVec / InputLength;
		InPacket.InputStrength = mm::Math::Max(InputLength - CommonParams->AccelerationThreshold, 0.0f) / mm::Math::Max(1.0f - CommonParams->AccelerationThreshold, 0.0001f);
	}

	InPacket.FrontDir = LocalFrontDir;
	InPacket.SlideDir = SlideDir;
}

void GfComPropertyPc::SetMoveSwimPacket(GfPcMoveRunPacket& InPacket)
{
	InPacket.Velocity = Velocity;
	InPacket.AngularVelocity = AngularVelocity;
	InPacket.Params = GetSwimParams();

	const GfPcFieldCommonParams* CommonParams = GetCommonParams();

	mm::Vec3 InputVec = GetInputVector();

	if (mm::Vec3::IsNearlyZero(InputVec))
	{
		InPacket.InputDir = LocalFrontDir;
		InPacket.InputStrength = 0.0f;
	}
	else
	{
		float InputLength = mm::Math::Sat(mm::Vec3::Length(InputVec));

		InPacket.InputDir = InputVec / InputLength;
		InPacket.InputStrength = mm::Math::Max(InputLength - CommonParams->AccelerationThreshold, 0.0f) / mm::Math::Max(1.0f - CommonParams->AccelerationThreshold, 0.0001f);
	}

	InPacket.FrontDir = LocalFrontDir;

	if (Flags.Test(GfComPropertyPcFlag_EnvDamage))
	{
		InPacket.SpeedFactor = 1.0f - CommonParams->PoisonSlow;
	}

	if (IsBuddy())
	{
		const GfPcMoveParams* MoveParams = GetMoveParams();

		InPacket.AddMaxSpeed = MoveParams->AddMaxSpeedBuddySwim;
	}
}

void GfComPropertyPc::SetMoveWaterTurnPacket(GfPcMoveTurnPacket& InPacket, const mm::Vec3& InInputDir)
{
	InPacket.AngularVelocity = AngularVelocity;
	InPacket.Params = GetWaterTurnParams();
	InPacket.InputDir = InInputDir;
	InPacket.FrontDir = LocalFrontDir;
}

void GfComPropertyPc::SetMoveWaterSinkPacket(GfPcMoveWaterSinkPacket& InPacket)
{
	InPacket.Speed = VerticalSpeed;
	InPacket.Params = GetWaterSinkParams();
}

void GfComPropertyPc::SetMoveWaterRisePacket(GfPcMoveWaterRisePacket& InPacket)
{
	InPacket.Speed = VerticalSpeed;
	InPacket.Params = GetWaterRiseParams();

	const GfPcFieldWaterCommonParams* WaterCommonParams = GetWaterCommonParams();

	InPacket.bBrake = mm::Math::Abs(GetChildFrameHeight()) <= WaterCommonParams->RiseBrakeHeight;
}

void GfComPropertyPc::SetMoveWaterHoleRisePacket(GfPcMoveWaterRisePacket& InPacket)
{
	InPacket.Speed = VerticalSpeed;
	InPacket.Params = GetWaterHoleRiseParams();

	const GfPcFieldWaterCommonParams* WaterCommonParams = GetWaterCommonParams();

	InPacket.bBrake = mm::Math::Abs(GetChildFrameHeight()) <= WaterCommonParams->RiseBrakeHeight;
}

void GfComPropertyPc::EnterMoveRun()
{
	GfPcMoveRunPacket Packet;

	SetMoveRunPacket(Packet);

	GfPcMoveRunController::Enter(Packet, false);

	Velocity = Packet.Velocity;
	AngularVelocity = Packet.AngularVelocity;
}

void GfComPropertyPc::EnterMoveSwim()
{
	GfPcMoveRunPacket Packet;

	SetMoveSwimPacket(Packet);

	GfPcMoveRunController::Enter(Packet, true);

	Velocity = Packet.Velocity;
	AngularVelocity = Packet.AngularVelocity;
}

void GfComPropertyPc::UpdateMoveRun(const fw::UpdateInfo& InUpdateInfo)
{
	GfPcMoveRunPacket Packet;

	SetMoveRunPacket(Packet);

	GfPcMoveRunController::Update(Packet, InUpdateInfo);

	Velocity = Packet.Velocity;
	AngularVelocity = Packet.AngularVelocity;
}

void GfComPropertyPc::UpdateMoveBrake(const fw::UpdateInfo& InUpdateInfo)
{
	GfPcMoveBrakePacket Packet;

	SetMoveBrakePacket(Packet);

	GfPcMoveBrakeController::Update(Packet, InUpdateInfo);

	Velocity = Packet.Velocity;
}

void GfComPropertyPc::UpdateMoveTurn(const fw::UpdateInfo& InUpdateInfo, const mm::Vec3& InInputDir)
{
	GfPcMoveTurnPacket Packet;

	SetMoveTurnPacket(Packet, InInputDir);

	GfPcMoveTurnController::Update(Packet, InUpdateInfo);

	AngularVelocity = Packet.AngularVelocity;
}

void GfComPropertyPc::UpdateMoveIdleTurn(const fw::UpdateInfo& InUpdateInfo, const mm::Vec3& InInputDir)
{
	GfPcMoveTurnPacket Packet;

	SetMoveIdleTurnPacket(Packet, InInputDir);

	GfPcMoveTurnController::Update(Packet, InUpdateInfo);

	AngularVelocity = Packet.AngularVelocity;
}

void GfComPropertyPc::UpdateMoveJump(const fw::UpdateInfo& InUpdateInfo)
{
	GfPcMoveJumpPacket Packet;

	SetMoveJumpPacket(Packet);

	GfPcMoveJumpController::Update(Packet, InUpdateInfo);

	Velocity = Packet.Velocity;
	AngularVelocity = Packet.AngularVelocity;
}

void GfComPropertyPc::UpdateMoveJumpBack(const fw::UpdateInfo& InUpdateInfo)
{
	GfPcMoveJumpBackPacket Packet;

	SetMoveJumpBackPacket(Packet);

	GfPcMoveJumpBackController::Update(Packet, InUpdateInfo);

	Velocity = Packet.Velocity;
	AngularVelocity = 0.0f;
}

void GfComPropertyPc::UpdateMoveFall(const fw::UpdateInfo& InUpdateInfo)
{
	GfPcMoveFallPacket Packet;

	SetMoveFallPacket(Packet);

	GfPcMoveFallController::Update(Packet, InUpdateInfo);

	VerticalSpeed = Packet.Speed;
}

void GfComPropertyPc::UpdateMoveLandBrake(const fw::UpdateInfo& InUpdateInfo)
{
	GfPcMoveLandBrakePacket Packet;

	SetMoveLandBrakePacket(Packet);

	GfPcMoveLandBrakeController::Update(Packet, InUpdateInfo);

	Velocity = Packet.Velocity;
}

void GfComPropertyPc::UpdateMoveSlide(const fw::UpdateInfo& InUpdateInfo)
{
	GfPcMoveSlidePacket Packet;

	SetMoveSlidePacket(Packet);

	GfPcMoveSlideController::Update(Packet, InUpdateInfo);

	Velocity = Packet.Velocity;
	AngularVelocity = Packet.AngularVelocity;
}

void GfComPropertyPc::UpdateMoveSwim(const fw::UpdateInfo& InUpdateInfo)
{
	GfPcMoveRunPacket Packet;

	SetMoveSwimPacket(Packet);

	GfPcMoveRunController::Update(Packet, InUpdateInfo);

	Velocity = Packet.Velocity;
	AngularVelocity = Packet.AngularVelocity;
}

void GfComPropertyPc::UpdateMoveWaterTurn(const fw::UpdateInfo& InUpdateInfo, const mm::Vec3& InInputDir)
{
	GfPcMoveTurnPacket Packet;

	SetMoveWaterTurnPacket(Packet, InInputDir);

	GfPcMoveTurnController::Update(Packet, InUpdateInfo);

	AngularVelocity = Packet.AngularVelocity;
}

void GfComPropertyPc::UpdateMoveWaterSink(const fw::UpdateInfo& InUpdateInfo)
{
	GfPcMoveWaterSinkPacket Packet;

	SetMoveWaterSinkPacket(Packet);

	GfPcMoveWaterSinkController::Update(Packet, InUpdateInfo);

	VerticalSpeed = Packet.Speed;
}

void GfComPropertyPc::UpdateMoveWaterRise(const fw::UpdateInfo& InUpdateInfo)
{
	GfPcMoveWaterRisePacket Packet;

	SetMoveWaterRisePacket(Packet);

	GfPcMoveWaterRiseController::Update(Packet, InUpdateInfo);

	VerticalSpeed = Packet.Speed;
}

void GfComPropertyPc::UpdateMoveWaterHoleRise(const fw::UpdateInfo& InUpdateInfo)
{
	GfPcMoveWaterRisePacket Packet;

	SetMoveWaterHoleRisePacket(Packet);

	GfPcMoveWaterRiseController::Update(Packet, InUpdateInfo);

	VerticalSpeed = Packet.Speed;
}

void GfComPropertyPc::UpdateMoveWall(const fw::UpdateInfo& InUpdateInfo)
{
	const GfPcFieldWallMoveParams* WallMoveParams = GetWallMoveParams();
	const GfEnvObstacleInfo* WallInfo = GetClimbWallInfo();
	mm::Vec3 WallNormal = mm::Plane::GetNormal(WallInfo->Plane);
	mm::Vec3 UpMoveDir = mm::Vec3::Normalize(mm::Vec3::ProjectOnPlane(WorldUpDir, WallNormal));
	mm::Vec3 RightMoveDir = mm::Vec3::Normalize(mm::Vec3::ProjectOnPlane(WorldRightDir, WallNormal));

	switch (WallMoveDir)
	{
		case GfPcWallMoveDir_Up:
			Velocity = UpMoveDir * WallMoveParams->UpSpeed;
			break;
		case GfPcWallMoveDir_UpRight:
			Velocity = (UpMoveDir * WallMoveParams->UpSpeed) + (RightMoveDir * WallMoveParams->SideSpeed);
			break;
		case GfPcWallMoveDir_UpLeft:
			Velocity = (UpMoveDir * WallMoveParams->UpSpeed) + (RightMoveDir * -WallMoveParams->SideSpeed);
			break;
		case GfPcWallMoveDir_Down:
			Velocity = UpMoveDir * -WallMoveParams->DownSpeed;
			break;
		case GfPcWallMoveDir_DownRight:
			Velocity = (UpMoveDir * -WallMoveParams->DownSpeed) + (RightMoveDir * WallMoveParams->SideSpeed);
			break;
		case GfPcWallMoveDir_DownLeft:
			Velocity = (UpMoveDir * -WallMoveParams->DownSpeed) + (RightMoveDir * -WallMoveParams->SideSpeed);
			break;
		case GfPcWallMoveDir_Right:
			Velocity = RightMoveDir * WallMoveParams->SideSpeed;
			break;
		case GfPcWallMoveDir_Left:
			Velocity = RightMoveDir * -WallMoveParams->SideSpeed;
			break;
	}
}

bool GfComPropertyPc::IsActiveRangeAccess(const GfPcAccessParams* InParams, GfObjHandle InObjHandle)
{
	GfObj* Obj = GfObjUtil::GetObj(InObjHandle);

	if (not Obj or not Obj->TestAttributeFlag(GfObjAttributeFlag_Access))
	{
		return false;
	}

	if (not GfGameManager::IsEnableFieldAccess())
	{
		return false;
	}

	GfMsgPcFieldGetAccessType GetAccessTypeMsg;

	Obj->ReceiveMessage(GetObj(), GetAccessTypeMsg);

	if (not GetAccessTypeMsg.bValid)
	{
		return false;
	}

	GfObjAcc ObjAcc(Obj);
	mm::Vec3 TargetPos = ObjAcc.GetWorldTransform().Position;
	mm::Vec3 LookPos = Transform.Position + mm::Quat::Rotate(Transform.Rotation, mm::Vec3::UnitZ * InParams->OffsetFront);
	mm::Vec3 LookVector = TargetPos - LookPos;

	if (not mm::Math::IsWithin(LookVector.Y, -InParams->AccessDown, InParams->AccessUpper))
	{
		return false;
	}

	if (mm::Vec3::LengthXZ(LookVector) >= (InParams->AccessRadius + ObjAcc.GetTargetSearchOffset()))
	{
		return false;
	}

	return true;
}

bool GfComPropertyPc::IsActiveRangeLure(const GfPcAccessParams* InParams, GfObjHandle InObjHandle)
{
	GfObj* Obj = GfObjUtil::GetObj(InObjHandle);

	if (not Obj or Obj->GetType() != GfObjType_Enemy)
	{
		return false;
	}

	GfObjAcc ObjAcc(Obj);
	mm::Vec3 TargetPos = ObjAcc.GetWorldTransform().Position;
	mm::Vec3 LookPos = Transform.Position + mm::Quat::Rotate(Transform.Rotation, mm::Vec3::UnitZ * InParams->OffsetFront);
	mm::Vec3 LookVector = TargetPos - LookPos;

	if (not mm::Math::IsWithin(LookVector.Y, -InParams->AccessDown, InParams->AccessUpper))
	{
		return false;
	}

	int16 BonusRange = GfGameManager::GetOwnerBonus().Values[GfOwnerBonusType_LureRange];

	if (mm::Vec3::LengthXZ(LookVector) >= (InParams->AccessRadius + mm::Math::Clamp(BonusRange, 0, 10)))
	{
		return false;
	}

	return true;
}

bool GfComPropertyPc::IsField() const
{
	return Flags.Test(GfComPropertyPcFlag_Field);
}

bool GfComPropertyPc::IsBattle() const
{
	return Flags.Test(GfComPropertyPcFlag_Battle);
}

bool GfComPropertyPc::IsSalvage() const
{
	return Flags.Test(GfComPropertyPcFlag_Salvage);
}

bool GfComPropertyPc::IsMainPc() const
{
	return not FormationIndex;
}

bool GfComPropertyPc::IsBuddy() const
{
	return mm::Math::Odd(FormationIndex);
}

bool GfComPropertyPc::IsDog() const
{
	return Flags.Test(GfComPropertyPcFlag_Dog);
}

bool GfComPropertyPc::IsRide() const
{
	return Flags.Test(GfComPropertyPcFlag_Ride);
}

bool GfComPropertyPc::IsPadControl() const
{
	return Flags.Test(GfComPropertyPcFlag_PadControl);
}

bool GfComPropertyPc::IsDead() const
{
	return Flags.Test(GfComPropertyPcFlag_Dead);
}

bool GfComPropertyPc::IsPlayerDeadSequence() const
{
	return Flags.Test(GfComPropertyPcFlag_PlayerDeadSequence);
}

bool GfComPropertyPc::IsLanding() const
{
	return Flags.Test(GfComPropertyPcFlag_Landing);
}

bool GfComPropertyPc::IsGravity() const
{
	return Flags.Test(GfComPropertyPcFlag_Gravity);
}

bool GfComPropertyPc::IsLookAt() const
{
	return Flags.Test(GfComPropertyPcFlag_LookAt);
}

bool GfComPropertyPc::IsLookIk() const
{
	return Flags.Test(GfComPropertyPcFlag_LookIk);
}

bool GfComPropertyPc::IsIdle() const
{
	return Flags.Test(GfComPropertyPcFlag_Idle);
}

bool GfComPropertyPc::IsWarp() const
{
	return Flags.Test(GfComPropertyPcFlag_Warp);
}

bool GfComPropertyPc::IsHeadDetect() const
{
	return Flags.Test(GfComPropertyPcFlag_HeadDetect);
}

bool GfComPropertyPc::IsWater() const
{
	return Flags.Test(GfComPropertyPcFlag_Water);
}

bool GfComPropertyPc::IsAir() const
{
	return Flags.Test(GfComPropertyPcFlag_Air);
}

bool GfComPropertyPc::IsCloud() const
{
	if (const GfEnvWaterInfo* WaterInfo = GetWaterInfo())
	{
		return WaterInfo->MaterialId == GfEnvMaterialId_Cloud;
	}

	return false;
}

bool GfComPropertyPc::IsInvalidWater() const
{
	return Flags.Test(GfComPropertyPcFlag_InvalidWater);
}

bool GfComPropertyPc::IsSpecialAction() const
{
	return Flags.Test(GfComPropertyPcFlag_SpecialAction);
}

bool GfComPropertyPc::IsAutoRun() const
{
	return Flags.Test(GfComPropertyPcFlag_AutoRun);
}

bool GfComPropertyPc::IsJumpEnable() const
{
	return Flags.Test(GfComPropertyPcFlag_JumpEnable);
}

bool GfComPropertyPc::IsSlide() const
{
	return Flags.Test(GfComPropertyPcFlag_Slide);
}

bool GfComPropertyPc::IsOnSlide() const
{
	return Flags.Test(GfComPropertyPcFlag_OnSlide);
}

bool GfComPropertyPc::IsNoSlide() const
{
	return Flags.Test(GfComPropertyPcFlag_NoSlide);
}

bool GfComPropertyPc::IsSlideSlope() const
{
	if (const GfEnvGroundInfo* GroundInfo = GetGroundInfo())
	{
		if (GroundInfo->MaterialFlags & fw::ColiMaterialFlag_Slide)
		{
			const GfPcSlideParams* SlideParams = GetSlideParams();
			float Angle = mm::Vec3::Angle(mm::Plane::GetNormal(GroundInfo->Plane), mm::Vec3::UnitY);

			if (mm::Math::RadToDeg(Angle) > SlideParams->AngleMin)
			{
				float Height = Transform.Position.Y - GroundInfo->Position.Y;

				return mm::Math::IsWithin(Height, -0.001f, SlideParams->LandHeight);
			}
		}
	}

	return false;
}

bool GfComPropertyPc::IsSlideGroundLanding() const
{
	if (Flags.Test(GfComPropertyPcFlag_Landing))
	{
		if (const GfEnvGroundInfo* GroundInfo = GetGroundInfo())
		{
			if (GroundInfo->MaterialFlags & fw::ColiMaterialFlag_Slide)
			{
				const GfPcSlideParams* SlideParams = GetSlideParams();
				float Angle = mm::Vec3::Angle(mm::Plane::GetNormal(GroundInfo->Plane), mm::Vec3::UnitY);

				return mm::Math::RadToDeg(Angle) > SlideParams->AngleMin;
			}
		}
	}

	return false;
}

bool GfComPropertyPc::IsSlideStop() const
{
	const GfPcSlideParams* SlideParams = GetSlideParams();

	return SlideSpeed <= SlideParams->StopSpeed;
}

bool GfComPropertyPc::IsStartSlidePosture() const
{
	if (not IsOnSlideGround())
	{
		return false;
	}

	const GfPcSlideParams* SlideParams = GetSlideParams();

	if (SlideParams->StartTime > 0.0f)
	{
		if (mm::Vec3::Dot(SlideDir, Velocity + (mm::Vec3::UnitY * VerticalSpeed) + (SlideDir * SlideSpeed)) < SlideParams->StartSpeed)
		{
			return false;
		}
	}

	return true;
}

bool GfComPropertyPc::IsEndSlidePosture() const
{
	if (IsSlideSlope())
	{
		return false;
	}

	const GfPcSlideParams* SlideParams = GetSlideParams();

	if (mm::Vec3::Dot(SlideDir, Velocity + (mm::Vec3::UnitY * VerticalSpeed) + (SlideDir * SlideSpeed)) > SlideParams->EndSpeed)
	{
		return false;
	}

	return true;
}

bool GfComPropertyPc::IsFallFromSlide() const
{
	if (const GfEnvGroundInfo* GroundInfo = GetGroundInfo())
	{
		const GfPcSlideParams* SlideParams = GetSlideParams();

		if ((Transform.Position.Y - GroundInfo->Position.Y) < SlideParams->FallDistance)
		{
			return false;
		}
	}

	return true;
}

bool GfComPropertyPc::IsOnSlideGround() const
{
	if (Flags.Test(GfComPropertyPcFlag_Landing))
	{
		if (const GfEnvGroundInfo* GroundInfo = GetGroundInfo())
		{
			return GroundInfo->MaterialFlags & fw::ColiMaterialFlag_Slide;
		}
	}

	return false;
}

bool GfComPropertyPc::IsBackRangeAir() const
{
	float Angle = GetInputMoveAngle();

	const GfPcFieldCommonParams* CommonParams = GetCommonParams();

	return Angle >= CommonParams->BackAngle;
}

bool GfComPropertyPc::IsWallEnable() const
{
	return Flags.Test(GfComPropertyPcFlag_WallEnable);
}

bool GfComPropertyPc::IsWall() const
{
	return Flags.Test(GfComPropertyPcFlag_Wall);
}

bool GfComPropertyPc::IsOnWall() const
{
	return Flags.Test(GfComPropertyPcFlag_OnWall);
}

bool GfComPropertyPc::IsOnWallInfo() const
{
	return Flags.Test(GfComPropertyPcFlag_OnWallInfo);
}

bool GfComPropertyPc::IsWallDescend() const
{
	return Flags.Test(GfComPropertyPcFlag_WallDescend);
}

bool GfComPropertyPc::IsWallAdsorption()
{
	if (not IsWallEnable())
	{
		return false;
	}

	const GfEnvSensor& EnvSensor = GetObj()->GetEnvSensorComponent()->GetSensor();
	const GfEnvObstacleInfo* ObstacleInfo = EnvSensor.GetObstacleInfo();

	if (not ObstacleInfo)
	{
		return false;
	}

	if (ObstacleInfo->MaterialFlags & fw::ColiMaterialFlag_Move)
	{
		return false;
	}

	if (not (ObstacleInfo->MaterialFlags & fw::ColiMaterialFlag_Climb))
	{
		return false;
	}

	const GfEnvSensorParams* EnvSensorParams = GetObj()->GetEnvSensorComponent()->GetParams();
	GfEnvSensorHorzInfo HorizontalInfo;
	GfEnvSensorHorzPacket HorizontalSearchPacket;

	HorizontalSearchPacket.CheckFlags.Set(GfEnvSensorFlag_Wall);
	HorizontalSearchPacket.ForwardDir = -mm::Plane::GetNormal(ObstacleInfo->Plane);
	HorizontalSearchPacket.StartDistance = 0.0f;
	HorizontalSearchPacket.EndDistance = EnvSensorParams->ObstacleSearchLength;
	HorizontalSearchPacket.WallHeight = EnvSensor.GetWallHeight();
	HorizontalSearchPacket.Data = &HorizontalInfo;

	GfEnvSensor::SearchHorizontal(Transform.Position, HorizontalSearchPacket);

	if (not HorizontalSearchPacket.ResultFlags.Test(GfEnvSensorFlag_Wall))
	{
		return false;
	}

	if (not (HorizontalInfo.Wall.MaterialFlags & fw::ColiMaterialFlag_Climb))
	{
		return false;
	}

	SetOnWallInfo(&HorizontalInfo.Wall);
	FlushWallInfo();

	if (HorizontalInfo.Wall.Distance > (WallAscendStartDistance + WallClimbOffset))
	{
		return false;
	}

	const GfPcFieldWallParams* WallParams = GetWallParams();
	mm::Vec3 InputDir = mm::Vec3::Normalize(GetInputVector());
	mm::Vec3 WallDir = mm::Vec3::NormalizeXZ(-mm::Plane::GetNormal(HorizontalInfo.Wall.Plane));
	float WallAngle = mm::Vec3::Angle(WallDir, InputDir);

	return WallAngle <= mm::Math::DegToRad(WallParams->AdsorptionAngle);
}

bool GfComPropertyPc::IsWallAdsorptionAir()
{
	if (not IsWallEnable())
	{
		return false;
	}

	const GfEnvSensor& EnvSensor = GetObj()->GetEnvSensorComponent()->GetSensor();
	const GfEnvObstacleInfo* ObstacleInfo = EnvSensor.GetObstacleInfo();

	if (not ObstacleInfo)
	{
		return false;
	}

	if (ObstacleInfo->MaterialFlags & fw::ColiMaterialFlag_Move)
	{
		return false;
	}

	if (not (ObstacleInfo->MaterialFlags & fw::ColiMaterialFlag_Climb))
	{
		return false;
	}

	const GfEnvSensorParams* EnvSensorParams = GetObj()->GetEnvSensorComponent()->GetParams();
	GfEnvSensorHorzInfo HorizontalInfo;
	GfEnvSensorHorzPacket HorizontalSearchPacket;

	HorizontalSearchPacket.CheckFlags.Set(GfEnvSensorFlag_Wall);
	HorizontalSearchPacket.ForwardDir = -mm::Plane::GetNormal(ObstacleInfo->Plane);
	HorizontalSearchPacket.StartDistance = 0.0f;
	HorizontalSearchPacket.EndDistance = EnvSensorParams->ObstacleSearchLength;
	HorizontalSearchPacket.WallHeight = EnvSensor.GetWallHeight();
	HorizontalSearchPacket.Data = &HorizontalInfo;

	GfEnvSensor::SearchHorizontal(Transform.Position, HorizontalSearchPacket);

	if (not HorizontalSearchPacket.ResultFlags.Test(GfEnvSensorFlag_Wall))
	{
		return false;
	}

	if (not (HorizontalInfo.Wall.MaterialFlags & fw::ColiMaterialFlag_Climb))
	{
		return false;
	}

	SetOnWallInfo(&HorizontalInfo.Wall);
	FlushWallInfo();

	const GfPcFieldWallParams* WallParams = GetWallParams();

	if (const float* FallElapsedTime = GetObj()->GetBehaviorPcComponent()->GetFallTimerElapsed())
	{
		if (*FallElapsedTime <= WallParams->NoAdsorptionTime)
		{
			return false;
		}
	}

	if (HorizontalInfo.Wall.Distance > (WallParams->AdsorptionOffset + WallClimbOffset))
	{
		return false;
	}

	if (const GfEnvGroundInfo* GroundInfo = EnvSensor.GetGroundInfo())
	{
		if (mm::Plane::Distance(GroundInfo->Plane, Transform.Position) < -WallDescendEndHeight)
		{
			return false;
		}
	}

	mm::Vec3 InputDir = mm::Vec3::Normalize(GetInputVector());
	mm::Vec3 WallDir = mm::Vec3::NormalizeXZ(-mm::Plane::GetNormal(HorizontalInfo.Wall.Plane));
	float WallAngle = mm::Vec3::Angle(WallDir, InputDir);

	return WallAngle <= mm::Math::DegToRad(WallParams->AdsorptionAngle);
}

bool GfComPropertyPc::IsWallAdsorptionUnderWall()
{
	if (not IsWallEnable())
	{
		return false;
	}

	const GfEnvSensor& EnvSensor = GetObj()->GetEnvSensorComponent()->GetSensor();
	const GfEnvObstacleInfo* WallInfo = EnvSensor.GetDescendWallInfo();

	if (not WallInfo)
	{
		return false;
	}

	if (WallInfo->MaterialFlags & fw::ColiMaterialFlag_Move)
	{
		return false;
	}

	if (not (WallInfo->MaterialFlags & fw::ColiMaterialFlag_Climb))
	{
		return false;
	}

	const GfEnvSensorParams* EnvSensorParams = GetObj()->GetEnvSensorComponent()->GetParams();
	GfEnvSensorHorzInfo HorizontalInfo;
	GfEnvSensorHorzPacket HorizontalSearchPacket;

	HorizontalSearchPacket.CheckFlags.Set(GfEnvSensorFlag_Wall);
	HorizontalSearchPacket.ForwardDir = mm::Plane::GetNormal(WallInfo->Plane);
	HorizontalSearchPacket.StartDistance = 0.0f;
	HorizontalSearchPacket.EndDistance = EnvSensorParams->ObstacleSearchLength;
	HorizontalSearchPacket.WallHeight = EnvSensor.GetWallHeight();
	HorizontalSearchPacket.Data = &HorizontalInfo;

	GfEnvSensor::SearchHorizontal(Transform.Position, HorizontalSearchPacket);

	if (HorizontalSearchPacket.ResultFlags.Test(GfEnvSensorFlag_Wall) and mm::Plane::Distance(HorizontalInfo.Wall.Plane, Transform.Position) <= EnvSensorParams->DescendWallSearchFront)
	{
		return false;
	}

	GfEnvObstacleInfo WallDescendInfo;
	GfEnvSensorWallDescendPacket WallDescendSearchPacket;

	WallDescendSearchPacket.CheckFlags.Set(GfEnvSensorFlag_WallDescend);
	WallDescendSearchPacket.Offset = mm::Plane::GetNormal(WallInfo->Plane);
	WallDescendSearchPacket.Offset.Y = EnvSensorParams->ObstacleHeightBase;
	WallDescendSearchPacket.ForwardDir = mm::Plane::GetNormal(WallInfo->Plane);
	WallDescendSearchPacket.DownDir = -mm::Vec3::UnitY;
	WallDescendSearchPacket.StartDistanceHorz = 0.0f;
	WallDescendSearchPacket.EndDistanceHorz = EnvSensorParams->DescendWallSearchDist;
	WallDescendSearchPacket.StartDistanceVert = 0.0f;
	WallDescendSearchPacket.EndDistanceVert = EnvSensorParams->DescendWallSearchDown;
	WallDescendSearchPacket.Data = &WallDescendInfo;

	GfEnvSensor::SearchWallDescend(Transform.Position, WallDescendSearchPacket);

	if (not WallDescendSearchPacket.ResultFlags.Test(GfEnvSensorFlag_WallDescend))
	{
		return false;
	}

	if (not (WallDescendInfo.MaterialFlags & fw::ColiMaterialFlag_Climb))
	{
		return false;
	}

	SetOnWallInfo(&WallDescendInfo);
	FlushWallInfo();

	if (WallDescendInfo.Distance < -(WallDescendStartDistance - WallClimbOffset))
	{
		return false;
	}

	const GfPcFieldWallParams* WallParams = GetWallParams();
	mm::Vec3 InputDir = mm::Vec3::Normalize(GetInputVector());
	mm::Vec3 WallDir = mm::Vec3::NormalizeXZ(mm::Plane::GetNormal(WallDescendInfo.Plane));
	float WallAngle = mm::Vec3::Angle(WallDir, InputDir);

	return WallAngle <= mm::Math::DegToRad(WallParams->AdsorptionAngleDescend);
}

bool GfComPropertyPc::IsWallDetach() const
{
	const GfEnvGroundInfo* GroundInfo = GetGroundInfo();

	if (not GroundInfo)
	{
		return false;
	}

	if (GroundInfo->MaterialFlags & fw::ColiMaterialFlag_Climb)
	{
		return false;
	}

	if (mm::Plane::Distance(GroundInfo->Plane, Transform.Position) >= -WallDescendEndHeight)
	{
		return false;
	}

	return true;
}

bool GfComPropertyPc::IsWallFall() const
{
	if (not GetClimbWallInfo())
	{
		return true;
	}

	if (IsInputFlag(GfPcInput_FieldWallRelease))
	{
		return true;
	}

	return false;
}

bool GfComPropertyPc::IsWallClimbEnd() const
{
	if (mm::Vec3::Dot(Velocity, mm::Vec3::UnitY) <= 0.0f)
	{
		return false;
	}

	const GfEnvSensor& EnvSensor = GetEnvSensor();

	if (EnvSensor.IsWater() and EnvSensor.GetWallObjHandle())
	{
		return false;
	}

	const GfEnvGroundInfo* GroundInfo = GetClimbEndGroundInfo();

	if (not GroundInfo)
	{
		return false;
	}

	if (mm::Plane::Dot(GroundInfo->Plane, mm::Vec3::UnitY) < 0.9f)
	{
		return false;
	}

	if (mm::Plane::Distance(GroundInfo->Plane, Transform.Position) < -WallAscendEndHeight)
	{
		return false;
	}

	return true;
}

bool GfComPropertyPc::IsMovableWall(GfPcWallMoveDir InMoveDir) const
{
	if (InMoveDir == GfPcWallMoveDir_INVALID)
	{
		return false;
	}

	if (IsWallUpMove(InMoveDir))
	{
		if (Flags.Test(GfComPropertyPcFlag_WallPreventUp))
		{
			return false;
		}

		const GfEnvSensor& EnvSensor = GetEnvSensor();

		if (EnvSensor.IsWater() and EnvSensor.GetWallObjHandle())
		{
			if (const GfEnvGroundInfo* ClimbEndGroundInfo = GetClimbEndGroundInfo())
			{
				if ((ClimbEndGroundInfo->Position.Y - Transform.Position.Y) <= mm::Math::Max(WallClimbUpDistance + 1.3f, 0.0f))
				{
					return false;
				}
			}
		}
	}

	return true;
}

bool GfComPropertyPc::IsWallUpMove(GfPcWallMoveDir InMoveDir) const
{
	return mm::OneOf(InMoveDir, GfPcWallMoveDir_Up, GfPcWallMoveDir_UpRight, GfPcWallMoveDir_UpLeft);
}

bool GfComPropertyPc::IsEnableAiWallMove(const mm::Vec2& InInput) const
{
	float UpDownDistance = InInput.Y * (InInput.Y < 0.0f ? WallClimbDownDistance : WallClimbUpDistance);
	float SideDistance = InInput.X * WallClimbSideDistance;
	mm::Vec3 TargetPosition = Transform.Position + (LocalUpDir * UpDownDistance) + (LocalRightDir * SideDistance);
	mm::Vec3 PushVector;

	return not CalcParentPlayerPush(TargetPosition, GetAiWallParams()->NearRange, PushVector);
}

bool GfComPropertyPc::IsEnableAiWallPrepare() const
{
	if (IsMainPc())
	{
		return false;
	}

	return GfObjUtil::GetPropertyPc(GfGamePlayerFormation::GetObjHandle(FormationIndex - 2))->State == GfPropertyPcState_Wall;
}

bool GfComPropertyPc::IsAiWallPreparePosition(const mm::Vec3& InPreparePos) const
{
	return mm::Vec3::DistanceSqrXZ(Transform.Position, InPreparePos) <= mm::Math::Sqr(GetAiWallParams()->PrepareRange);
}

bool GfComPropertyPc::IsEnableAiWallAdsorptionStart(const mm::Vec3& InEnterPos, const mm::Vec3& InPreparePos) const
{
	float DistanceMinSqr = mm::Math::Sqr(GetAiWallParams()->DistanceMin);

	for (uint32 i = 0; i < GF_FORMATION_MAX; ++i)
	{
		if (i != FormationIndex)
		{
			if (GfObjHandle ObjHandle = GfGamePlayerFormation::GetObjHandle(i))
			{
				GfObjPropertyPc* PropertyPc = GfObjUtil::GetPropertyPc(ObjHandle);

				if (PropertyPc->State == GfPropertyPcState_Wall)
				{
					if (mm::Vec3::DistanceSqr(PropertyPc->Transform.Position, InEnterPos) <= DistanceMinSqr)
					{
						return false;
					}
				}
			}
		}
	}

	return mm::Vec3::DistanceSqrXZ(Transform.Position, InPreparePos) <= mm::Math::Sqr(GetAiWallParams()->PrepareRange);
}

bool GfComPropertyPc::IsWallNearPlayer(const mm::Vec3& InPosition) const
{
	const GfPcAiWallParams* AiWallParams = GetAiWallParams();

	for (uint32 i = 0; i < GF_FORMATION_MAX; ++i)
	{
		if (GfGamePlayerFormation::IsMainChar(i))
		{
			if (const GfObjPropertyPc* PropertyPc = GfObjUtil::GetPropertyPc(GfGamePlayerFormation::GetObjHandle(i)))
			{
				if (PropertyPc->State == GfPropertyPcState_Wall)
				{
					if (mm::Vec3::Distance(InPosition, PropertyPc->Transform.Position) < AiWallParams->NearRange)
					{
						return true;
					}
				}
			}
		}
	}

	return false;
}

bool GfComPropertyPc::IsWallJumpAnyPlayer() const
{
	for (uint32 i = 0; i < GF_FORMATION_MAX; ++i)
	{
		if (GfGamePlayerFormation::IsMainChar(i))
		{
			if (GfObj* Obj = GfObjUtil::GetObj(GfGamePlayerFormation::GetObjHandle(i)))
			{
				GfComPropertyPc* PropertyComponent = Obj->GetPropertyPcComponent();

				if (PropertyComponent->IsWall() and PropertyComponent->IsSpecialAction())
				{
					return true;
				}
			}
		}
	}

	return false;
}

bool GfComPropertyPc::CalcParentPlayerPush(const mm::Vec3& InPosition, float InRange, mm::Vec3& OutVector) const
{
	OutVector = mm::Vec3::Zero;

	bool bPush = false;

	if (const GfEnvObstacleInfo* ClimbWallInfo = GetClimbWallInfo())
	{
		for (uint32 i = 0; i < GF_FORMATION_MAX; ++i)
		{
			if (GfGamePlayerFormation::IsMainChar(i))
			{
				if (i == FormationIndex)
				{
					break;
				}

				if (GfObjPropertyPc* PropertyPc = GfObjUtil::GetPropertyPc(GfGamePlayerFormation::GetObjHandle(i)))
				{
					if (PropertyPc->State == GfPropertyPcState_Wall)
					{
						mm::Vec3 PushVector = mm::Vec3::ProjectOnPlane(PropertyPc->Transform.Position - InPosition, mm::Plane::GetNormal(ClimbWallInfo->Plane));
						float PushDistance = mm::Vec3::Length(PushVector) - InRange;

						if (PushDistance < 0.0f)
						{
							mm::Vec3 PushDir = mm::Vec3::Normalize(PushVector);

							if (mm::Vec3::IsNearlyZero(PushDir))
							{
								PushDir = -mm::Vec3::UnitY;
							}

							OutVector += PushDir * PushDistance;

							bPush = true;
						}
					}
				}
			}
		}
	}

	return bPush;
}

mm::Vec3 GfComPropertyPc::CalcAiWallPreparePosition(const mm::Vec3& InPosition, const mm::Plane& InPlane) const
{
	if (InPosition.Y < Transform.Position.Y)
	{
		return InPosition - mm::Plane::GetNormal(InPlane) * (WallDescendStartDistance - WallClimbOffset);
	}
	else
	{
		return InPosition + mm::Plane::GetNormal(InPlane) * (WallAscendStartDistance + WallClimbOffset);
	}
}

mm::Vec2 GfComPropertyPc::CalcAiWallFollowInput(const mm::Vec3& InPosition) const
{
	mm::Vec2 Input = mm::Vec2::Zero;
	mm::Vec3 Vector = InPosition - Transform.Position;
	float CosAngleUp = mm::Vec3::Dot(Vector, LocalUpDir);

	if (CosAngleUp < 0.0f)
	{
		if (CosAngleUp <= -WallClimbDownDistance)
		{
			Input.Y = -1.0f;
		}
	}
	else
	{
		if (CosAngleUp >= WallClimbUpDistance)
		{
			Input.Y = 1.0f;
		}
	}

	float CosAngleSide = mm::Vec3::Dot(Vector, LocalRightDir);

	if (CosAngleSide < 0.0f)
	{
		if (CosAngleSide <= -WallClimbSideDistance)
		{
			Input.X = -1.0f;
		}
	}
	else
	{
		if (CosAngleSide >= WallClimbSideDistance)
		{
			Input.X = 1.0f;
		}
	}

	return Input;
}

bool GfComPropertyPc::IsWaterInterruption() const
{
	return (Transform.Position.Y - WaterHeight + ChestHeight) >= 0.2f;
}

bool GfComPropertyPc::IsWaterDiveMove() const
{
	return MoveType == GfPcMoveType_WaterDive;
}

bool GfComPropertyPc::IsBigSplashFallSpeed() const
{
	const GfPcMoveParams* MoveParams = GetMoveParams();

	return (VerticalSpeed + CollisionVelocity.Y + GetLocomotion().Position.Y + (SlideSpeed * SlideDir.Y)) <= -MoveParams->BigSplashSpeed;
}

bool GfComPropertyPc::IsSwimFromAir() const
{
	const GfPcFieldWaterCommonParams* WaterCommonParams = GetWaterCommonParams();

	return VerticalSpeed >= WaterCommonParams->WaterDiveSpeedMin;
}

bool GfComPropertyPc::IsSwimMoveFromAir() const
{
	const GfPcFieldWaterCommonParams* WaterCommonParams = GetWaterCommonParams();

	if (not HasInputXY())
	{
		return false;
	}

	return mm::Vec3::Length(Velocity) >= WaterCommonParams->SwimEnableSpeed;
}

bool GfComPropertyPc::IsTurnEndRange(const mm::Vec3& InInputDir) const
{
	float Angle = mm::Vec3::Angle(InInputDir, LocalFrontDir);

	const GfPcFieldCommonParams* CommonParams = GetCommonParams();

	return Angle <= CommonParams->TurnEndAngle;
}

bool GfComPropertyPc::IsTurnRange(mm::InlineQueue<GfPcInputHistoryInfo, 16>& InInputHistory, float InDeltaFrame) const
{
	for (GfPcInputHistoryInfo& HistoryInfo : InInputHistory)
	{
		HistoryInfo.Elapsed += InDeltaFrame;
	}

	const GfPcFieldCommonParams* CommonParams = GetCommonParams();
	mm::Vec2 TurnInput = InputXY;

	if (mm::Math::IsWithin(TurnInput.X, -CommonParams->TurnInputThreshold, CommonParams->TurnInputThreshold))
	{
		TurnInput.X = 0.0f;
	}

	if (mm::Math::IsWithin(TurnInput.Y, -CommonParams->TurnInputThreshold, CommonParams->TurnInputThreshold))
	{
		TurnInput.Y = 0.0f;
	}

	if (mm::Vec2::IsNearlyZero(TurnInput))
	{
		return false;
	}

	while (InInputHistory.IsFull() or (InInputHistory.GetSize() >= 2 and InInputHistory[1].Elapsed + (InDeltaFrame * 0.5f) >= 1.0f))
	{
		InInputHistory.PopFront();
	}

	GfPcInputHistoryInfo NewHistoryInfo;

	NewHistoryInfo.Input = TurnInput;

	InInputHistory.PushBack(NewHistoryInfo);

	if (InInputHistory.GetSize() < 2)
	{
		return false;
	}

	if (mm::Vec2::Angle(InInputHistory.GetHead().Input, TurnInput) < CommonParams->TurnAngle)
	{
		return false;
	}

	InInputHistory.Clear();
	InInputHistory.PushBack(NewHistoryInfo);

	return true;
}

bool GfComPropertyPc::IsMove() const
{
	return mm::Vec3::LengthSqr(Velocity) > 0.0f or SlideSpeed > 0.0f;
}

bool GfComPropertyPc::IsStop(float InNoInputElapsed) const
{
	const GfPcFieldCommonParams* CommonParams = GetCommonParams();

	return InNoInputElapsed >= CommonParams->StopFrameCount;
}

bool GfComPropertyPc::IsStuck(float InElapsedTime, float InThreshold) const
{
	if (InElapsedTime <= 0.0f)
	{
		return false;
	}

	float Speed = mm::Vec3::Length(Velocity);
	mm::Vec3 Dir = mm::Vec3::Normalize(Velocity);

	return ((Speed * InElapsedTime) - mm::Vec3::Dot(Dir, Transform.Position - PrevPrevTransform.Position)) >= InThreshold * ml::TimeToFrame(InElapsedTime);
}

bool GfComPropertyPc::IsMainPcMove() const
{
	if (GfGamePlayerFormation::IsMainChar(FormationIndex))
	{
		return IsMove();
	}

	if (GfObjHandle FollowObjHandle = GfGamePlayerFormation::GetFollowObjHandle(FormationIndex))
	{
		if (GfObjPropertyPc* FollowPropertyPc = GfObjUtil::GetPropertyPc(FollowObjHandle))
		{
			return FollowPropertyPc->bMoving;
		}
	}

	return false;
}

bool GfComPropertyPc::IsBuddyPcMove() const
{
	if (AngularVelocity != 0.0f)
	{
		return true;
	}

	if (IsMove())
	{
		return true;
	}

	return false;
}

bool GfComPropertyPc::IsFollowMainPc(float InFollowDist, float InGoalDist) const
{
	if (FormationIndex == 0)
	{
		return true;
	}

	const GfPcAiFollowMainParams* Params = GetAiFollowMainParams();

	if (InFollowDist > Params->FollowDist)
	{
		return true;
	}

	if (GfObjUtil::IsBattle(GfGameParty::GetLeader()))
	{
		return true;
	}

	if (InGoalDist > Params->StopDist)
	{
		if (IsMainPcMove())
		{
			return true;
		}
	}

	return false;
}

bool GfComPropertyPc::IsFollowBuddyPc(float InGoalDist) const
{
	if (GfObjHandle FollowObjHandle = GfGamePlayerFormation::GetFollowObjHandle(FormationIndex))
	{
		if (GfObjPropertyPc* FollowPropertyPc = GfObjUtil::GetPropertyPc(FollowObjHandle))
		{
			if (FollowPropertyPc->State == GfPropertyPcState_Wall)
			{
				return false;
			}
		}
	}

	const GfPcAiFollowBuddyParams* Params = GetAiFollowBuddyParams();

	if (InGoalDist > Params->StopDist)
	{
		if (IsBuddyPcMove())
		{
			return true;
		}
	}

	if (IsMainPcMove())
	{
		return true;
	}

	return false;
}

bool GfComPropertyPc::IsNearPlayer(const mm::Vec3& InPosition, float InRange) const
{
	float RangeSqr = mm::Math::Sqr(InRange);

	for (uint32 i = 0; i < GF_FORMATION_MAX; ++i)
	{
		if (i != FormationIndex)
		{
			if (GfObjHandle ObjHandle = GfGamePlayerFormation::GetObjHandle(i))
			{
				if (GfObjPropertyPc* PropertyPc = GfObjUtil::GetPropertyPc(ObjHandle))
				{
					if (mm::Vec3::DistanceSqr(PropertyPc->Transform.Position, InPosition) <= RangeSqr)
					{
						return true;
					}
				}
			}
		}
	}

	return false;
}

bool GfComPropertyPc::IgnoreOnGroundJump(float InElapsedTime) const
{
	const GfPcFieldCommonParams* CommonParams = GetCommonParams();

	return InElapsedTime < CommonParams->IgnoreTimeJump;
}

bool GfComPropertyPc::IsInputFlag(GfPcInput InInput) const
{
	return mm::Bit::Test(InputBitmap, InInput);
}

bool GfComPropertyPc::HasInputXY() const
{
	const GfPcInputParams* InputParams = GetInputParams();

	return mm::Math::Abs(InputXY.X) >= InputParams->Threshold or mm::Math::Abs(InputXY.Y) >= InputParams->Threshold;
}

bool GfComPropertyPc::IsInputInverseDir() const
{
	return mm::Vec3::Dot(GetInputVector(), LocalFrontDir) < 0.0f;
}

bool GfComPropertyPc::IsInputInverseDirAutoRun() const
{
	float Angle = 0.0f;

	if (Flags.Test(GfComPropertyPcFlag_Wall))
	{
		Angle = mm::Vec2::Angle(mm::Vec2::Normalize(InputXY), mm::Vec2::Normalize(PrevInputXY));
	}
	else
	{
		mm::Vec3 InputVector = GetInputVector();

		if (mm::Vec3::IsNearlyZero(InputVector))
		{
			return false;
		}

		Angle = mm::Vec3::Angle(mm::Vec3::Normalize(InputVector), LocalFrontDir);
	}

	return Angle >= GetCommonParams()->TurnAngle;
}

mm::Vec2 GfComPropertyPc::GetInputXY() const
{
	return InputXY;
}

mm::Vec3 GfComPropertyPc::GetInputVector() const
{
	return WorldFrontDir * InputXY.Y + WorldRightDir * InputXY.X;
}

float GfComPropertyPc::GetInputFrontAngle() const
{
	mm::Vec3 InputVec = GetInputVector();

	if (mm::Vec3::IsNearlyZero(InputVec))
	{
		return 0.0f;
	}

	mm::Vec3 InputDir = mm::Vec3::Normalize(InputVec);

	return mm::Vec3::Angle(InputDir, LocalFrontDir);
}

float GfComPropertyPc::GetInputMoveAngle() const
{
	mm::Vec3 InputVec = GetInputVector();

	if (mm::Vec3::IsNearlyZero(InputVec))
	{
		return 0.0f;
	}

	mm::Vec3 InputDir = mm::Vec3::Normalize(InputVec);
	mm::Vec3 MoveDir;

	if (mm::Vec3::IsNearlyZero(Velocity))
	{
		MoveDir = LocalFrontDir;
	}
	else
	{
		MoveDir = mm::Vec3::Normalize(Velocity);
	}

	return mm::Vec3::Angle(InputDir, MoveDir);
}

float GfComPropertyPc::GetGravity() const
{
	if (Flags.Test(GfComPropertyPcFlag_Gravity))
	{
		const GfPcMoveParams* MoveParams = GetMoveParams();

		return -MoveParams->Gravity;
	}
	else
	{
		return 0.0f;
	}
}

float GfComPropertyPc::GetSpeedEffect() const
{
	const GfOwnerBonus& OwnerBonus = GfGameManager::GetOwnerBonus();
	float SpeedEffect = OwnerBonus.SpeedRate + (OwnerBonus.Values[GfOwnerBonusType_SpeedEffect] / 100.0f);

	SpeedEffect = mm::Math::Clamp(SpeedEffect - 1.0f, 0.0f, 0.5f);

	if (WaterState == GfPcWaterState_Wade)
	{
		const GfPcFieldCommonParams* CommonParams = GetCommonParams();

		if (Flags.Test(GfComPropertyPcFlag_EnvDamage))
		{
			SpeedEffect -= CommonParams->PoisonSlow;
		}
		else
		{
			SpeedEffect -= CommonParams->WaterSlow;
		}
	}

	return SpeedEffect;
}

float GfComPropertyPc::GetSlideSpeed() const
{
	return SlideSpeed;
}

const mm::Vec3& GfComPropertyPc::GetSlideDir() const
{
	return SlideDir;
}

const mm::Vec3& GfComPropertyPc::GetCollisionVelocity() const
{
	return CollisionVelocity;
}

const mm::Vec3& GfComPropertyPc::GetVelocity() const
{
	return Velocity;
}

const mm::Vec3& GfComPropertyPc::GetLocalFrontDir() const
{
	return LocalFrontDir;
}

const mm::Vec3& GfComPropertyPc::GetWorldUpDir() const
{
	return WorldUpDir;
}

const mm::Vec3& GfComPropertyPc::GetWorldRightDir() const
{
	return WorldRightDir;
}

float GfComPropertyPc::GetChildFrameHeight() const
{
	return GetObj()->GetTransformComponent()->GetChildFrame()->GetSyncedLocalPosition().Y;
}

float GfComPropertyPc::GetChestHeight() const
{
	return ChestHeight;
}

float GfComPropertyPc::GetWaterDepth() const
{
	return WaterDepth;
}

GfPcWaterState GfComPropertyPc::GetWaterState() const
{
	return WaterState;
}

uint32 GfComPropertyPc::GetFormationIndex() const
{
	return FormationIndex;
}

GfPcWallMoveDir GfComPropertyPc::GetWallMoveDir() const
{
	return WallMoveDir;
}

const GfPcInputParams* GfComPropertyPc::GetInputParams() const
{
	return CommonParamList->GetParam<GfPcInputParams>(GfParamPcCommon_Input);
}

const GfPcMoveParams* GfComPropertyPc::GetMoveParams() const
{
	return CommonParamList->GetParam<GfPcMoveParams>(GfParamPcCommon_Move);
}

const GfPcWarpParams* GfComPropertyPc::GetWarpParams() const
{
	return CommonParamList->GetParam<GfPcWarpParams>(GfParamPcCommon_Warp);
}

const GfPcSlideParams* GfComPropertyPc::GetSlideParams() const
{
	return CommonParamList->GetParam<GfPcSlideParams>(GfParamPcCommon_Slide);
}

const GfPcFieldCommonParams* GfComPropertyPc::GetCommonParams() const
{
	return FieldParamList->GetParam<GfPcFieldCommonParams>(GfParamPcActField_Common);
}

const GfPcFieldBrakeParams* GfComPropertyPc::GetBrakeParams() const
{
	return FieldParamList->GetParam<GfPcFieldBrakeParams>(GfParamPcActField_Brake);
}

const GfPcFieldRunParams* GfComPropertyPc::GetRunParams() const
{
	return FieldParamList->GetParam<GfPcFieldRunParams>(GfParamPcActField_Run);
}

const GfPcFieldTurnParams* GfComPropertyPc::GetTurnParams() const
{
	return FieldParamList->GetParam<GfPcFieldTurnParams>(GfParamPcActField_Turn);
}

const GfPcFieldTurnParams* GfComPropertyPc::GetIdleTurnParams() const
{
	return FieldParamList->GetParam<GfPcFieldTurnParams>(GfParamPcActField_IdleTurn);
}

const GfPcFieldJumpParams* GfComPropertyPc::GetJumpParams() const
{
	return FieldParamList->GetParam<GfPcFieldJumpParams>(GfParamPcActField_Jump);
}

const GfPcFieldJumpBackParams* GfComPropertyPc::GetJumpBackParams() const
{
	return FieldParamList->GetParam<GfPcFieldJumpBackParams>(GfParamPcActField_JumpBack);
}

const GfPcFieldFallDownParams* GfComPropertyPc::GetFallDownParams() const
{
	return FieldParamList->GetParam<GfPcFieldFallDownParams>(GfParamPcActField_FallDown);
}

const GfPcFieldWaterCommonParams* GfComPropertyPc::GetWaterCommonParams() const
{
	return FieldParamList->GetParam<GfPcFieldWaterCommonParams>(GfParamPcActField_WaterCommon);
}

const GfPcFieldRunParams* GfComPropertyPc::GetSwimParams() const
{
	return FieldParamList->GetParam<GfPcFieldRunParams>(GfParamPcActField_Swim);
}

const GfPcFieldTurnParams* GfComPropertyPc::GetWaterTurnParams()
{
	return FieldParamList->GetParam<GfPcFieldTurnParams>(GfParamPcActField_WaterTurn);
}

const GfPcFieldWaterSinkParams* GfComPropertyPc::GetWaterSinkParams() const
{
	return FieldParamList->GetParam<GfPcFieldWaterSinkParams>(GfParamPcActField_WaterSink);
}

const GfPcFieldWaterRiseParams* GfComPropertyPc::GetWaterRiseParams() const
{
	return FieldParamList->GetParam<GfPcFieldWaterRiseParams>(GfParamPcActField_WaterRise);
}

const GfPcFieldWaterRiseParams* GfComPropertyPc::GetWaterHoleRiseParams() const
{
	return FieldParamList->GetParam<GfPcFieldWaterRiseParams>(GfParamPcActField_WaterHoleRise);
}

const GfPcFieldWallParams* GfComPropertyPc::GetWallParams() const
{
	return FieldParamList->GetParam<GfPcFieldWallParams>(GfParamPcActField_WallCommon);
}

const GfPcFieldWallMoveParams* GfComPropertyPc::GetWallMoveParams() const
{
	return FieldParamList->GetParam<GfPcFieldWallMoveParams>(GfParamPcActField_WallMove);
}

const GfPcFieldSlideMoveParams* GfComPropertyPc::GetSlideMoveParams() const
{
	return FieldParamList->GetParam<GfPcFieldSlideMoveParams>(GfParamPcActField_SlideMove);
}

const GfPcFieldWaterFadeParams* GfComPropertyPc::GetWaterFadeParams() const
{
	return FieldParamList->GetParam<GfPcFieldWaterFadeParams>(GfParamPcActField_WaterFade);
}

const GfPcAiSensorParams* GfComPropertyPc::GetAiSensorParams() const
{
	return CommonParamList->GetParam<GfPcAiSensorParams>(GfParamPcCommon_SensorAi);
}

const void* GfComPropertyPc::GetAiParams(uint32 InIndex) const
{
	return GetObj()->GetBehaviorPcComponent()->GetAiParams(InIndex);
}

const GfPcAiFollowMainParams* GfComPropertyPc::GetAiFollowMainParams() const
{
	return mm::Cast<GfPcAiFollowMainParams>(GetAiParams(WaterState == GfPcWaterState_Swim ? GfParamPcAiField_FollowMainWater : GfParamPcAiField_FollowMain));
}

const GfPcAiFollowBuddyParams* GfComPropertyPc::GetAiFollowBuddyParams() const
{
	return mm::Cast<GfPcAiFollowBuddyParams>(GetAiParams(WaterState == GfPcWaterState_Swim ? GfParamPcAiField_FollowBuddyWater : GfParamPcAiField_FollowBuddy));
}

const GfPcAiJumpParams* GfComPropertyPc::GetAiJumpParams() const
{
	return mm::Cast<GfPcAiJumpParams>(GetAiParams(GfParamPcAiField_Jump));
}

const GfPcAiWallParams* GfComPropertyPc::GetAiWallParams() const
{
	return mm::Cast<GfPcAiWallParams>(GetAiParams(GfParamPcAiField_Wall));
}

GfObjHandle GfComPropertyPc::GetTarget() const
{
	return TargetProperty->ObjHandle;
}

GfObjHandle GfComPropertyPc::GetBuddyObjHandle() const
{
	return GfGamePlayerFormation::GetObjHandle(FormationIndex ^ 0x1);
}

const fw::Transform& GfComPropertyPc::GetTransform() const
{
	return Transform;
}

const fw::Transform& GfComPropertyPc::GetPrevTransform() const
{
	return PrevTransform;
}

const fw::Transform& GfComPropertyPc::GetPrevPrevTransform() const
{
	return PrevPrevTransform;
}

const fw::Transform& GfComPropertyPc::GetLocomotion() const
{
	if (Flags.Test(GfComPropertyPcFlag_Locomotion))
	{
		return LocomotionTransform;
	}
	else
	{
		return fw::Transform::Identity;
	}
}

const GfEnvGroundInfo* GfComPropertyPc::GetGroundInfo() const
{
	return GetEnvSensor().GetGroundInfo();
}

const GfEnvWaterInfo* GfComPropertyPc::GetWaterInfo() const
{
	return GetEnvSensor().GetWaterInfo();
}

const GfEnvKillInfo* GfComPropertyPc::GetKillPlaneInfo() const
{
	return GetEnvSensor().GetKillInfo();
}

const GfEnvObstacleInfo* GfComPropertyPc::GetOnWallInfo() const
{
	if (Flags.Test(GfComPropertyPcFlag_OnWallInfo))
	{
		return &OnWallInfo;
	}
	else
	{
		return nullptr;
	}
}

const GfEnvObstacleInfo* GfComPropertyPc::GetWallInfoBase() const
{
	if (const GfEnvObstacleInfo* OnWallInfo = GetOnWallInfo())
	{
		if (not IsWallDescend())
		{
			if (const GfEnvObstacleInfo* WallInfo = GetEnvSensor().GetWallInfo())
			{
				return WallInfo;
			}
		}

		return OnWallInfo;
	}

	return nullptr;
}

const GfEnvObstacleInfo* GfComPropertyPc::GetClimbWallInfo() const
{
	if (const GfEnvObstacleInfo* WallInfo = GetEnvSensor().GetWallInfo())
	{
		if (WallInfo->MaterialFlags & fw::ColiMaterialFlag_Climb)
		{
			return WallInfo;
		}
	}

	return nullptr;
}

const GfEnvObstacleInfo* GfComPropertyPc::GetDescendWallInfo() const
{
	if (const GfEnvObstacleInfo* WallInfo = GetEnvSensor().GetDescendWallInfo())
	{
		return WallInfo;
	}

	return nullptr;
}

const GfEnvGroundInfo* GfComPropertyPc::GetClimbEndGroundInfo() const
{
	return GetEnvSensor().GetWallEndGroundInfo();
}

const GfPcBigJumpInfo* GfComPropertyPc::GetBigJumpInfo() const
{
	if (Flags.Test(GfComPropertyPcFlag_BigJumpInfo))
	{
		return &BigJumpInfo;
	}
	else
	{
		return nullptr;
	}
}

const GfPcWarpInfo* GfComPropertyPc::GetWarpInfo() const
{
	if (Flags.Test(GfComPropertyPcFlag_WarpInfo))
	{
		return &WarpInfo;
	}
	else
	{
		return nullptr;
	}
}

const GfPcWallJumpInfo* GfComPropertyPc::GetWallJumpInfo() const
{
	if (Flags.Test(GfComPropertyPcFlag_WallJumpInfo))
	{
		return &WallJumpInfo;
	}
	else
	{
		return nullptr;
	}
}

GfEnvSensor& GfComPropertyPc::GetEnvSensor()
{
	return GetObj()->GetEnvSensorComponent()->GetSensor();
}

const GfEnvSensor& GfComPropertyPc::GetEnvSensor() const
{
	return GetObj()->GetEnvSensorComponent()->GetSensor();
}

btl::Character* GfComPropertyPc::GetBattleCharacter() const
{
	return btl::CharacterManager::GetCharacter(BattleCharacterHandle);
}

btl::CharacterParameter* GfComPropertyPc::GetBattleCharacterParameter() const
{
	return GetBattleCharacter()->GetParameter();
}
