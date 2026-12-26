#include "GfComEnvSensor.h"

#include "GfComBehaviorEnemy.h"
#include "GfComCollider.h"
#include "GfComModel.h"
#include "GfComProperty.h"
#include "GfComTransform.h"
#include "GfGameManager.h"
#include "GfManager.h"
#include "GfMessage.h"
#include "GfObj.h"
#include "GfObjUtil.h"

#include "anm/Pose.h"
#include "anm/Skeleton.h"

#include "fw/ColiObj.h"
#include "fw/ColiQuery.h"
#include "fw/ParamList.h"
#include "fw/ReferenceFrame.h"
#include "fw/SensorManager.h"

GfComEnvSensor::GfComEnvSensor()
{
	for (uint32 i = 0; i < GF_ENV_FOOT_MAX; ++i)
	{
		FootBoneIndices[i] = NO_INDEX;
	}
}

GfComEnvSensor::~GfComEnvSensor()
{
}

void GfComEnvSensor::ChangeLayer(uint8 InPrevLayerIndex, uint8 InNewLayerIndex)
{
	if (fw::SensorManager* SensorManager = fw::SensorManager::GetPtr())
	{
		if (Updater.IsRegistered())
		{
			SensorManager->RemoveBeforeGameUpdater(InPrevLayerIndex, &Updater);
			SensorManager->AddBeforeGameUpdater(InNewLayerIndex, &Updater);
		}

		if (FootUpdater.IsRegistered())
		{
			SensorManager->RemoveAfterAnimationUpdater(InPrevLayerIndex, &FootUpdater);
			SensorManager->AddAfterAnimationUpdater(InNewLayerIndex, &FootUpdater);
		}
	}
}

void GfComEnvSensor::Cleanup()
{
	if (fw::SensorManager* SensorManager = fw::SensorManager::GetPtr())
	{
		if (Updater.IsRegistered())
		{
			SensorManager->RemoveBeforeGameUpdater(GetLayerIndex(), &Updater);
		}

		if (FootUpdater.IsRegistered())
		{
			SensorManager->RemoveAfterAnimationUpdater(GetLayerIndex(), &FootUpdater);
		}
	}
}

void GfComEnvSensor::Setup(const GfComEnvSensorParams& InParams)
{
	Sensor.SetCheckFlag(GfEnvSensorFlag_Ground, true);
	Sensor.SetCheckFlag(GfEnvSensorFlag_Water, true);
	Sensor.SetCheckFlag(GfEnvSensorFlag_Damage, InParams.bDamage);

	ParamList = GfManager::GetParamList(GfParamList_Env);
	Params = ParamList->GetParam<GfEnvSensorParams>(InParams.bPc ? GfParamEnv_SensorPc : GfParamEnv_Sensor);
	FootParams = ParamList->GetParam<GfEnvFootParams>(GfParamEnv_Foot);

	Updater.SetCallback(mm::Delegate<void()>(this, &GfComEnvSensor::UpdateRoot));

	if (fw::SensorManager* SensorManager = fw::SensorManager::GetPtr())
	{
		SensorManager->AddBeforeGameUpdater(GetLayerIndex(), &Updater);
	}

	if (const anm::Skeleton* Skeleton = GetObj()->GetModelComponent()->GetSkeleton())
	{
		RootAfterMovementBoneIndex = Skeleton->GetBoneIndexFromLabel(GfSkelLabel_TwoChara, 2);

		for (uint32 i = 0; i < GF_ENV_FOOT_SIDE_MAX; ++i)
		{
			FootBoneIndices[(i * 2) + 0] = Skeleton->GetBoneIndexFromLabel(GfSkelLabel_FootL, i);
			FootBoneIndices[(i * 2) + 1] = Skeleton->GetBoneIndexFromLabel(GfSkelLabel_FootR, i);
		}
	}
	else
	{
		RootAfterMovementBoneIndex = NO_INDEX;

		for (uint32 i = 0; i < GF_ENV_FOOT_MAX; ++i)
		{
			FootBoneIndices[i] = NO_INDEX;
		}
	}

	if (InParams.FootType == GfComEnvSensorFootType_Human)
	{
		FootUpdater.SetCallback(mm::Delegate<void()>(this, &GfComEnvSensor::UpdateFeet));

		if (fw::SensorManager* SensorManager = fw::SensorManager::GetPtr())
		{
			SensorManager->AddAfterAnimationUpdater(GetLayerIndex(), &FootUpdater);
		}
	}
	else if (InParams.FootType == GfComEnvSensorFootType_Fake)
	{
		FootUpdater.SetCallback(mm::Delegate<void()>(this, &GfComEnvSensor::UpdateFakeFeet));

		if (fw::SensorManager* SensorManager = fw::SensorManager::GetPtr())
		{
			SensorManager->AddAfterAnimationUpdater(GetLayerIndex(), &FootUpdater);
		}
	}

	bEnemySensor = InParams.bEnemySensor;
}

