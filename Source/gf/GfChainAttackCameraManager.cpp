#include "GfChainAttackCameraManager.h"

#include "GfBdat_BTL_ChainAttackCam.h"
#include "GfCameraUtil.h"
#include "GfChainAttackCamera.h"
#include "GfDataObjAcc.h"
#include "GfObjAcc.h"
#include "GfSaveData.h"

#include "bdat/Sheet.h"

void GfChainAttackCameraManager::Setup(GfObjHandle InObjHandle, GfObjHandle InTargetObjHandle)
{
	if (not InObjHandle)
	{
		return;
	}

	This.TargetObjHandle = InTargetObjHandle;

	GfObjAcc ObjAcc(InObjHandle);
	GfDataObjAcc TargetDataAcc(InTargetObjHandle);

	if (const GfEnemyData* EnemyData = TargetDataAcc.GetEnemyData())
	{
		mm::Bit::Set(This.TargetSizeBitmap, EnemyData->Size);
	}
	else
	{
		This.TargetSizeBitmap = UINT32_MAX;
	}

	GfChainAttackCameraParams DriverParams = GetParams(Lottery(0));

	const fw::Transform& Transform = ObjAcc.GetWorldTransform();
	mm::Vec3 LookPos = GfCameraUtil::GetLookBonePosition(InObjHandle);
	mm::Vec3 TargetLookPos = GfCameraUtil::GetLookBonePosition(InTargetObjHandle);

	UpdateParams(DriverParams, Transform, LookPos, TargetLookPos);

	if (not mm::Vec3::IsNearlyEqual(LookPos, DriverParams.StartAt))
	{
		GfCameraUtil::UpdateCollision(This.CollisionQueryParams, DriverParams.StartAt, LookPos, 45.0f, 0.4f);
	}

	if (not mm::Vec3::IsNearlyEqual(LookPos, DriverParams.EndAt))
	{
		GfCameraUtil::UpdateCollision(This.CollisionQueryParams, DriverParams.EndAt, LookPos, 45.0f, 0.4f);
	}

	if (not mm::Vec3::IsNearlyEqual(LookPos, DriverParams.StartEye))
	{
		GfCameraUtil::UpdateCollision(This.CollisionQueryParams, DriverParams.StartEye, LookPos, 45.0f, 0.4f);
	}

	if (not mm::Vec3::IsNearlyEqual(LookPos, DriverParams.EndEye))
	{
		GfCameraUtil::UpdateCollision(This.CollisionQueryParams, DriverParams.EndEye, LookPos, 45.0f, 0.4f);
	}

	if (not This.Camera)
	{
		This.Camera <<= GfChainAttackCamera::Create();
	}

	if (not This.Camera->IsEnabled())
	{
		This.Camera->Push(0);
	}

	SetParams(DriverParams);
}

void GfChainAttackCameraManager::Change(GfObjHandle InObjHandle)
{
	GfObjAcc ObjAcc(InObjHandle);
	GfChainAttackCameraParams Params = GetParams(Lottery(0));
	GfChainAttackCameraParams TargetParams = GetParams(Lottery(1));

	const fw::Transform& Transform = ObjAcc.GetWorldTransform();
	mm::Vec3 DriverLookPos = GfCameraUtil::GetLookBonePosition(InObjHandle);
	mm::Vec3 TargetLookPos = GfCameraUtil::GetLookBonePosition(This.TargetObjHandle);

	UpdateParams(Params, Transform, DriverLookPos, TargetLookPos);
	UpdateParams(TargetParams, Transform, DriverLookPos, TargetLookPos);

	TargetParams.StartEye = Params.StartEye;
	TargetParams.StartAt = Params.StartAt;

	if (not mm::Vec3::IsNearlyEqual(DriverLookPos, TargetParams.StartAt))
	{
		GfCameraUtil::UpdateCollision(This.CollisionQueryParams, TargetParams.StartAt, DriverLookPos, 45.0f, 0.4f);
	}

	if (not mm::Vec3::IsNearlyEqual(DriverLookPos, TargetParams.EndAt))
	{
		GfCameraUtil::UpdateCollision(This.CollisionQueryParams, TargetParams.EndAt, DriverLookPos, 45.0f, 0.4f);
	}

	if (not mm::Vec3::IsNearlyEqual(DriverLookPos, TargetParams.StartEye))
	{
		GfCameraUtil::UpdateCollision(This.CollisionQueryParams, TargetParams.StartEye, DriverLookPos, 45.0f, 0.4f);
	}

	if (not mm::Vec3::IsNearlyEqual(DriverLookPos, TargetParams.EndEye))
	{
		GfCameraUtil::UpdateCollision(This.CollisionQueryParams, TargetParams.EndEye, DriverLookPos, 45.0f, 0.4f);
	}

	SetParams(TargetParams);
}

void GfChainAttackCameraManager::End()
{
	if (This.Camera)
	{
		if (This.Camera->IsEnabled())
		{
			This.Camera->Pop(0);
		}

		mm::SafeRelease(This.Camera);
	}
}

