#include "GfPlayerCamera.h"

#include "GfBdat_CAM_MaxLevel.h"
#include "GfBdat_CAM_Params.h"
#include "GfCameraUtil.h"
#include "GfDataManager.h"
#include "GfDataUtil.h"
#include "GfGameManager.h"
#include "GfManager.h"
#include "GfObjAcc.h"
#include "GfObjUtil.h"
#include "GfPlayerCameraTarget.h"
#include "GfSaveData.h"
#include "GfSmallComSetCameraType.h"

#include "bdat/Sheet.h"

#include "btl/BattleGlobal.h"

#include "fw/ColiCommon.h"
#include "fw/ParamList.h"

#include "ml/DeviceGraphics.h"
#include "ml/SceneObjCamera.h"

GfPlayerCamera* GfPlayerCamera::Create()
{
	const GfPlayerCameraParams* Params = GfManager::GetParamList(GfParamList_Camera)->GetParam<GfPlayerCameraParams>(GfParamCamera_Player);

	return mm::New<GfPlayerCamera>(MM_TAG_ALLOC(fw::Mem_Proc), Params);
}

void GfPlayerCamera::SetOnceOff()
{
	bActivateReset = false;
}

GfPlayerCamera::GfPlayerCamera(const GfPlayerCameraParams* InParams)
	: fw::Camera(fw::Mem_Proc)
{
	Params = InParams;

	SetClip(0.4f, 80000.0f);

	HorzCollisionQueryParams.Type = fw::ColiQueryType_ResultOne;
	HorzCollisionQueryParams.Flags = fw::ColiQueryFlag_Grand | fw::ColiQueryFlag_GrandChar;
	HorzCollisionQueryParams.MaterialFlags = ~fw::ColiMaterialFlag_Obstacle;

	VertCollisionQueryParams.Type = fw::ColiQueryType_ResultOne;
	VertCollisionQueryParams.Flags = fw::ColiQueryFlag_Grand | fw::ColiQueryFlag_GrandChar;
	VertCollisionQueryParams.MaterialFlags = ~(fw::ColiMaterialFlag_Water | fw::ColiMaterialFlag_Obstacle);

	bActivateReset = false;

	uint32 ScreenWidth = ml::DeviceGraphics::GetScreenWidth();
	uint32 ScreenHeight = ml::DeviceGraphics::GetScreenHeight();

	if (ScreenWidth > 0 and ScreenHeight > 0)
	{
		AspectRatio = mm::Math::FDiv(ScreenWidth, ScreenHeight);
	}

	float CollisionDistance = mm::Math::Tan(mm::Math::DegToRad(InParams->FieldOfView) * 0.5f) * 0.4f;

	CollisionUpDistance = CollisionDistance;
	CollisionSideDistance = CollisionDistance * AspectRatio;

	ZoomSpeedMaxLevel = CAM_MaxLevel_ZoomSpeed(1);
	RotationSpeedMaxLevel = CAM_MaxLevel_RotSpeed(1);
	ReviseResetMaxLevel = CAM_MaxLevel_RevReset(1);
	ReviseAutoMaxLevel = CAM_MaxLevel_RevAuto(1);

	for (uint32 IterParamId : CAM_Params)
	{
		GfPlayerCameraLevelParam& ParamLevel = LevelParams.Add();

		ParamLevel.ZoomSpeed = CAM_Params_ZoomSpeed(IterParamId) / 100.0f;
		ParamLevel.YawRotationSpeed = mm::Math::DegToRad(CAM_Params_YawRotSpeed(IterParamId));
		ParamLevel.PitchRotationSpeed = mm::Math::DegToRad(CAM_Params_PitchRotSpeed(IterParamId));
		ParamLevel.RotateReviseReset = CAM_Params_RevReset(IterParamId) / 100.0f;
		ParamLevel.RotateReviseAuto = CAM_Params_RevAuto(IterParamId) / 100.0f;
	}
}

GfPlayerCamera::~GfPlayerCamera()
{
}

void GfPlayerCamera::OnActivate()
{
	if (bActivateReset)
	{
		return;
	}

	bActivateReset = true;

	GfPlayerCameraTarget* CameraTarget = GfPlayerCameraTarget::GetPtr();

	if (not CameraTarget)
	{
		return;
	}

	GoalYaw = GetYaw(mm::Quat::Rotate(CameraTarget->Transform.Rotation, -mm::Vec3::UnitZ));
	CurYaw = GoalYaw;
	PitchOffset = GetPitch(mm::Vec3(0.0f, Params->LookHeight - Params->CameraHeight, Params->DistanceDefault));
	GoalPitch = 0.0f;
	CurPitch = GoalPitch;
	GoalDistance = GfDataUtil::GetCameraDistance();
	CurDistance = GoalDistance;
	GoalHeight = GfDataUtil::GetCameraHeight();
	CurHeight = GoalHeight;
	Side = GfPlayerCameraSide(GfDataUtil::GetCameraSide());
	CurSideDistance = Params->SideDistance[Side];
	GoalSideDistance = CurSideDistance;
	GoalAt = CameraTarget->Transform.Position;

	UpdateTarget(CameraTarget->Transform, true);

	CurYaw = GoalYaw;
	CurPitch = GoalPitch;
	CurAt = GoalAt;
	bTrackingBlend = false;
	LevelEye = GoalAt + mm::Quat::Rotate(mm::Quat::Yaw(CurYaw), mm::Vec3::UnitZ * CurDistance);

	float LookHeight = CurHeight + Params->LookHeight + Params->HeightMax * mm::Math::Alpha(CurDistance, Params->DistanceMin, Params->DistanceMax);
	mm::Vec3 InvLookVector = mm::Quat::Rotate(mm::Quat::YawPitchRoll(mm::Vec3(-PitchOffset - CurPitch, CurYaw, 0.0f)), mm::Vec3::UnitZ * CurDistance);
	mm::Vec3 NewAt = GoalAt + mm::Vec3(0.0f, LookHeight, 0.0f);
	mm::Vec3 NewEye = NewAt + InvLookVector;

	if (mm::Math::Abs(CurSideDistance) >= 0.01f)
	{
		UpdateCollisionSide(NewEye, NewAt);
	}

	UpdateCollision(NewEye, NewAt);

	CurDistance = GoalDistance;

	SetFov(Params->FieldOfView);
	SetLookAt(NewEye, NewAt, 0.0f);
}

