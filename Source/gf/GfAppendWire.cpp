#include "GfAppendWire.h"

#include "GfComModel.h"
#include "GfDataDriver.h"
#include "GfObj.h"
#include "GfObjAcc.h"
#include "GfObjUtil.h"

#include "anm/Pose.h"
#include "anm/Skeleton.h"
#include "anm/Transform.h"

#include "fw/ColiQuery.h"
#include "fw/ModelObj.h"

#include "gmk/ObjSalvage.h"
#include "gmk/Util.h"

#include "ml/SceneAccNode.h"

GfAppendWire::GfAppendWire(GfObjHandle InDriverObjHandle, GfObjHandle InWireObjHandle)
{
	DriverObjHandle = InDriverObjHandle;
	WireObjHandle = InWireObjHandle;

	if (GfComModel* WireModelComponent = GfObjUtil::GetObj(InWireObjHandle)->GetModelComponent())
	{
		ml::SceneAccNode NodeAcc(WireModelComponent->GetModelObj()->GetSceneObj());

		WireNodeIndexA = NodeAcc.GetNodeIndex(GfDataDriver::GetBelongingMountBoneA());
		WireNodeIndexB = NodeAcc.GetNodeIndex(GfDataDriver::GetBelongingMountBoneB());
	}

	GfObjAcc WireObjAcc(InWireObjHandle);

	WireBoneIndex = WireObjAcc.GetBoneIndex(GfDataDriver::GetBelongingMountBoneA());

	if (GfComModel* DriverModelComponent = GfObjUtil::GetObj(InDriverObjHandle)->GetModelComponent())
	{
		if (const anm::Skeleton* Skeleton = DriverModelComponent->GetSkeleton())
		{
			DriverMountIndex = Skeleton->GetMountIndex(GfDataDriver::GetBelongingMountBone());
		}
	}

	SetDisp(false);
}

GfAppendWire::~GfAppendWire()
{
}

void GfAppendWire::Start(GfObjHandle InTargetObjHandle, float InShootDuration, float InWaitDuration, float InPullDuration)
{
	End(0.0f);
	SetDisp(true);

	State = GfAppendWireState_Shoot;
	TargetObjHandle = InTargetObjHandle;
	ShootDuration = InShootDuration;
	ShootElapsed = 0.0f;

	GfObjAcc TargetObjAcc(InTargetObjHandle);

	TargetBoneIndex = TargetObjAcc.GetBoneIndex("JD_hip");

	if (TargetBoneIndex == NO_INDEX)
	{
		TargetBoneIndex = TargetObjAcc.GetBoneIndex("JD_hipA");
	}

	WaitRemaining = InWaitDuration;
	PullDuration = InPullDuration;
	bFixedTarget = false;

	if (TargetObjAcc.GetType() == GfObjType_Gimmick)
	{
		if (gmk::Util::GetBoundGameObj(InTargetObjHandle)->TryAs<gmk::ObjSalvage>())
		{
			const fw::Transform& TargetTransform = TargetObjAcc.GetWorldTransform();

			TargetPosition = TargetTransform.Position;

			mm::Vec3 CheckVec = mm::Quat::Rotate(TargetTransform.Rotation, mm::Vec3(0.0f, 0.0f, 0.2f));
			mm::Vec3 CheckPos = TargetPosition;
			fw::ColiQueryResult TraceResult;
			fw::ColiQueryParams TraceParams;

			TraceParams.Type = fw::ColiQueryType_ResultOne;
			TraceParams.Flags = fw::ColiQueryFlag_Grand | fw::ColiQueryFlag_GrandChar;

			for (uint32 i = 0; i < 20; ++i)
			{
				mm::Vec3 TraceStart = CheckPos + CheckVec + mm::Vec3(0.0f, 1.0f, 0.0f);
				mm::Vec3 TraceEnd = CheckPos + CheckVec - mm::Vec3(0.0f, 0.8f, 0.0f);

				if (not fw::ColiQuery::TestLine(TraceResult, TraceStart, TraceEnd, TraceParams))
				{
					break;
				}

				CheckPos += CheckVec;

				TargetPosition = TraceResult.Hits[0].Position - mm::Vec3(0.0f, 0.1f, 0.0f);
			}

			bFixedTarget = true;
		}
	}
}

void GfAppendWire::End(float InPullDuration)
{
	if (InPullDuration > 0.0f)
	{
		State = GfAppendWireState_Pull;
		TargetObjHandle = GfObjHandle();
		ShootDuration = InPullDuration;
		ShootElapsed = InPullDuration;
	}
	else
	{
		State = GfAppendWireState_None;
		TargetObjHandle = GfObjHandle();
		ShootDuration = 0.0f;
		ShootElapsed = 0.0f;

		SetDisp(false);
	}
}

void GfAppendWire::Update(const fw::UpdateInfo& InUpdateInfo)
{
	UpdateState(InUpdateInfo);
	UpdateWire();
}

