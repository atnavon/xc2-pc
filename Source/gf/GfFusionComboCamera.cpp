#include "GfFusionComboCamera.h"

#include "GfBdat_RSC_En.h"
#include "GfCameraUtil.h"
#include "GfDataObjAcc.h"
#include "GfManager.h"
#include "GfObjAcc.h"
#include "GfObjCommon.h"
#include "GfObjSetup.h"
#include "GfObjSetupEnemy.h"
#include "GfObjUtil.h"
#include "GfSaveData.h"

#include "fw/ParamList.h"
#include "fw/Transform.h"

GfFusionComboCamera* GfFusionComboCamera::Create(GfObjHandle InTargetObjHandle)
{
	const GfFusionComboCameraParams* Params = GfManager::GetParamList(GfParamList_Camera)->GetParam<GfFusionComboCameraParams>(GfParamCamera_FusionCombo);

	return mm::New<GfFusionComboCamera>(MM_TAG_ALLOC(fw::Mem_Proc), InTargetObjHandle, InTargetObjHandle, GfFusionComboCameraMode_Around, Params);
}

GfFusionComboCamera* GfFusionComboCamera::Create(GfObjHandle InObjHandle, GfObjHandle InTargetObjHandle)
{
	const GfFusionComboCameraParams* Params = GfManager::GetParamList(GfParamList_Camera)->GetParam<GfFusionComboCameraParams>(GfParamCamera_FusionCombo);

	return mm::New<GfFusionComboCamera>(MM_TAG_ALLOC(fw::Mem_Proc), InObjHandle, InTargetObjHandle, GfFusionComboCameraMode_Zoom, Params);
}