void GfPlayerCamera::Update(const fw::UpdateInfo& InUpdateInfo)
{
	if (GfGameManager::IsLeaveGame())
	{
		return;
	}

	if (GfGameManager::IsPlayerCameraPause())
	{
		return;
	}

	GfPlayerCameraTarget* CameraTarget = GfPlayerCameraTarget::GetPtr();

	if (not CameraTarget)
	{
		return;
	}

	if (bResetClimb)
	{
		ResetClimbTime -= InUpdateInfo.ElapsedGameTime;

		if (ResetClimbTime <= 0.0f)
		{
			bResetClimb = false;

			if (IsResetClimb())
			{
				ResetClimb();
			}
		}
	}

	if (ControlType != CameraTarget->ControlType)
	{
		if (CameraTarget->ControlType == GfPlayerCameraControlType_Battle)
		{
			GfSmallComSetCameraType::Create(not bManual);

			if (Params->Flags & GfPlayerCameraFlag_SemiManual)
			{
				bSemiManual = true;
				SemiManualTime = 1.0f;
			}
		}
		else
		{
			GfSmallComSetCameraType::Create(false);
		}

		ControlType = CameraTarget->ControlType;
	}

	bool bForceTargeting = bSemiManual;

	if (bSemiManual)
	{
		SemiManualTime -= InUpdateInfo.ElapsedGameTime;

		if (SemiManualTime <= 0.0f)
		{
			bSemiManual = false;
		}
	}

	GoalAt = CameraTarget->Transform.Position;

	UpdateTracking(InUpdateInfo, CameraTarget->bWall, CameraTarget->bBigJump);
	UpdatePadControl(InUpdateInfo, CameraTarget->Transform);
	UpdateSlope();
	UpdateTarget(CameraTarget->Transform, bForceTargeting);

	float YawChange = GoalYaw - CurYaw;
	float YawChangeAbs = mm::Math::Abs(YawChange);

	if (YawChangeAbs > MM_PI)
	{
		if (YawChange >= 0.0f)
		{
			CurYaw += MM_PI2;
		}
		else
		{
			CurYaw -= MM_PI2;
		}
	}

	if (YawChangeAbs < 0.1f)
	{
		bResetting = false;
	}

	float RotateRevise = GetRotateRevise();
	float PitchRotateRevise = bSlope ? Params->RotateReviseSlope : RotateRevise;

	float ElapsedFrame = ml::TimeToFrame(InUpdateInfo.ElapsedRealTime);
	float DistanceAlpha = mm::Math::RateAlpha(Params->DistanceRevise, ElapsedFrame);

	CurYaw += (GoalYaw - CurYaw) * mm::Math::RateAlpha(RotateRevise, ElapsedFrame);
	CurPitch += (GoalPitch - CurPitch) * mm::Math::RateAlpha(PitchRotateRevise, ElapsedFrame);
	CurDistance += (GoalDistance - CurDistance) * DistanceAlpha;
	CurHeight += (GoalHeight - CurHeight) * DistanceAlpha;
	CurSideDistance += (GoalSideDistance - CurSideDistance) * DistanceAlpha;

	float BaseLookHeight = CurHeight;
	float DistanceLookHeight = Params->HeightMax * mm::Math::Alpha(CurDistance, Params->DistanceMin, Params->DistanceMax);

	if (CameraTarget->bWater)
	{
		if (CurAt.Y < CameraTarget->WaterHeight)
		{
			float AtHeight = CurAt.Y + BaseLookHeight + Params->LookHeight + DistanceLookHeight;
			float WaterHeightThreshold = CameraTarget->WaterHeight + 0.2f;

			if (AtHeight < WaterHeightThreshold)
			{
				BaseLookHeight += WaterHeightThreshold - AtHeight;
			}
		}
	}

	float LookHeight = BaseLookHeight + Params->LookHeight + DistanceLookHeight;
	mm::Vec3 InvLookVector = mm::Quat::Rotate(mm::Quat::YawPitchRoll(mm::Vec3(-PitchOffset - CurPitch, CurYaw, 0.0f)), mm::Vec3::UnitZ * CurDistance);
	mm::Vec3 NewAt = CurAt + mm::Vec3(0.0f, LookHeight, 0.0f);
	mm::Vec3 NewEye = NewAt + InvLookVector;

	if (mm::Math::Abs(CurSideDistance) >= 0.01f)
	{
		UpdateCollisionSide(NewEye, NewAt);
	}

	if (LookHeight >= 1.0f)
	{
		mm::Vec3 FromAt(NewAt.X, mm::Math::Max(CurAt.Y, CameraTarget->Transform.Position.Y) + 1.0f, NewAt.Z);

		UpdateCollisionUp(FromAt, NewEye, NewAt);
	}

	UpdateCollision(NewEye, NewAt);

	LevelEye = CameraTarget->Transform.Position + mm::Quat::Rotate(mm::Quat::Yaw(CurYaw), mm::Vec3::UnitZ * GoalDistance);
	CurDistance = GoalDistance;
	CurHeight = GoalHeight;

	SetFov(Params->FieldOfView);
	SetLookAt(NewEye, NewAt, GoalRoll);

	btl::BattleGlobal::ApplyCameraAdjustment(NewEye, NewAt);

	ViewMatrix = mm::Mat44::View(NewEye, NewAt, Roll);
}