uint32 GfChainAttackCameraManager::Lottery(uint32 InType)
{
	mm::InlineVector<uint32, 64> CameraIds;

	for (uint32 IterCameraId : BTL_ChainAttackCam)
	{
		if (This.TargetSizeBitmap & BTL_ChainAttackCam_EnSize(IterCameraId)
			and BTL_ChainAttackCam_CamType(IterCameraId) == InType)
		{
			CameraIds.Add(IterCameraId);
		}
	}

	if (CameraIds.IsEmpty())
	{
		for (uint32 IterCameraId : BTL_ChainAttackCam)
		{
			if (BTL_ChainAttackCam_CamType(IterCameraId) == InType)
			{
				CameraIds.Add(IterCameraId);
			}
		}
	}

	return CameraIds.Rand();
}

GfChainAttackCameraParams GfChainAttackCameraManager::GetParams(uint32 InId)
{
	GfChainAttackCameraParams Params;

	Params.SpeedType = (GfChainAttackCameraSpeedType)BTL_ChainAttackCam_SpeedType(InId);
	Params.Speed = BTL_ChainAttackCam_SpeedNum(InId);
	Params.MoveType = (GfChainAttackCameraMoveType)BTL_ChainAttackCam_MoveType(InId);
	Params.StartLookType = (GfChainAttackCameraLookType)BTL_ChainAttackCam_S_LookPosType(InId);
	Params.StartEye.X = BTL_ChainAttackCam_S_PosX(InId) / 100.0f;
	Params.StartEye.Y = BTL_ChainAttackCam_S_PosY(InId) / 100.0f;
	Params.StartEye.Z = BTL_ChainAttackCam_S_PosZ(InId) / 100.0f;
	Params.StartAt.X = BTL_ChainAttackCam_S_LookX(InId) / 100.0f;
	Params.StartAt.Y = BTL_ChainAttackCam_S_LookY(InId) / 100.0f;
	Params.StartAt.Z = BTL_ChainAttackCam_S_LookZ(InId) / 100.0f;
	Params.EndLookType = (GfChainAttackCameraLookType)BTL_ChainAttackCam_E_LookPosType(InId);
	Params.EndEye.X = BTL_ChainAttackCam_E_PosX(InId) / 100.0f;
	Params.EndEye.Y = BTL_ChainAttackCam_E_PosY(InId) / 100.0f;
	Params.EndEye.Z = BTL_ChainAttackCam_E_PosZ(InId) / 100.0f;
	Params.EndAt.X = BTL_ChainAttackCam_E_LookX(InId) / 100.0f;
	Params.EndAt.Y = BTL_ChainAttackCam_E_LookY(InId) / 100.0f;
	Params.EndAt.Z = BTL_ChainAttackCam_E_LookZ(InId) / 100.0f;

	return Params;
}

void GfChainAttackCameraManager::UpdateParams(GfChainAttackCameraParams& InOutParams, const fw::Transform& InTransform, const mm::Vec3& InLookPos, const mm::Vec3& InTargetLookPos)
{
	InOutParams.StartEye = mm::Quat::Rotate(InTransform.Rotation, InOutParams.StartEye);
	InOutParams.StartAt = mm::Quat::Rotate(InTransform.Rotation, InOutParams.StartAt);
	InOutParams.EndEye = mm::Quat::Rotate(InTransform.Rotation, InOutParams.EndEye);
	InOutParams.EndAt = mm::Quat::Rotate(InTransform.Rotation, InOutParams.EndAt);

	InOutParams.StartEye += InLookPos;

	if (InOutParams.StartLookType == GfChainAttackCameraLookType_Self)
	{
		InOutParams.StartAt += InLookPos;
	}
	else
	{
		InOutParams.StartAt += InTargetLookPos;
	}

	InOutParams.EndEye += InLookPos;

	if (InOutParams.EndLookType == GfChainAttackCameraLookType_Self)
	{
		InOutParams.EndAt += InLookPos;
	}
	else
	{
		InOutParams.EndAt += InTargetLookPos;
	}
}

void GfChainAttackCameraManager::SetParams(const GfChainAttackCameraParams& InParams)
{
	if (not This.Camera->IsEnabled())
	{
		return;
	}

	if (InParams.SpeedType == GfChainAttackCameraSpeedType_Rate)
	{
		This.Camera->SetPlayTimeRate(InParams.Speed * 0.0001f);
	}
	else
	{
		This.Camera->SetPlayTimeDuration(InParams.Speed);
	}

	This.Camera->SetMoveType(InParams.MoveType);
	This.Camera->SetPoint(InParams.StartEye, InParams.StartAt, InParams.EndEye, InParams.EndAt);
}

GfChainAttackCameraManager::GfChainAttackCameraManager()
{
	CollisionQueryParams.Flags = fw::ColiQueryFlag_Grand | fw::ColiQueryFlag_GrandChar;
	CollisionQueryParams.Type = fw::ColiQueryType_ResultOne;
	CollisionQueryParams.MaterialFlags = ~fw::ColiMaterialFlag_Obstacle;
}

GfChainAttackCameraManager::~GfChainAttackCameraManager()
{
}