void GfComEnvSensor::SetEnableSensor(bool bInEnable)
{
	if (bInEnable)
	{
		if (not Updater.IsRegistered())
		{
			if (fw::SensorManager* SensorManager = fw::SensorManager::GetPtr())
			{
				SensorManager->AddBeforeGameUpdater(GetLayerIndex(), &Updater);
			}
		}
	}
	else
	{
		if (Updater.IsRegistered())
		{
			if (fw::SensorManager* SensorManager = fw::SensorManager::GetPtr())
			{
				SensorManager->RemoveBeforeGameUpdater(GetLayerIndex(), &Updater);
			}
		}
	}
}

void GfComEnvSensor::ResolveTransform()
{
	fw::ReferenceFrame* RootFrame = GetObj()->GetTransformComponent()->GetRootFrame();

	if (RootFrame->GetParent())
	{
		RootFrame->MakeLocalTransform();
	}

	RootFrame->SyncWorldTransform();
}

void GfComEnvSensor::UpdateRoot()
{
	ResolveTransform();

	UpdateEnv(GetObj()->GetTransformComponent()->GetRootFrame()->GetWorldTransform());
}

void GfComEnvSensor::UpdateRootAfterMovement()
{
	if (RootAfterMovementBoneIndex == NO_INDEX)
	{
		return;
	}

	anm::Pose* Pose = GetObj()->GetModelComponent()->GetPose();

	if (not Pose)
	{
		return;
	}

	const fw::Transform& ModelTransform = GetObj()->GetTransformComponent()->GetRootFrame()->GetWorldTransform();

	if (GfComProperty* PropertyComponent = GetObj()->GetPropertyComponent())
	{
		if (GfEnvProperty* EnvProperty = PropertyComponent->GetEnvProperty())
		{
			mm::Vec3 Position = mm::Quat::Rotate(ModelTransform.Rotation, Pose->GetPositionMS(RootAfterMovementBoneIndex)) + ModelTransform.Position;

			if (not UpdateEnvGroundSingle(EnvProperty, Position, FootParams->RayUpSubBody, FootParams->RayDownSubBody, GfEnvGroundType_RootAfterMovement))
			{
				EnvProperty->Flags.Clear(GfEnvPropertyFlag_RootAfterMovement);
			}
		}
	}
}