void GfPlayerCamera::UpdateViewMatrix()
{
	UpdateCollision(Eye, At);

	CurDistance = GoalDistance;

	fw::Camera::UpdateViewMatrix();
}

void GfPlayerCamera::UpdateTracking(const fw::UpdateInfo& InUpdateInfo, bool bInWall, bool bInBigJump)
{
	GfPlayerCameraTarget* CameraTarget = GfPlayerCameraTarget::GetPtr();
	mm::Vec3 TrackingAt = GoalAt;
	float TrackingSpeed;

	if (not IsTargetLock())
	{
		if (bTrackingMode)
		{
			bTrackingBlend = true;
			bTrackingMode = false;
		}

		if (bTrackingBlend)
		{
			TrackingSpeed = 0.3f;

			if (mm::Vec3::DistanceXZ(TrackingAt, CurAt) < 0.05f)
			{
				bTrackingBlend = false;
			}
		}
		else
		{
			TrackingSpeed = 0.2f;

			CurAt.X = TrackingAt.X;
			CurAt.Z = TrackingAt.Z;
		}
	}
	else
	{
		bTrackingMode = true;

		if (bTrackingBlend)
		{
			TrackingSpeed = 0.1f;

			if (mm::Vec3::DistanceXZ(TrackingAt, CurAt) < 0.05f)
			{
				bTrackingBlend = false;
			}
		}
		else
		{
			TrackingSpeed = 0.0f;

			if (mm::Vec3::DistanceXZ(TrackingAt, CurAt) > 1.5f)
			{
				bTrackingBlend = true;
			}
		}
	}

	if (bInWall)
	{
		TrackingHeight = TrackingAt.Y;
	}
	else if (bInBigJump)
	{
		CurAt.Y = TrackingAt.Y;
		TrackingHeight = TrackingAt.Y;
	}
	else if (CameraTarget->bAir)
	{
		if (not bAir)
		{
			bAir = true;
			TrackingHeight = CurAt.Y;
		}

		if (TrackingHeight >= CameraTarget->GroundHeight)
		{
			TrackingAt.Y = TrackingHeight;
		}
		else
		{
			TrackingAt.Y = CameraTarget->GroundHeight;
		}

		if (GoalAt.Y < TrackingHeight)
		{
			if (GoalAt.Y >= CameraTarget->GroundHeight or not CameraTarget->bWater)
			{
				CurAt.Y = GoalAt.Y;
				TrackingAt.Y = GoalAt.Y;
			}
			else
			{
				CurAt.Y = CameraTarget->GroundHeight;
				TrackingAt.Y = CameraTarget->GroundHeight;
			}
		}

		if (CameraTarget->bAttach)
		{
			CurAt.Y = TrackingAt.Y;
		}
	}
	else
	{
		if (bAir)
		{
			bAir = false;
			TrackingHeight = CameraTarget->GroundHeight;
		}

		if ((TrackingHeight - CameraTarget->GroundHeight) < 1.0f)
		{
			TrackingHeight = CameraTarget->GroundHeight;
		}

		CurAt.Y = mm::Math::Min(CurAt.Y, TrackingAt.Y);

		if (CameraTarget->bAttach)
		{
			CurAt.Y = TrackingAt.Y;
		}

		if (not CameraTarget->bGround)
		{
			TrackingAt.Y = GoalAt.Y;

			CurAt.Y = GoalAt.Y;
			TrackingHeight = GoalAt.Y;
		}
	}

	float ElapsedFrame = ml::TimeToFrame(InUpdateInfo.ElapsedRealTime);
	float TrackingAlpha = mm::Math::RateAlpha(TrackingSpeed, ElapsedFrame);
	float TrackingHeightAlpha = mm::Math::RateAlpha(0.2f, ElapsedFrame);

	CurAt += (TrackingAt - CurAt) * mm::Vec3(TrackingAlpha, TrackingHeightAlpha, TrackingAlpha);
}