void GfAppendWire::UpdateState(const fw::UpdateInfo& InUpdateInfo)
{
	switch (State)
	{
		case GfAppendWireState_Shoot:
		{
			UpdateTargetPosition();

			ShootElapsed += InUpdateInfo.ElapsedGameTime;

			if (ShootElapsed >= ShootDuration)
			{
				ShootElapsed = ShootDuration;

				if (WaitRemaining > 0.0f)
				{
					State = GfAppendWireState_Wait;
				}
			}

			break;
		}
		case GfAppendWireState_Wait:
		{
			UpdateTargetPosition();

			WaitRemaining -= InUpdateInfo.ElapsedGameTime;

			if (WaitRemaining <= 0.0f)
			{
				WaitRemaining = 0.0f;

				End(PullDuration);
			}

			break;
		}
		case GfAppendWireState_Pull:
		{
			ShootElapsed -= InUpdateInfo.ElapsedGameTime;

			if (ShootElapsed <= 0.0f)
			{
				End(0.0f);
			}

			break;
		}
	}
}

void GfAppendWire::UpdateWire()
{
	if (State == GfAppendWireState_None)
	{
		return;
	}

	GfObjAcc WireObjAcc(WireObjHandle);
	fw::Transform WireBoneTransform;
	mm::Vec3 WireEndPos = mm::Vec3::Zero;
	float WireLength = 0.0f;

	if (WireObjAcc.GetBoneTransformByIndex(WireBoneTransform, WireBoneIndex))
	{
		mm::Vec3 WireDir = mm::Vec3::Normalize(TargetPosition - WireBoneTransform.Position, WireLength);

		if (ShootDuration > 0.0f)
		{
			WireLength *= (ShootElapsed / ShootDuration);
		}

		WireEndPos = WireBoneTransform.Position + WireDir * WireLength;
	}

	GfObjAcc DriverObjAcc(DriverObjHandle);
	fw::Transform DriverTransform = DriverObjAcc.GetWorldTransform();

	if (GfComModel* DriverModelComponent = GfObjUtil::GetObj(DriverObjHandle)->GetModelComponent())
	{
		if (const anm::Skeleton* Skeleton = DriverModelComponent->GetSkeleton())
		{
			anm::Transform MountTransform = Skeleton->GetMountTransforms()[DriverMountIndex];
			uint16 MountBoneIndex = Skeleton->GetMountBoneIndices()[DriverMountIndex];

			if (MountBoneIndex != NO_INDEX)
			{
				const anm::Transform& MountBoneTransform = DriverModelComponent->GetPose()->GetBoneMS(MountBoneIndex);

				MountTransform = anm::Transform::Mul(MountBoneTransform, MountTransform);
			}

			DriverTransform = fw::Transform::Mul(DriverTransform, fw::Transform(MountTransform.Position, MountTransform.Rotation));
		}
	}

	mm::Vec3 WireVector = fw::Transform::InverseTransformPos(DriverTransform, WireEndPos);

	if (mm::Vec3::IsNearlyZero(WireVector))
	{
		WireVector = mm::Vec3::UnitX;
	}

	if (GfComModel* WireModelComponent = GfObjUtil::GetObj(WireObjHandle)->GetModelComponent())
	{
		mm::Mat44 RotationMatrix = mm::Mat44::Rotation(mm::Quat::NormalVector(mm::Vec3::UnitX, WireVector));

		ml::SceneAccNode NodeAcc(WireModelComponent->GetModelObj()->GetSceneObj());

		if (mm::Mat44* NodeA = NodeAcc.GetNodeMatrixPtr(WireNodeIndexA))
		{
			*NodeA = mm::Mat44::Mul(*NodeA, RotationMatrix);
		}

		if (mm::Mat44* NodeB = NodeAcc.GetNodeMatrixPtr(WireNodeIndexB))
		{
			*NodeB = mm::Mat44::Mul(mm::Mat44::Translation(mm::Vec3(WireLength, 0.0f, 0.0f)), RotationMatrix);
		}
	}
}

void GfAppendWire::UpdateTargetPosition()
{
	GfObjAcc TargetObjAcc(TargetObjHandle);

	if (TargetObjAcc)
	{
		if (not bFixedTarget)
		{
			if (TargetObjAcc.IsValidModel())
			{
				fw::Transform TargetBoneTransform;

				if (TargetObjAcc.GetBoneTransformByIndex(TargetBoneTransform, TargetBoneIndex))
				{
					TargetPosition = TargetBoneTransform.Position;
				}
				else
				{
					TargetPosition = TargetObjAcc.GetWorldTransform().Position + mm::Vec3(0.0f, 0.4f, 0.0f);
				}
			}
			else
			{
				TargetPosition = TargetObjAcc.GetWorldTransform().Position - mm::Vec3(0.0f, 0.2f, 0.0f);
			}
		}
	}
	else
	{
		End(ShootDuration);
	}
}

void GfAppendWire::SetDisp(bool bInDisp)
{
	GfObjAcc WireObjAcc(WireObjHandle);

	WireObjAcc.SetAlphaNormal(bInDisp ? 1.0f : 0.0f);
}

GfObjHandle GfAppendWire::GetDriverObjHandle() const
{
	return DriverObjHandle;
}

GfObjHandle GfAppendWire::GetWireObjHandle() const
{
	return WireObjHandle;
}