void GfComEnvSensor::UpdateFeet()
{
	anm::Pose* Pose = GetObj()->GetModelComponent()->GetPose();

	if (not Pose)
	{
		return;
	}

	ResolveTransform();
	UpdateRootAfterMovement();

	const fw::Transform& ModelTransform = GetObj()->GetTransformComponent()->GetRootFrame()->GetWorldTransform();

	if (GfComProperty* PropertyComponent = GetObj()->GetPropertyComponent())
	{
		if (GfEnvProperty* EnvProperty = PropertyComponent->GetEnvProperty())
		{
			for (uint32 i = 0; i < GF_ENV_FOOT_MAX; ++i)
			{
				uint16 FootBoneIndex = FootBoneIndices[i];

				if (FootBoneIndex != NO_INDEX)
				{
					uint32 GroundIndex = GfEnvGroundType_FootLeft1 + i;
					mm::Vec3 FootPos = Pose->GetPositionMS(FootBoneIndex);
					bool bRootAfter = false;

					if (RootAfterMovementBoneIndex != NO_INDEX and mm::OneOf(GroundIndex, GfEnvGroundType_FootLeft2, GfEnvGroundType_FootRight2))
					{
						bRootAfter = EnvProperty->Flags.Test(GfEnvPropertyFlag_RootAfterMovement);
					}

					if (bRootAfter)
					{
						FootPos -= Pose->GetPositionMS(RootAfterMovementBoneIndex);
					}

					FootPos = mm::Quat::Rotate(ModelTransform.Rotation, FootPos);

					if (bRootAfter)
					{
						FootPos += EnvProperty->Ground[GfEnvGroundType_RootAfterMovement].Position;
					}
					else
					{
						FootPos += ModelTransform.Position;
					}

					if (not UpdateEnvGroundSingle(EnvProperty, FootPos, FootParams->RayUp, FootParams->RayDown, GroundIndex))
					{
						FootPos += mm::Quat::Rotate(ModelTransform.Rotation, mm::Vec3::UnitZ * FootParams->Length);

						if (not UpdateEnvGroundSingle(EnvProperty, FootPos, FootParams->RayUp, FootParams->RayDown, GroundIndex))
						{
							EnvProperty->Flags.Clear(GfEnvPropertyFlag_Ground + GroundIndex);
						}
					}
				}
			}
		}
	}
}

void GfComEnvSensor::UpdateFakeFeet()
{
	anm::Pose* Pose = GetObj()->GetModelComponent()->GetPose();

	if (not Pose)
	{
		return;
	}

	ResolveTransform();
	UpdateRootAfterMovement();

	const fw::Transform& ModelTransform = GetObj()->GetTransformComponent()->GetRootFrame()->GetWorldTransform();

	if (GfComProperty* PropertyComponent = GetObj()->GetPropertyComponent())
	{
		if (GfEnvProperty* EnvProperty = PropertyComponent->GetEnvProperty())
		{
			if (not EnvProperty->Flags.Test(GfEnvPropertyFlag_Ground))
			{
				for (uint32 i = 0; i < GF_ENV_FOOT_MAX; ++i)
				{
					uint32 GroundIndex = GfEnvGroundType_FootLeft1 + i;

					EnvProperty->Flags.Clear(GfEnvPropertyFlag_Ground + GroundIndex);
				}

				return;
			}

			const GfEnvPropertyGround& RootGround = EnvProperty->Ground[GfEnvGroundType_Root];

			for (uint32 i = 0; i < GF_ENV_FOOT_MAX; ++i)
			{
				uint16 FootBoneIndex = FootBoneIndices[i];

				if (FootBoneIndex == NO_INDEX)
				{
					continue;
				}

				uint32 GroundIndex = GfEnvGroundType_FootLeft1 + i;
				mm::Vec3 FootPos = mm::Quat::Rotate(ModelTransform.Rotation, Pose->GetPositionMS(FootBoneIndex)) + ModelTransform.Position;
				mm::Vec3 StartPos = FootPos + mm::Vec3(0.0f, FootParams->RayUp, 0.0f);
				mm::Vec3 EndPos = FootPos - mm::Vec3(0.0f, FootParams->RayDown, 0.0f);
				float StartDistance = mm::Plane::Distance(RootGround.Plane, StartPos);

				if (StartDistance < 0.0f or mm::Plane::Distance(RootGround.Plane, EndPos) > 0.0f)
				{
					EnvProperty->Flags.Clear(GfEnvPropertyFlag_Ground + GroundIndex);
				}
				else
				{
					mm::Vec3 Direction = EndPos - StartPos;
					float Length = mm::Math::Abs(mm::Plane::Dot(RootGround.Plane, Direction));
					float Ratio = 0.0f;

					if (Length > FLT_EPSILON)
					{
						Ratio = mm::Math::Abs(StartDistance) / Length;
					}

					GfEnvPropertyGround& Ground = EnvProperty->Ground[GroundIndex];

					Ground = RootGround;
					Ground.Position = StartPos + (Direction * Ratio);

					EnvProperty->Flags.Set(GfEnvPropertyFlag_Ground + GroundIndex);
				}
			}
		}
	}
}