void GfPlayerCamera::UpdateCollision(mm::Vec3& InOutEye, mm::Vec3& InOutAt)
{
	mm::Vec3 InvLookVector = InOutEye - InOutAt;
	float LookDistance = mm::Vec3::Length(InvLookVector);
	mm::Vec3 InvLookDir = mm::Vec3::Normalize(InvLookVector);
	mm::Vec3 SideDir = mm::Vec3::Normalize(mm::Vec3::Cross(InvLookDir, mm::Vec3::UnitY));
	mm::Vec3 UpDir = mm::Vec3::Normalize(mm::Vec3::Cross(SideDir, InvLookDir));
	mm::Vec3 CollisionUpVector = UpDir * CollisionUpDistance;
	mm::Vec3 CollisionSideVectorInner = SideDir * CollisionSideDistance;
	mm::Vec3 CollisionSideVectorOuter = SideDir * (CollisionSideDistance + 0.1f);
	mm::Vec3 TopRightStart = InOutAt + CollisionUpVector;
	mm::Vec3 TopRightEnd = TopRightStart + CollisionSideVectorOuter;
	mm::Vec3 TopRightHitPosition;
	float TopRightHitDistance;

	if (GetHitPosition(HorzCollisionQueryParams, TopRightStart, TopRightEnd, TopRightHitPosition))
	{
		TopRightHitDistance = mm::Vec3::Distance(TopRightEnd, TopRightHitPosition);
	}
	else
	{
		TopRightHitDistance = 0.0f;
	}

	mm::Vec3 BottomRightStart = InOutAt - CollisionUpVector;
	mm::Vec3 BottomRightEnd = BottomRightStart + CollisionSideVectorOuter;
	mm::Vec3 BottomRightHitPosition;
	float BottomRightHitDistance;

	if (GetHitPosition(HorzCollisionQueryParams, BottomRightStart, BottomRightEnd, BottomRightHitPosition))
	{
		BottomRightHitDistance = mm::Vec3::Distance(BottomRightEnd, BottomRightHitPosition);
	}
	else
	{
		BottomRightHitDistance = 0.0f;
	}

	mm::Vec3 TopLeftStart = InOutAt + CollisionUpVector;
	mm::Vec3 TopLeftEnd = TopLeftStart - CollisionSideVectorOuter;
	mm::Vec3 TopLeftHitPosition;
	float TopLeftHitDistance;

	if (GetHitPosition(HorzCollisionQueryParams, TopLeftStart, TopLeftEnd, TopLeftHitPosition))
	{
		TopLeftHitDistance = mm::Vec3::Distance(TopLeftEnd, TopLeftHitPosition);
	}
	else
	{
		TopLeftHitDistance = 0.0f;
	}

	mm::Vec3 BottomLeftStart = InOutAt - CollisionUpVector;
	mm::Vec3 BottomLeftEnd = BottomLeftStart - CollisionSideVectorOuter;
	mm::Vec3 BottomLeftHitPosition;
	float BottomLeftHitDistance;

	if (GetHitPosition(HorzCollisionQueryParams, BottomLeftStart, BottomLeftEnd, BottomLeftHitPosition))
	{
		BottomLeftHitDistance = mm::Vec3::Distance(BottomLeftEnd, BottomLeftHitPosition);
	}
	else
	{
		BottomLeftHitDistance = 0.0f;
	}

	float RightHitDistance = mm::Math::Max(TopRightHitDistance, BottomRightHitDistance);
	float LeftHitDistance = mm::Math::Max(TopLeftHitDistance, BottomLeftHitDistance);
	mm::Vec3 CollisionForwardVector = InvLookDir * (LookDistance + Params->CollisionSize);

	if (RightHitDistance < LeftHitDistance)
	{
		mm::Vec3 AdjustVector = SideDir * (LeftHitDistance - RightHitDistance);

		InOutEye += AdjustVector;
		InOutAt += AdjustVector;
	}
	else
	{
		mm::Vec3 AdjustVector = SideDir * (RightHitDistance - LeftHitDistance);

		InOutEye -= AdjustVector;
		InOutAt -= AdjustVector;
	}

	CollisionForward[0][0] = InOutAt + CollisionUpVector - CollisionSideVectorInner;
	CollisionForward[1][0] = InOutAt + CollisionUpVector + CollisionSideVectorInner;
	CollisionForward[2][0] = InOutAt - CollisionUpVector - CollisionSideVectorInner;
	CollisionForward[3][0] = InOutAt - CollisionUpVector + CollisionSideVectorInner;
	CollisionForward[0][1] = CollisionForward[0][0] + CollisionForwardVector;
	CollisionForward[1][1] = CollisionForward[1][0] + CollisionForwardVector;
	CollisionForward[2][1] = CollisionForward[2][0] + CollisionForwardVector;
	CollisionForward[3][1] = CollisionForward[3][0] + CollisionForwardVector;

	bool bHit = false;
	float BestHitDistance = 0.0f;

	for (uint32 i = 0; i < 4; ++i)
	{
		mm::Vec3 HitPosition;

		if (GetHitPosition(HorzCollisionQueryParams, CollisionForward[i][0], CollisionForward[i][1], HitPosition))
		{
			float HitDistance = mm::Vec3::Distance(CollisionForward[i][0], HitPosition);

			if (not bHit or HitDistance < BestHitDistance)
			{
				BestHitDistance = HitDistance;
			}

			bHit = true;
		}
	}

	if (bHit)
	{
		float DistanceFactor = BestHitDistance / mm::Vec3::Distance(InOutAt, InOutEye + (mm::Vec3::Normalize(InOutEye - InOutAt) * Params->CollisionSize));

		InOutEye = InOutAt + (InvLookVector * DistanceFactor);

		CurDistance = LookDistance * DistanceFactor;
	}
}

void GfPlayerCamera::UpdateCollisionSide(mm::Vec3& InOutEye, mm::Vec3& InOutAt)
{
	mm::Vec3 InvLookDir = mm::Vec3::Normalize(InOutEye - InOutAt);
	mm::Vec3 SideDir = mm::Vec3::Normalize(mm::Vec3::Cross(InvLookDir, mm::Vec3::UnitY));
	mm::Vec3 UpDir = mm::Vec3::Normalize(mm::Vec3::Cross(SideDir, InvLookDir));

	if (CurSideDistance > 0.0f)
	{
		SideDir = -SideDir;
	}

	float SideDistance = mm::Math::Abs(CurSideDistance);

	mm::Vec3 CollisionUpVector = UpDir * CollisionUpDistance;
	mm::Vec3 CollisionSideVector = SideDir * (CollisionSideDistance + SideDistance + 0.05f);

	CollisionSide[0][0] = InOutAt + CollisionUpVector;
	CollisionSide[1][0] = InOutAt - CollisionUpVector;
	CollisionSide[0][1] = CollisionSide[0][0] + CollisionSideVector;
	CollisionSide[1][1] = CollisionSide[1][0] + CollisionSideVector;

	float BestHitDistance = 0.0f;

	for (uint32 i = 0; i < 2; ++i)
	{
		mm::Vec3 HitPosition;

		if (GetHitPosition(HorzCollisionQueryParams, CollisionSide[i][0], CollisionSide[i][1], HitPosition))
		{
			float HitDistance = mm::Vec3::Distance(CollisionSide[i][1], HitPosition);

			BestHitDistance = mm::Math::Max(BestHitDistance, HitDistance);
		}
	}

	float UnobstructedSideDistance = SideDistance - BestHitDistance;

	if (UnobstructedSideDistance > 0.0f)
	{
		InOutEye += SideDir * UnobstructedSideDistance;
		InOutAt += SideDir * UnobstructedSideDistance;
	}
}