GfFusionComboCamera::GfFusionComboCamera(GfObjHandle InObjHandle, GfObjHandle InTargetObjHandle, GfFusionComboCameraMode InMode, const GfFusionComboCameraParams* InParams)
	: fw::Camera(fw::Mem_Proc)
{
	CollisionQueryParams.Flags = fw::ColiQueryFlag_Grand | fw::ColiQueryFlag_GrandChar;
	CollisionQueryParams.Type = fw::ColiQueryType_ResultOne;
	CollisionQueryParams.MaterialFlags = ~fw::ColiMaterialFlag_Obstacle;
	Params = InParams;
	Mode = InMode;
	bCollision = InParams->Flags & GfFusionComboCameraFlag_CollisionEnable;
	bSpeed = InParams->Flags & GfFusionComboCameraFlag_SpeedEnable;

	if (Mode == GfFusionComboCameraMode_Zoom)
	{
		GfObjAcc ObjAcc(InObjHandle);

		if (not InTargetObjHandle)
		{
			InTargetObjHandle = ObjAcc.GetTarget();
		}

		GfObjAcc TargetObjAcc(InTargetObjHandle);

		if (ObjAcc and TargetObjAcc)
		{
			CurAt = GfCameraUtil::GetLookBonePosition(InTargetObjHandle);

			const fw::Transform& Transform = ObjAcc.GetWorldTransform();
			float ZoomAddHeight = Params->ZoomAddHeight * mm::ThreadRand::Float(-1.0f, 1.0f);
			float ZoomAddWidth = Params->ZoomAddWidth * mm::ThreadRand::Float(-1.0f, 1.0f);
			float ZoomHeight = Params->ZoomBaseHeight + ZoomAddHeight;
			float ZoomWidth;

			if (ZoomAddWidth >= 0.0f)
			{
				ZoomWidth = Params->ZoomBaseWidth + ZoomAddWidth;
			}
			else
			{
				ZoomWidth = -Params->ZoomBaseWidth + ZoomAddWidth;
			}

			mm::Vec3 ZoomEye = Transform.Position;

			ZoomEye.Y += ZoomHeight;

			mm::Quat ZoomWidthRot = mm::Quat::AxisAngle(mm::Vec3::UnitY, mm::Math::DegToRad(90.0f));
			mm::Vec3 ZoomDir = mm::Vec3::VecXZ(mm::Vec3::Normalize(CurAt - ZoomEye));

			ZoomEye += mm::Quat::Rotate(ZoomWidthRot, ZoomDir * ZoomWidth);

			if (Params->ZoomMode)
			{
				float LookDistance;
				mm::Vec3 LookDir = mm::Vec3::Normalize(ZoomEye - CurAt, LookDistance);
				float StartDistance = Params->ZoomStartDistance + LookDistance;
				float EndDistance = Params->ZoomEndDistance + LookDistance;

				if (TargetObjAcc.GetType() == GfObjType_Enemy)
				{
					GfDataObjAcc TargetDataAcc(InTargetObjHandle);

					if (const GfEnemyData* EnemyData = TargetDataAcc.GetEnemyData())
					{
						float Radius = RSC_En_EnRadius2(EnemyData->ResourceId);

						if (GfObjSetupEnemy* ObjSetup = GfObjUtil::GetSetupEnemy(InTargetObjHandle))
						{
							Radius *= ObjSetup->Scale.X;
						}

						if (EndDistance < Radius)
						{
							StartDistance += Radius - EndDistance;
							EndDistance += Radius - EndDistance;
						}
					}
				}

				EyeStart = CurAt + (LookDir * StartDistance);
				EyeEnd = CurAt + (LookDir * EndDistance);
			}
			else
			{
				float LookDistance;
				mm::Vec3 LookDir = mm::Vec3::Normalize(CurAt - ZoomEye, LookDistance);
				float StartDistance = Params->ZoomStartDistance;
				float EndDistance = Params->ZoomEndDistance;

				if (TargetObjAcc.GetType() == GfObjType_Enemy)
				{
					GfDataObjAcc TargetDataAcc(InTargetObjHandle);

					if (const GfEnemyData* EnemyData = TargetDataAcc.GetEnemyData())
					{
						float Radius = RSC_En_EnRadius2(EnemyData->ResourceId);

						if (GfObjSetupEnemy* ObjSetup = GfObjUtil::GetSetupEnemy(InObjHandle))
						{
							Radius *= ObjSetup->Scale.X;
						}

						EndDistance *= (LookDistance - (Radius - 2.0f)) * 0.1f;
					}
				}

				EyeStart = ZoomEye - (LookDir * StartDistance);
				EyeEnd = ZoomEye - (LookDir * EndDistance);
			}

			if (bCollision)
			{
				GfCameraUtil::UpdateCollision(CollisionQueryParams, EyeStart, CurAt, Fov, NearClip);
				GfCameraUtil::UpdateCollision(CollisionQueryParams, EyeEnd, CurAt, Fov, NearClip);
			}

			DurationFrame = Params->ZoomFrame;
		}
	}
	else if (Mode == GfFusionComboCameraMode_Around)
	{
		GfObjAcc ObjAcc(InObjHandle);

		if (ObjAcc)
		{
			CurAt = GfCameraUtil::GetLookBonePosition(InObjHandle);

			const fw::Transform& Transform = ObjAcc.GetWorldTransform();
			float Yaw = GetYaw(mm::Quat::Rotate(Transform.Rotation, -mm::Vec3::UnitZ));
			float YawRand = mm::Math::DegToRad(Params->AroundAddYaw) * mm::ThreadRand::Float(-1.0f, 1.0f);
			float PitchRand = mm::Math::DegToRad(Params->AroundAddPitch) * mm::ThreadRand::Float(-1.0f, 1.0f);
			mm::Quat LookRot = mm::Quat::YawPitchRoll(mm::Vec3(PitchRand, Yaw + YawRand, 0.0f));
			mm::Vec3 LookDir = mm::Quat::Rotate(LookRot, -mm::Vec3::UnitZ);

			if (not mm::Vec3::IsNearlyZero(LookDir))
			{
				mm::Vec3 Side = mm::Vec3::Cross(LookDir, mm::Vec3::UnitY);

				AroundAxis = mm::Vec3::Normalize(mm::Vec3::Cross(LookDir, mm::Vec3::Normalize(Side)));
			}
			else
			{
				AroundAxis = mm::Vec3::UnitY;
			}

			if (mm::ThreadRand::Bool())
			{
				AroundAxis = -AroundAxis;
			}

			float StartDistance = Params->AroundStartDistance;
			float EndDistance = Params->AroundEndDistance;

			if (ObjAcc.GetType() == GfObjType_Enemy)
			{
				GfDataObjAcc DataAcc(InObjHandle);

				if (const GfEnemyData* EnemyData = DataAcc.GetEnemyData())
				{
					float Radius = RSC_En_EnRadius2(EnemyData->ResourceId);
					float Scale = 1.0f;

					if (GfObjSetupEnemy* ObjSetup = GfObjUtil::GetSetupEnemy(InObjHandle))
					{
						Scale = ObjSetup->Scale.X;
					}

					if (Params->AroundMode)
					{
						StartDistance = (StartDistance + Radius) * Scale;
						EndDistance = (EndDistance + Radius) * Scale;
					}
					else
					{
						StartDistance = StartDistance + (Radius * Scale);
						EndDistance = EndDistance + (Radius * Scale);
					}
				}
			}
			else if (ObjAcc.GetType() == GfObjType_Driver)
			{
				StartDistance = StartDistance + 0.5f;
				EndDistance = EndDistance + 0.5f;
			}

			EyeStart = CurAt + (LookDir * StartDistance);
			EyeEnd = CurAt + (LookDir * EndDistance);
			DurationFrame = Params->AroundFrame;
			AroundAngle = mm::Math::DegToRad(Params->AroundRotate);
		}
	}
}