void GfComEnvSensor::UpdateEnv(const fw::Transform& InTransform)
{
	Sensor.Check(InTransform, *Params);

	if (GfComProperty* PropertyComponent = GetObj()->GetPropertyComponent())
	{
		if (GfEnvProperty* EnvProperty = PropertyComponent->GetEnvProperty())
		{
			bool bLanding = true;

			if (GfComCollider* ColliderComponent = GetObj()->GetColliderComponent())
			{
				bLanding = ColliderComponent->GetColiObj(0)->TestAttr(fw::ColiObjAttr_Landing);
			}

			Sensor.WriteBackProperty(bLanding, EnvProperty);
		}
	}

	if (bEnemySensor)
	{
		bPlayerSightBlock = false;

		if (GfComBehaviorEnemy* BehaviorComponent = GetObj()->GetBehaviorEnemyComponent())
		{
			BehaviorComponent->UpdateLocalSteerCollision();
			BehaviorComponent->UpdateUndulatorCollision();

			if (GfObj* ControlMoverObj = GfObjUtil::GetObj(GfGameManager::GetControlMover()))
			{
				GfMsgPcGetLookPoint GetLookPointMsg;

				if (ControlMoverObj->ReceiveMessage(GetObj(), GetLookPointMsg) and GetLookPointMsg.bValid)
				{
					fw::ColiQueryResult QueryResult;
					fw::ColiQueryParams QueryParams;

					QueryParams.Type = fw::ColiQueryType_Check;
					QueryParams.Flags = fw::ColiQueryFlag_Grand | fw::ColiQueryFlag_GrandChar;
					QueryParams.MaterialFlags = fw::ColiMaterialFlag_Solid | fw::ColiMaterialFlag_Barrier | fw::ColiMaterialFlag_Move;

					bPlayerSightBlock = fw::ColiQuery::TestLineChar(QueryResult, BehaviorComponent->GetPlayerSearchTransform().Position, GetLookPointMsg.Point, QueryParams);
				}
			}
		}
	}
}

bool GfComEnvSensor::UpdateEnvGroundSingle(GfEnvProperty* InEnvProperty, const mm::Vec3& InPosition, float InUp, float InDown, uint32 InGroundIndex)
{
	fw::ColiQueryParams QueryParams;

	QueryParams.Type = fw::ColiQueryType_ResultOne;
	QueryParams.Flags = fw::ColiQueryFlag_Grand | fw::ColiQueryFlag_GrandChar;
	QueryParams.MaterialFlags = ~(fw::ColiMaterialFlag_Water | fw::ColiMaterialFlag_Kill);

	fw::ColiQueryResult QueryResult;

	fw::ColiQuery::TestLine(QueryResult, InPosition + mm::Vec3(0.0f, InUp, 0.0f), InPosition - mm::Vec3(0.0f, InDown, 0.0f), QueryParams);

	if (not QueryResult.HitCount)
	{
		return false;
	}

	const fw::ColiQueryHit& Hit = QueryResult.Hits[0];
	GfEnvPropertyGround& Ground = InEnvProperty->Ground[InGroundIndex];

	Ground.Position = Hit.Position;
	Ground.Plane = mm::Plane(Hit.Position, Hit.Normal);
	Ground.MaterialFlags = fw::ColiMaterialFlags(Hit.Material->PropertyBitmap);
	Ground.MaterialId = GfEnvMaterialId(Hit.Material->Id);
	Ground.Color = mm::Col4::FromRGBA(Hit.Material->Color);
	Ground.EffectId = GfEnvEffectId_None;

	InEnvProperty->Flags.Set(GfEnvPropertyFlag_Ground + InGroundIndex);

	return true;
}

GfEnvSensor& GfComEnvSensor::GetSensor()
{
	return Sensor;
}

const GfEnvSensor& GfComEnvSensor::GetSensor() const
{
	return Sensor;
}

const GfEnvSensorParams* GfComEnvSensor::GetParams() const
{
	return Params;
}

bool GfComEnvSensor::IsPlayerSightBlock() const
{
	return bPlayerSightBlock;
}