void GfPlayerCamera::UpdateCollisionUp(const mm::Vec3& InFromAt, mm::Vec3& InOutEye, mm::Vec3& InOutAt)
{
	if (InOutAt.Y > InFromAt.Y)
	{
		mm::Vec3 Vector = InOutAt - InFromAt;
		float Distance = mm::Vec3::Length(Vector);
		mm::Vec3 QueryEnd = InFromAt + mm::Vec3::Normalize(Vector) * (Distance + CollisionUpDistance + 0.1f);
		mm::Vec3 HitPosition;

		if (GetHitPosition(VertCollisionQueryParams, InFromAt, QueryEnd, HitPosition))
		{
			float HitDistance = mm::Vec3::Distance(HitPosition, QueryEnd);

			InOutEye.Y -= HitDistance;
			InOutAt.Y -= HitDistance;
		}
	}
}

void GfPlayerCamera::UpdatePadControl(const fw::UpdateInfo& InUpdateInfo, const fw::Transform& InTransform)
{
	const GfOptionsData& OptionsData = GfDataManager::GetOptionsData();
	float ElapsedFrame = ml::TimeToFrame(InUpdateInfo.ElapsedRealTime);

	Pad.Update();

	float ARX;
	float ARY;

	if (IgnoreInputTime > 0.0f)
	{
		ARX = 0.0f;
		ARY = 0.0f;

		IgnoreInputTime -= ElapsedFrame;
	}
	else
	{
		ARX = Pad.GetARX();
		ARY = Pad.GetARY();
	}

	float ARXAbs = mm::Math::Abs(ARX);
	float ARYAbs = mm::Math::Abs(ARY);

	if (Pad.IsZoom())
	{
		if (ARXAbs < ARYAbs)
		{
			float ZoomSpeed = LevelParams[OptionsData.CameraZoomSpeed < ZoomSpeedMaxLevel ? OptionsData.CameraZoomSpeed : 0].ZoomSpeed;

			GoalDistance = mm::Math::Clamp(GoalDistance + ARY * ZoomSpeed * ElapsedFrame, Params->DistanceMin, Params->DistanceMax);

			GfDataUtil::SetCameraDistance(GoalDistance);

			ARX = 0.0f;
			ARXAbs = 0.0f;
		}

		ARY = 0.0f;
		ARYAbs = 0.0f;
	}

	if (Pad.IsHeight())
	{
		if (ARYAbs < ARXAbs)
		{
			GoalHeight = mm::Math::Clamp(GoalHeight + ARX * Params->HeightSpeed * ElapsedFrame, Params->HeightMin, 0.0f);

			GfDataUtil::SetCameraHeight(GoalHeight);

			ARY = 0.0f;
			ARYAbs = 0.0f;
		}

		ARX = 0.0f;
		ARXAbs = 0.0f;
	}

	GfPlayerCameraSide NewSide = Side;

	if (Pad.IsSideLeft())
	{
		if (NewSide > 0)
		{
			--NewSide;
		}
	}
	else if (Pad.IsSideRight())
	{
		if (NewSide < GfPlayerCameraSide_COUNT - 1)
		{
			NewSide++;
		}
	}
	else if (Pad.IsSideReset())
	{
		NewSide = GfPlayerCameraSide_Center;
	}

	if (Side != NewSide)
	{
		Side = NewSide;

		GfDataUtil::SetCameraSide(Side);

		GoalSideDistance = Params->SideDistance[Side];
	}

	if (not bManual)
	{
		if (ARXAbs > 0.0f or ARYAbs > 0.0f)
		{
			bManual = true;
			bResetting = false;

			GfDataUtil::SetCameraManualMode(true);

			if (IsTargetLock())
			{
				GfSmallComSetCameraType::Create(false);
			}
		}
		else if (not bResetting and not bTargeting)
		{
			mm::Vec3 AutoLookVector = InTransform.Position - LevelEye;

			if (not mm::Vec3::IsNearlyZero(AutoLookVector))
			{
				float AutoYaw = GetYaw(-mm::Vec3::Normalize(AutoLookVector));

				if (GoalYaw != AutoYaw)
				{
					CurYaw = AutoYaw;
					GoalYaw = AutoYaw;

					GfDataUtil::SetCameraYaw(GoalYaw);
				}
			}
		}
	}

	if (not bResetting)
	{
		if (Pad.IsAllReset())
		{
			bManual = false;
			bResetting = true;
			IgnoreInputTime = 5.0f;

			GfDataUtil::SetCameraManualMode(false);

			GoalYaw = GetYaw(mm::Quat::Rotate(InTransform.Rotation, -mm::Vec3::UnitZ));
			PitchOffset = GetPitch(mm::Vec3(0.0f, Params->LookHeight - Params->CameraHeight, Params->DistanceDefault));
			GoalPitch = 0.0f;

			GfDataUtil::SetCameraYaw(GoalYaw);
			GfDataUtil::SetCameraPitch(GoalPitch);

			Side = GfPlayerCameraSide_Center;

			GfDataUtil::SetCameraSide(Side);

			GoalSideDistance = Params->SideDistance[Side];
			CurSideDistance = GoalSideDistance;
			GoalDistance = Params->DistanceDefault;
			GoalHeight = -0.5f;

			GfDataUtil::SetCameraDistance(GoalDistance);
			GfDataUtil::SetCameraHeight(GoalHeight);

			if (IsTargetLock())
			{
				GfSmallComSetCameraType::Create(true);
			}
		}
		else if (Pad.IsReset())
		{
			bManual = false;
			bResetting = true;
			IgnoreInputTime = 5.0f;

			GfDataUtil::SetCameraManualMode(false);

			GoalYaw = GetYaw(mm::Quat::Rotate(InTransform.Rotation, -mm::Vec3::UnitZ));
			PitchOffset = GetPitch(mm::Vec3(0.0f, Params->LookHeight - Params->CameraHeight, Params->DistanceDefault));
			GoalPitch = 0.0f;

			GfDataUtil::SetCameraYaw(GoalYaw);
			GfDataUtil::SetCameraPitch(GoalPitch);

			if (IsTargetLock())
			{
				GfSmallComSetCameraType::Create(true);
			}
		}
		else if (bManual)
		{
			if (OptionsData.CameraInvertLeftRight)
			{
				ARX = -ARX;
			}

			if (OptionsData.CameraInvertUpDown)
			{
				ARY = -ARY;
			}

			constexpr float BaseRotation = mm::Math::DegToRad(270.0f);
			constexpr float ControlRotation = mm::Math::DegToRad(90.0f);
			float YawChange = (mm::Math::Sin(BaseRotation + (ARXAbs * ControlRotation)) + 1.0);
			float PitchChange = (mm::Math::Sin(BaseRotation + (ARYAbs * ControlRotation)) + 1.0);

			if (ARX < 0.0f)
			{
				YawChange = -YawChange;
			}

			if (ARY < 0.0f)
			{
				PitchChange = -PitchChange;
			}

			YawChange *= LevelParams[OptionsData.CameraTurnSpeed < RotationSpeedMaxLevel ? OptionsData.CameraTurnSpeed : 0].YawRotationSpeed * ElapsedFrame;
			PitchChange *= LevelParams[OptionsData.CameraTurnSpeed < RotationSpeedMaxLevel ? OptionsData.CameraTurnSpeed : 0].PitchRotationSpeed * ElapsedFrame;

			GoalYaw = mm::Math::NormalizeRotation(CurYaw + YawChange);
			CurYaw = GoalYaw;
			GoalPitch = ClampPitch(CurPitch + PitchChange);
			CurPitch = GoalPitch;

			if (YawChange != 0.0f)
			{
				GfDataUtil::SetCameraYaw(GoalYaw);
			}

			if (PitchChange != 0.0f)
			{
				GfDataUtil::SetCameraPitch(GoalPitch);
			}
		}
	}
}