GfFusionComboCamera::~GfFusionComboCamera()
{
}

void GfFusionComboCamera::Update(const fw::UpdateInfo& InUpdateInfo)
{
	if (DurationFrame <= 0.0f)
	{
		return;
	}

	float Alpha = ElapsedFrame / DurationFrame;

	if (Alpha < 1.0f)
	{
		ElapsedFrame += (InUpdateInfo.ElapsedRealTime * ml::FRAME_RATE);
	}
	else
	{
		Alpha = 1.0f;
	}

	CurEye = mm::Vec3::Lerp(EyeStart, EyeEnd, Alpha);

	if (Mode == GfFusionComboCameraMode_Around)
	{
		float Angle;

		if (bSpeed)
		{
			Angle = AroundAngle * GfCameraUtil::SlowInSlowOut(Alpha);
		}
		else
		{
			Angle = AroundAngle * Alpha;
		}

		mm::Quat AroundRotation = mm::Quat::AxisAngle(AroundAxis, Angle);

		CurEye = CurAt + mm::Quat::Rotate(AroundRotation, CurEye - CurAt);
	}

	if (bCollision)
	{
		GfCameraUtil::UpdateCollision(CollisionQueryParams, CurEye, CurAt, Fov, NearClip);
	}

	SetLookAt(CurEye, CurAt, 0.0f);
}

float GfFusionComboCamera::GetYaw(const mm::Vec3& InDirection)
{
	mm::Vec2 Direction2D = mm::Vec2(InDirection);

	if (mm::Vec2::IsNearlyZero(Direction2D))
	{
		return 0.0f;
	}

	Direction2D = mm::Vec2::Normalize(Direction2D);

	float Yaw = mm::Vec2::Angle(Direction2D, mm::Vec2::UnitY);

	if (mm::Vec2::Cross(mm::Vec2::UnitY, Direction2D) >= 0.0f)
	{
		return Yaw;
	}
	else
	{
		return MM_PI2 - Yaw;
	}
}

bool GfFusionComboCamera::IsPlayEnd() const
{
	return ElapsedFrame >= DurationFrame;
}