void GfPlayerCamera::UpdateTarget(const fw::Transform& InTransform, bool bInForce)
{
	bTargeting = false;

	if (bManual and not bInForce)
	{
		return;
	}

	if (not IsTargetLock())
	{
		return;
	}

	GfObj* TargetObj = GfObjUtil::GetObj(TargetObjHandle);

	if (not TargetObj)
	{
		return;
	}

	GfObjAcc TargetObjAcc(TargetObj);

	if (TargetObjAcc.GetType() != GfObjType_Enemy)
	{
		return;
	}

	float DistanceLookHeight = Params->HeightMax * mm::Math::Alpha(CurDistance, Params->DistanceMin, Params->DistanceMax);
	float LookHeight = CurHeight + Params->LookHeight + DistanceLookHeight;
	mm::Vec3 TargetPos = TargetObjAcc.GetWorldTransform().Position;

	if (Params->LookBone)
	{
		TargetPos = GfCameraUtil::GetLookBonePosition(TargetObjHandle);
	}
	else
	{
		TargetPos.Y += mm::Math::Min(LookHeight, 2.0f);
	}

	mm::Vec3 Direction = (TargetPos - InTransform.Position) - mm::Vec3(0.0f, LookHeight, 0.0f);

	GoalYaw = GetYaw(-Direction);
	GoalPitch = ClampPitch(GetPitch(Direction));

	mm::Vec2 ScreenPos;

	if (SceneObj->Project(ScreenPos, TargetPos))
	{
		float ScreenWidth = SceneObj->GetRenderInfo().ScreenWidth;
		float ScreenHeight = SceneObj->GetRenderInfo().ScreenHeight;
		float ScreenHalfWidth = ScreenWidth * 0.5f;
		float ScreenHalfHeight = ScreenHeight * 0.5f;
		float RangeHalfWidth = Params->TargetRangeWidth * 0.5f;
		float RangeHalfHeight = Params->TargetRangeHeight * 0.5f;
		float RangeOffsetY = Params->TargetRangeOffsetY;

		mm::Vec2 RangeScale = mm::Vec2(ScreenWidth, ScreenHeight) / mm::Vec2(1280.0f, 720.0f);

		RangeHalfWidth *= RangeScale.X;
		RangeHalfHeight *= RangeScale.Y;
		RangeOffsetY *= RangeScale.Y;

		float ReviseDistance = 0.0f;
		float ReviseRange = 0.0f;
		float ScreenBandLeft = ScreenHalfWidth - RangeHalfWidth;
		float ScreenBandRight = ScreenHalfWidth + RangeHalfWidth;
		float ScreenBandBottom = ScreenHalfHeight - RangeHalfHeight + RangeOffsetY;
		float ScreenBandTop = ScreenHalfHeight + RangeHalfHeight + RangeOffsetY;

		if (ScreenPos.X < ScreenBandLeft)
		{
			ReviseDistance = ScreenBandLeft - ScreenPos.X;
			ReviseRange = RangeHalfWidth;
		}
		else if (ScreenPos.X > ScreenBandRight)
		{
			ReviseDistance = ScreenPos.X - ScreenBandRight;
			ReviseRange = RangeHalfWidth;
		}
		else if (ScreenPos.Y < ScreenBandBottom)
		{
			ReviseDistance = ScreenBandBottom - ScreenPos.Y;
			ReviseRange = RangeHalfHeight;
		}
		else if (ScreenPos.Y > ScreenBandTop)
		{
			ReviseDistance = ScreenPos.Y - ScreenBandTop;
			ReviseRange = RangeHalfHeight;
		}

		if (ReviseDistance != 0.0f)
		{
			float Revise = ReviseDistance / ReviseRange;
			const GfOptionsData& OptionsData = GfDataManager::GetOptionsData();

			RotateReviseTargeting = Revise * LevelParams[OptionsData.AutoCameraResponseSpeed < ReviseAutoMaxLevel ? OptionsData.AutoCameraResponseSpeed : 0].RotateReviseAuto;
		}
		else
		{
			RotateReviseTargeting = 0.0f;
		}
	}
	else
	{
		RotateReviseTargeting = Params->RotateReviseReset;
	}

	bTargeting = true;
}

void GfPlayerCamera::UpdateSlope()
{
	bSlope = false;

	if (bManual)
	{
		return;
	}

	float NewPitch = 0.0f;

	if (GfDataManager::GetOptionsData().CameraGradientCorrection)
	{
		GfPlayerCameraTarget* CameraTarget = GfPlayerCameraTarget::GetPtr();

		if (CameraTarget->bGround and (GoalAt.Y - CameraTarget->GroundHeight) <= 4.0f)
		{
			float GroundAngle = mm::Vec3::Angle(CameraTarget->GroundNormal, mm::Vec3::UnitY);
			float GroundAngleAbs = mm::Math::Abs(GroundAngle);

			if (GroundAngleAbs > 0.0f and GroundAngleAbs < MM_PI)
			{
				mm::Vec2 EyeVec2D = mm::Vec2::Normalize(mm::Vec2(At - Eye));
				mm::Vec2 SideVec2D = mm::Vec2::Normalize(mm::Vec2(mm::Vec3::Cross(mm::Vec3::UnitY, CameraTarget->GroundNormal)));
				float EyeAngle = mm::Vec2::Angle(EyeVec2D, SideVec2D);
				float EyeAngleAbs = mm::Math::Abs(EyeAngle);

				if (EyeAngleAbs > 0.0f and EyeAngleAbs < MM_PI)
				{
					if (EyeAngle > MM_HALF_PI)
					{
						NewPitch = GroundAngle * (1.0f - ((EyeAngle - MM_HALF_PI) / MM_HALF_PI));
					}
					else
					{
						NewPitch = GroundAngle * (EyeAngle / MM_HALF_PI);
					}

					if (mm::Vec2::Cross(EyeVec2D, SideVec2D) < 0.0f)
					{
						NewPitch = -NewPitch;
					}

					bSlope = true;
				}
			}
		}
	}

	if (GoalPitch != NewPitch)
	{
		GoalPitch = ClampPitch(NewPitch);

		GfDataUtil::SetCameraPitch(GoalPitch);
	}
}

void GfPlayerCamera::Reset()
{
	GfPlayerCameraTarget* CameraTarget = GfPlayerCameraTarget::GetPtr();

	if (not CameraTarget)
	{
		return;
	}

	GoalYaw = GetYaw(mm::Quat::Rotate(CameraTarget->Transform.Rotation, -mm::Vec3::UnitZ));
	CurYaw = GoalYaw;
	PitchOffset = GetPitch(mm::Vec3(0.0f, Params->LookHeight - Params->CameraHeight, Params->DistanceDefault));
	CurDistance = GoalDistance;
	CurHeight = GoalHeight;
	GoalAt = CameraTarget->Transform.Position;
	CurAt = GoalAt;
	bManual = false;
	bTrackingBlend = false;
	bResetting = false;
	bTargeting = false;
	LevelEye = GoalAt + mm::Quat::Rotate(mm::Quat::Yaw(CurYaw), mm::Vec3::UnitZ * CurDistance);

	GfDataUtil::SetCameraYaw(GoalYaw);
	GfDataUtil::SetCameraPitch(GoalPitch);
}

void GfPlayerCamera::ResetLoad()
{
	GfPlayerCameraTarget* CameraTarget = GfPlayerCameraTarget::GetPtr();

	if (not CameraTarget)
	{
		return;
	}

	GoalYaw = GfDataUtil::GetCameraYaw();
	CurYaw = GoalYaw;
	PitchOffset = GetPitch(mm::Vec3(0.0f, Params->LookHeight - Params->CameraHeight, Params->DistanceDefault));
	GoalPitch = GfDataUtil::GetCameraPitch();
	CurPitch = GoalPitch;
	GoalDistance = GfDataUtil::GetCameraDistance();
	CurDistance = GoalDistance;
	GoalHeight = GfDataUtil::GetCameraHeight();
	CurHeight = GoalHeight;
	Side = GfPlayerCameraSide(GfDataUtil::GetCameraSide());
	GoalSideDistance = Params->SideDistance[Side];
	CurSideDistance = GoalSideDistance;
	GoalAt = CameraTarget->Transform.Position;
	CurAt = GoalAt;
	bManual = GfDataUtil::IsCameraManualMode();
	bTrackingBlend = false;
	bResetting = false;
	bTargeting = false;
	LevelEye = GoalAt + mm::Quat::Rotate(mm::Quat::Yaw(CurYaw), mm::Vec3::UnitZ * CurDistance);
}

void GfPlayerCamera::ResetClimb()
{
	GfPlayerCameraTarget* CameraTarget = GfPlayerCameraTarget::GetPtr();

	if (not CameraTarget)
	{
		return;
	}

	GoalYaw = GetYaw(CameraTarget->WallNormal);
	CurYaw = GoalYaw;
	PitchOffset = GetPitch(mm::Vec3(0.0f, Params->LookHeight - Params->CameraHeight, Params->DistanceDefault));
	GoalPitch = 0.0f;
	CurPitch = GoalPitch;
	CurDistance = GoalDistance;
	CurHeight = GoalHeight;
	GoalAt = CameraTarget->Transform.Position;
	CurAt = GoalAt;
	bTrackingBlend = false;
	bResetting = false;
	bTargeting = false;
	LevelEye = GoalAt + mm::Quat::Rotate(mm::Quat::Yaw(CurYaw), mm::Vec3::UnitZ * CurDistance);

	GfDataUtil::SetCameraYaw(GoalYaw);
	GfDataUtil::SetCameraPitch(GoalPitch);
}

void GfPlayerCamera::ResetClimb(float InDuration)
{
	bResetClimb = true;
	ResetClimbTime = InDuration;
}

void GfPlayerCamera::ResetBattleWarp()
{
	GfPlayerCameraTarget* CameraTarget = GfPlayerCameraTarget::GetPtr();

	if (not CameraTarget)
	{
		return;
	}

	CurAt = CameraTarget->Transform.Position;
	GoalAt = CameraTarget->Transform.Position;
}

void GfPlayerCamera::SetTarget(GfObjHandle InObjHandle)
{
	if (InObjHandle)
	{
		if (GfObjAcc(InObjHandle).GetType() != GfObjType_Enemy)
		{
			return;
		}
	}

	if (TargetObjHandle != InObjHandle)
	{
		if (not InObjHandle)
		{
			if (not GfPlayerCameraTarget::GetPtr())
			{
				return;
			}
		}
		else
		{
			bTrackingBlend = true;
		}

		TargetObjHandle = InObjHandle;
	}
}

bool GfPlayerCamera::GetHitPosition(const fw::ColiQueryParams& InQueryParams, const mm::Vec3& InQueryStart, const mm::Vec3& InQueryEnd, mm::Vec3& OutHitPosition)
{
	OutHitPosition = mm::Vec3::Zero;

	CollisionQueryResult = fw::ColiQueryResult();

	if (fw::ColiQuery::TestLineChar(CollisionQueryResult, InQueryStart, InQueryEnd, InQueryParams))
	{
		if (mm::Vec3::Dot(mm::Vec3::Normalize(InQueryEnd - InQueryStart), CollisionQueryResult.Hits[0].Normal) < 0.0f)
		{
			OutHitPosition = CollisionQueryResult.Hits[0].Position;

			return true;
		}
	}

	return false;
}

float GfPlayerCamera::GetYaw(const mm::Vec3& InDirection, const mm::Vec3& InForward) const
{
	mm::Vec2 Direction2D = mm::Vec2(InDirection);
	mm::Vec2 Forward2D = mm::Vec2(InForward);

	if (mm::Vec2::IsNearlyZero(Direction2D) or mm::Vec2::IsNearlyZero(Forward2D))
	{
		return GoalYaw;
	}

	Direction2D = mm::Vec2::Normalize(Direction2D);
	Forward2D = mm::Vec2::Normalize(Forward2D);

	float Yaw = mm::Vec2::Angle(Direction2D, Forward2D);

	if (mm::Vec2::Cross(Forward2D, Direction2D) >= 0.0f)
	{
		return Yaw;
	}
	else
	{
		return MM_PI2 - Yaw;
	}
}

float GfPlayerCamera::GetPitch(const mm::Vec3& InDirection, const mm::Vec3& InForward) const
{
	mm::Vec3 Direction = InDirection;
	mm::Vec3 Forward = InForward;

	if (mm::Vec3::IsNearlyZero(Direction) or mm::Vec3::IsNearlyZero(Forward))
	{
		return GoalPitch;
	}

	float Yaw = GetYaw(InDirection, InForward);

	Direction = mm::Vec3::Normalize(mm::Quat::Rotate(mm::Quat::NormalAngle(mm::Vec3::UnitY, -Yaw), Direction));
	Forward = mm::Vec3::Normalize(Forward);

	float Pitch = mm::Vec3::Angle(Direction, Forward);

	if (mm::Vec3::Cross(Forward, Direction).X >= 0.0f)
	{
		return Pitch;
	}
	else
	{
		return -Pitch;
	}
}

float GfPlayerCamera::ClampPitch(float InPitch) const
{
	return mm::Math::Clamp(InPitch, -mm::Math::DegToRad(Params->PitchLimitLower) - PitchOffset, mm::Math::DegToRad(Params->PitchLimitUpper) - PitchOffset);
}

float GfPlayerCamera::GetRotateRevise() const
{
	if (bManual)
	{
		return Params->RotateReviseManual;
	}
	else if (bResetting)
	{
		const GfOptionsData& OptionsData = GfDataManager::GetOptionsData();

		return LevelParams[OptionsData.CameraResetResponseSpeed < ReviseResetMaxLevel ? OptionsData.CameraResetResponseSpeed : 0].RotateReviseReset;
	}
	else if (bTargeting)
	{
		return mm::Math::Min(RotateReviseTargeting, 0.1f);
	}
	else
	{
		const GfOptionsData& OptionsData = GfDataManager::GetOptionsData();

		return LevelParams[OptionsData.AutoCameraResponseSpeed < ReviseAutoMaxLevel ? OptionsData.AutoCameraResponseSpeed : 0].RotateReviseAuto;
	}
}

float GfPlayerCamera::GetYaw() const
{
	return GoalYaw;
}

float GfPlayerCamera::GetPitch() const
{
	return GoalPitch;
}

float GfPlayerCamera::GetDistance() const
{
	return GoalDistance;
}

float GfPlayerCamera::GetHeight() const
{
	return GoalHeight;
}

uint8 GfPlayerCamera::GetSide() const
{
	return Side;
}

bool GfPlayerCamera::IsManual() const
{
	return bManual;
}

bool GfPlayerCamera::IsTargetLock() const
{
	return TargetObjHandle and ControlType == GfPlayerCameraControlType_Battle;
}

bool GfPlayerCamera::IsResetClimb() const
{
	float ClimbYaw = GetYaw(GfPlayerCameraTarget::GetPtr()->WallNormal);
	float YawDiff = mm::Math::Abs(ClimbYaw - mm::Math::NormalizeRotation(CurYaw));

	return YawDiff > mm::Math::DegToRad(85.0f) and YawDiff < mm::Math::DegToRad(275.0f);
}

const GfPlayerCameraParams* GfPlayerCamera::GetParams() const
{
	return Params;
}
