#include "Solver.h"

#include "CollisionObject.h"
#include "IForceInterface.h"
#include "ResDynamics.h"

#include "anm/Pose.h"
#include "anm/Skeleton.h"
#include "anm/Transform.h"
#include "anm/Util.h"

skd::Solver::Solver(const skd::ResSolver* InResSolver, uint32 InIndex, mm::MemHandle InMemHandle)
{
	ResSolver = InResSolver;
	Index = InIndex;

	Nodes.Initialize(InMemHandle);
	Nodes.Resize(ResSolver->Nodes.GetSize());

	Forces.Initialize(InMemHandle);
	Forces.Resize(ResSolver->Nodes.GetSize());
}

skd::Solver::~Solver()
{
}

void skd::Solver::Initialize(anm::Pose* InPose)
{
	bValid = true;

	const anm::Skeleton* Skeleton = InPose->GetSkeleton();

	for (uint32 i = 0; i < Nodes.GetSize(); ++i)
	{
		skd::Node& Node = Nodes[i];
		const skd::ResNode* ResNode = &ResSolver->Nodes[i];
		uint16 BoneIndex = NO_INDEX;

		if (ResNode->BindJointName)
		{
			BoneIndex = Skeleton->GetBoneIndex(ResNode->BindJointName);
		}

		if (BoneIndex != NO_INDEX)
		{
			const anm::Transform& BoneMS = InPose->GetBoneMS(BoneIndex);
			const anm::Transform& BoneLS = InPose->GetBoneLS(BoneIndex);

			Node.PositionMS = BoneMS.Position;
			Node.RotationMS = BoneMS.Rotation;
			Node.CachedPositionMS = BoneMS.Position;
			Node.CachedPositionLS = BoneLS.Position;
			Node.NewPositionMS = BoneMS.Position;
			Node.PrevPositionMS = BoneMS.Position;

			uint16 ParentBoneIndex = Skeleton->GetParentBoneIndices()[BoneIndex];

			if (ParentBoneIndex != NO_INDEX)
			{
				const anm::Transform& ParentBoneMS = InPose->GetBoneMS(ParentBoneIndex);

				Node.ParentPositionMS = ParentBoneMS.Position;
				Node.ParentRotationMS = ParentBoneMS.Rotation;
			}
			else
			{
				Node.ParentPositionMS = mm::Vec3::Zero;
				Node.ParentRotationMS = mm::Quat::Identity;
			}

			Node.Acceleration = mm::Vec3::Zero;
			Node.BoneIndex = BoneIndex;
		}
		else
		{
			Node.PositionMS = mm::Vec3::Zero;
			Node.RotationMS = mm::Quat::Identity;
			Node.CachedPositionMS = mm::Vec3::Zero;
			Node.CachedPositionLS = mm::Vec3::Zero;
			Node.NewPositionMS = mm::Vec3::Zero;
			Node.PrevPositionMS = mm::Vec3::Zero;
			Node.ParentPositionMS = mm::Vec3::Zero;
			Node.ParentRotationMS = mm::Quat::Identity;
			Node.CachedDirectionMS = mm::Vec3::Zero;
			Node.Acceleration = mm::Vec3::Zero;
			Node.BoneIndex = NO_INDEX;

			bValid = false;
		}
	}
}

void skd::Solver::SetBlendWeight(float InWeight)
{
	BlendWeight = InWeight;
}

void skd::Solver::Solve(float InDeltaTime, skd::CollisionObject* InCollisionObject, skd::IForceInterface* InForceInterface, anm::Pose* InPose, uint32 InCollisionIterCount)
{
	if (not bValid)
	{
		return;
	}

	CacheNodes(InPose);

	for (uint32 i = 0; i < Forces.GetSize(); ++i)
	{
		Forces[i] = mm::Vec3::Zero;
	}

	if (InForceInterface)
	{
		InForceInterface->AddForces(InDeltaTime, *this, Forces.GetData());
	}

	AddForceRestore();
	AddForceSpring();
	ApplyForce();
	Integrate(InDeltaTime);

	for (uint32 i = 0; i < InCollisionIterCount; ++i)
	{
		DetectCollision(InCollisionObject->GetCollisionArray());
		ApplySpringConstraints();
		ApplyHingeConstraints();
		ApplyStickConstraints();
	}

	if (BlendWeight > FLT_EPSILON)
	{
		BlendNodes(InDeltaTime);
	}

	ApplyPose(InPose);

	bool bPoseJump = IsPoseJump(InDeltaTime);

	WriteBackNodes(InPose);

	PrevDeltaTime = bPoseJump ? mm::Math::Max(InDeltaTime, 1.0f / skd::FRAME_RATE) : InDeltaTime;
}

void skd::Solver::NotifyMovement(const anm::Transform& InTransform)
{
	for (uint32 i = 0; i < Nodes.GetSize(); ++i)
	{
		skd::Node& Node = Nodes[i];

		Node.PositionMS = anm::Transform::TransformPos(InTransform, Node.PositionMS);
		Node.PrevPositionMS = anm::Transform::TransformPos(InTransform, Node.PrevPositionMS);
		Node.ParentPositionMS = anm::Transform::TransformPos(InTransform, Node.ParentPositionMS);
		Node.ParentRotationMS = anm::Transform::TransformRot(InTransform, Node.ParentRotationMS);
	}
}

void skd::Solver::Integrate(float InDeltaTime)
{
	float DeltaTimeIncrease = InDeltaTime / PrevDeltaTime;
	float DeltaFrame = InDeltaTime * skd::FRAME_RATE;

	for (uint32 i = 0; i < Nodes.GetSize(); ++i)
	{
		skd::Node& Node = Nodes[i];
		const skd::ResNode* ResNode = &ResSolver->Nodes[i];

		if (ResNode->Flags & skd::ResNodeFlag_Fixed)
		{
			Node.NewPositionMS = Node.CachedPositionMS;
		}
		else
		{
			float VelocityRate = mm::Math::Pow(1.0f - ResNode->Damping, DeltaFrame);
			float AccelerationTime = InDeltaTime;

			if (ResNode->Damping > FLT_EPSILON)
			{
				AccelerationTime = (1.0f - VelocityRate) / (ResNode->Damping * skd::FRAME_RATE);
			}

			Node.NewPositionMS = Node.PositionMS + ((Node.PositionMS - Node.PrevPositionMS) * VelocityRate * DeltaTimeIncrease) + Node.Acceleration * (AccelerationTime * InDeltaTime);
		}
	}
}

void skd::Solver::AddForceRestore()
{
	for (uint32 i = 0; i < Nodes.GetSize(); ++i)
	{
		skd::Node& Node = Nodes[i];
		const skd::ResNode* ResNode = &ResSolver->Nodes[i];

		mm::Vec3 PositionLS = mm::Quat::InverseRotate(Node.ParentRotationMS, Node.PositionMS - Node.ParentPositionMS);
		mm::Vec3 RestoreForceLS = (Node.CachedPositionLS - PositionLS) * ResNode->RestoreLS;
		mm::Vec3 RestoreForceMS = mm::Quat::Rotate(Node.ParentRotationMS, RestoreForceLS);

		Forces[i] += RestoreForceMS;
	}

	for (uint32 i = 0; i < Nodes.GetSize(); ++i)
	{
		skd::Node& Node = Nodes[i];
		const skd::ResNode* ResNode = &ResSolver->Nodes[i];

		mm::Vec3 RestoreForceMS = (Node.CachedPositionMS - Node.PositionMS) * ResNode->RestoreMS;

		Forces[i] += RestoreForceMS;
	}
}

void skd::Solver::AddForceSpring()
{
	for (uint32 i = 0; i < ResSolver->SpringConstraints.GetSize(); ++i)
	{
		const skd::ResSpringConstraint* ResSpringConstraint = &ResSolver->SpringConstraints[i];
		const skd::Node& BindNode0 = Nodes[ResSpringConstraint->BindNodeIndex0];
		const skd::Node& BindNode1 = Nodes[ResSpringConstraint->BindNodeIndex1];

		mm::Vec3 Vector = BindNode0.PositionMS - BindNode1.PositionMS;
		float Distance = mm::Vec3::Length(Vector);

		if (Distance > FLT_EPSILON)
		{
			Vector /= Distance;
		}

		mm::Vec3 SpringForce = Vector * ((Distance - ResSpringConstraint->Distance) * ResSpringConstraint->Spring);

		Forces[ResSpringConstraint->BindNodeIndex0] -= SpringForce;
		Forces[ResSpringConstraint->BindNodeIndex1] += SpringForce;
	}
}

void skd::Solver::ApplyForce()
{
	for (uint32 i = 0; i < Nodes.GetSize(); ++i)
	{
		skd::Node& Node = Nodes[i];
		const skd::ResNode* ResNode = &ResSolver->Nodes[i];

		Node.Acceleration = Forces[i] / ResNode->Mass;
	}
}

void skd::Solver::ApplySpringConstraints()
{
	for (uint32 i = 0; i < ResSolver->SpringConstraints.GetSize(); ++i)
	{
		ApplySpringConstraint(&ResSolver->SpringConstraints[i]);
	}
}

void skd::Solver::ApplyHingeConstraints()
{
	for (uint32 i = 0; i < ResSolver->HingeConstraints.GetSize(); ++i)
	{
		ApplyHingeConstraint(&ResSolver->HingeConstraints[i]);
	}

	for (uint32 i = 0; i < ResSolver->HingeConstraints.GetSize(); ++i)
	{
		ApplyDistanceConstraint(&ResSolver->HingeConstraints[i]);
	}
}

void skd::Solver::ApplyStickConstraints()
{
	for (uint32 i = 0; i < ResSolver->StickConstraints.GetSize(); ++i)
	{
		ApplyConeConstraint(&ResSolver->StickConstraints[i]);
	}

	for (uint32 i = 0; i < ResSolver->StickConstraints.GetSize(); ++i)
	{
		ApplyDistanceConstraint(&ResSolver->StickConstraints[i]);
	}
}

void skd::Solver::ApplyDistanceConstraint(const skd::ResConstraint* InConstraint)
{
	skd::Node& BindNode0 = Nodes[InConstraint->BindNodeIndex0];
	skd::Node& BindNode1 = Nodes[InConstraint->BindNodeIndex1];

	mm::Vec3 Vector = BindNode0.NewPositionMS - BindNode1.NewPositionMS;
	float Distance = mm::Vec3::Length(Vector);

	if (Distance > FLT_EPSILON)
	{
		Vector /= Distance;
	}

	float ExtraDistance = Distance - InConstraint->Distance;
	bool bFixed0 = ResSolver->Nodes[InConstraint->BindNodeIndex0].Flags & skd::ResNodeFlag_Fixed;
	bool bFixed1 = ResSolver->Nodes[InConstraint->BindNodeIndex1].Flags & skd::ResNodeFlag_Fixed;

	if (not bFixed0 or not bFixed1)
	{
		if (bFixed1)
		{
			BindNode0.NewPositionMS -= Vector * ExtraDistance;
		}
		else if (bFixed0)
		{
			BindNode1.NewPositionMS += Vector * ExtraDistance;
		}
		else
		{
			BindNode0.NewPositionMS -= Vector * (ExtraDistance * 0.5f);
			BindNode1.NewPositionMS += Vector * (ExtraDistance * 0.5f);
		}
	}
}

void skd::Solver::ApplySpringConstraint(const skd::ResSpringConstraint* InConstraint)
{
	skd::Node& BindNode0 = Nodes[InConstraint->BindNodeIndex0];
	skd::Node& BindNode1 = Nodes[InConstraint->BindNodeIndex1];

	mm::Vec3 Vector = BindNode0.NewPositionMS - BindNode1.NewPositionMS;
	float Distance = mm::Vec3::Length(Vector);

	if (Distance > FLT_EPSILON)
	{
		Vector /= Distance;
	}

	float ExtraDistance = mm::Math::Clamp(Distance - InConstraint->Distance, -InConstraint->ShrinkMax, InConstraint->ExtendMax);
	bool bFixed0 = ResSolver->Nodes[InConstraint->BindNodeIndex0].Flags & skd::ResNodeFlag_Fixed;
	bool bFixed1 = ResSolver->Nodes[InConstraint->BindNodeIndex1].Flags & skd::ResNodeFlag_Fixed;

	if (not bFixed0 or not bFixed1)
	{
		if (bFixed1)
		{
			BindNode0.NewPositionMS -= Vector * ExtraDistance;
		}
		else if (bFixed0)
		{
			BindNode1.NewPositionMS += Vector * ExtraDistance;
		}
		else
		{
			BindNode0.NewPositionMS -= Vector * (ExtraDistance * 0.5f);
			BindNode1.NewPositionMS += Vector * (ExtraDistance * 0.5f);
		}
	}
}

void skd::Solver::ApplyConeConstraint(const skd::ResStickConstraint* InConstraint)
{
	if (not (InConstraint->Flags & skd::ResStickConstraintFlag_Limit))
	{
		return;
	}

	if (ResSolver->Nodes[InConstraint->BindNodeIndex1].Flags & skd::ResNodeFlag_Fixed)
	{
		return;
	}

	skd::Node& BindNode0 = Nodes[InConstraint->BindNodeIndex0];
	skd::Node& BindNode1 = Nodes[InConstraint->BindNodeIndex1];

	mm::Vec3 Vector = BindNode1.NewPositionMS - BindNode0.NewPositionMS;
	float Distance = mm::Vec3::Length(Vector);

	if (Distance > FLT_EPSILON)
	{
		Vector /= Distance;
	}

	if (mm::Vec3::Dot(BindNode1.CachedDirectionMS, Vector) >= mm::Math::Cos(InConstraint->Angle))
	{
		return;
	}

	mm::Vec3 Normal = mm::Vec3::Cross(BindNode1.CachedDirectionMS, Vector);

	if (mm::Vec3::IsNearlyZero(Normal))
	{
		Normal = mm::Vec3::Cross(BindNode1.CachedDirectionMS, mm::Vec3::UnitZ);

		if (mm::Vec3::IsNearlyZero(Normal))
		{
			Normal = mm::Vec3::Cross(BindNode1.CachedDirectionMS, mm::Vec3::UnitX);
		}
	}

	Normal = mm::Vec3::Normalize(Normal);

	mm::Quat Rotation = mm::Quat::NormalAngle(Normal, InConstraint->Angle);

	BindNode1.NewPositionMS = BindNode0.NewPositionMS + (mm::Quat::Rotate(Rotation, BindNode1.CachedDirectionMS) * Distance);
}

void skd::Solver::ApplyHingeConstraint(const skd::ResHingeConstraint* InConstraint)
{
	if (ResSolver->Nodes[InConstraint->BindNodeIndex1].Flags & skd::ResNodeFlag_Fixed)
	{
		return;
	}

	skd::Node& BindNode0 = Nodes[InConstraint->BindNodeIndex0];
	skd::Node& BindNode1 = Nodes[InConstraint->BindNodeIndex1];

	mm::Vec3 HingeAxis = mm::Quat::Rotate(BindNode1.ParentRotationMS, InConstraint->Axis);

	BindNode1.NewPositionMS -= HingeAxis * mm::Vec3::Dot(BindNode1.NewPositionMS - BindNode0.NewPositionMS, HingeAxis);

	if (not (InConstraint->Flags & skd::ResHingeConstraintFlag_Limit))
	{
		return;
	}

	mm::Vec3 Vector = BindNode1.NewPositionMS - BindNode0.NewPositionMS;
	float Distance = mm::Vec3::Length(Vector);

	if (Distance > FLT_EPSILON)
	{
		Vector /= Distance;
	}

	if (mm::Vec3::Dot(BindNode1.CachedDirectionMS, Vector) >= mm::Math::Cos(InConstraint->Angle))
	{
		return;
	}

	mm::Quat Rotation = mm::Quat::AxisAngle(HingeAxis, InConstraint->Angle);

	BindNode1.NewPositionMS = BindNode0.NewPositionMS + (mm::Quat::Rotate(Rotation, BindNode1.CachedDirectionMS) * Distance);
}

void skd::Solver::DetectCollision(const skd::CollisionArray& InCollisionArray)
{
	for (uint32 i = 0; i < ResSolver->NodeCollisions.GetSize(); ++i)
	{
		const skd::ResNodeCollision* ResNodeCollision = &ResSolver->NodeCollisions[i];

		DetectCollisionSpheres(ResNodeCollision, InCollisionArray);
		DetectCollisionCapsules(ResNodeCollision, InCollisionArray);
		DetectCollisionPlanes(ResNodeCollision, InCollisionArray);
	}
}

void skd::Solver::DetectCollisionSpheres(const skd::ResNodeCollision* InResNodeCollision, const skd::CollisionArray& InCollisionArray)
{
	for (uint32 i = 0; i < InCollisionArray.Spheres.GetSize(); ++i)
	{
		const skd::CollisionSphere& CollisionSphere = InCollisionArray.Spheres[i];

		if (mm::Bit::Test(InResNodeCollision->GroupMask, CollisionSphere.ResSphere->Group))
		{
			skd::Node& BindNode0 = Nodes[InResNodeCollision->BindNodeIndex0];
			skd::Node& BindNode1 = Nodes[InResNodeCollision->BindNodeIndex1];

			mm::Vec3 Center = mm::Vec3::Lerp(BindNode0.NewPositionMS, BindNode1.NewPositionMS, InResNodeCollision->BindWeight);
			mm::Vec3 MTV;

			if (CheckCollisionSphere(CollisionSphere, Center, InResNodeCollision->Radius, MTV))
			{
				BindNode0.NewPositionMS += MTV * (1.0f - InResNodeCollision->BindWeight);
				BindNode1.NewPositionMS += MTV * InResNodeCollision->BindWeight;
			}
		}
	}
}

void skd::Solver::DetectCollisionCapsules(const skd::ResNodeCollision* InResNodeCollision, const skd::CollisionArray& InCollisionArray)
{
	for (uint32 i = 0; i < InCollisionArray.Capsules.GetSize(); ++i)
	{
		const skd::CollisionCapsule& CollisionCapsule = InCollisionArray.Capsules[i];

		if (mm::Bit::Test(InResNodeCollision->GroupMask, CollisionCapsule.ResCapsule->Group))
		{
			skd::Node& BindNode0 = Nodes[InResNodeCollision->BindNodeIndex0];
			skd::Node& BindNode1 = Nodes[InResNodeCollision->BindNodeIndex1];

			mm::Vec3 Center = mm::Vec3::Lerp(BindNode0.NewPositionMS, BindNode1.NewPositionMS, InResNodeCollision->BindWeight);
			mm::Vec3 MTV;

			if (CheckCollisionCapsule(CollisionCapsule, Center, InResNodeCollision->Radius, MTV))
			{
				BindNode0.NewPositionMS += MTV * (1.0f - InResNodeCollision->BindWeight);
				BindNode1.NewPositionMS += MTV * InResNodeCollision->BindWeight;
			}
		}
	}
}

void skd::Solver::DetectCollisionPlanes(const skd::ResNodeCollision* InResNodeCollision, const skd::CollisionArray& InCollisionArray)
{
	for (uint32 i = 0; i < InCollisionArray.Planes.GetSize(); ++i)
	{
		const skd::CollisionPlane& CollisionPlane = InCollisionArray.Planes[i];

		if (mm::Bit::Test(InResNodeCollision->GroupMask, CollisionPlane.ResPlane->Group))
		{
			skd::Node& BindNode0 = Nodes[InResNodeCollision->BindNodeIndex0];
			skd::Node& BindNode1 = Nodes[InResNodeCollision->BindNodeIndex1];

			mm::Vec3 Center = mm::Vec3::Lerp(BindNode0.NewPositionMS, BindNode1.NewPositionMS, InResNodeCollision->BindWeight);
			mm::Vec3 MTV;

			if (CheckCollisionPlane(CollisionPlane, Center, InResNodeCollision->Radius, MTV))
			{
				BindNode0.NewPositionMS += MTV * (1.0f - InResNodeCollision->BindWeight);
				BindNode1.NewPositionMS += MTV * InResNodeCollision->BindWeight;
			}
		}
	}
}

bool skd::Solver::CheckCollisionSphere(const skd::CollisionSphere& InSphere, const mm::Vec3& InCenter, float InRadius, mm::Vec3& OutMTV)
{
	mm::Vec3 Vector = InCenter - InSphere.Position;
	float Distance = mm::Vec3::Length(Vector);
	float MaxDistance = InSphere.ResSphere->Radius + InRadius;

	if (Distance >= MaxDistance)
	{
		return false;
	}

	if (mm::Vec3::IsNearlyZero(Vector))
	{
		OutMTV = mm::Vec3::UnitY;
	}
	else
	{
		OutMTV = mm::Vec3::Normalize(Vector);
	}

	OutMTV *= (MaxDistance - Distance);

	return true;
}

bool skd::Solver::CheckCollisionCapsule(const skd::CollisionCapsule& InCapsule, const mm::Vec3& InCenter, float InRadius, mm::Vec3& OutMTV)
{
	mm::Vec3 Vector = InCenter - InCapsule.Position;
	float Angle = mm::Vec3::Dot(Vector, InCapsule.Direction);
	float MaxDistance = InCapsule.ResCapsule->Radius + InRadius;

	if (Angle >= 0.0f)
	{
		if (Angle > InCapsule.ResCapsule->Height)
		{
			Vector = InCenter - (InCapsule.Position + InCapsule.Direction * InCapsule.ResCapsule->Height);
		}
		else
		{
			Vector = Vector - InCapsule.Direction * Angle;
		}
	}

	float Distance = mm::Vec3::Length(Vector);

	if (Distance >= MaxDistance)
	{
		return false;
	}

	if (mm::Vec3::IsNearlyZero(Vector))
	{
		OutMTV = mm::Vec3::UnitY;
	}
	else
	{
		OutMTV = mm::Vec3::Normalize(Vector);
	}

	OutMTV *= (MaxDistance - Distance);

	return true;
}

bool skd::Solver::CheckCollisionPlane(const skd::CollisionPlane& InPlane, const mm::Vec3& InCenter, float InRadius, mm::Vec3& OutMTV)
{
	float Penetration = mm::Plane::Distance(InPlane.Plane, InCenter) - InRadius;

	if (Penetration >= 0.0f)
	{
		return false;
	}

	OutMTV = mm::Plane::GetNormal(InPlane.Plane) * -Penetration;

	return true;
}

void skd::Solver::CacheNodes(anm::Pose* InPose)
{
	const anm::Skeleton* Skeleton = InPose->GetSkeleton();

	for (uint32 i = 0; i < Nodes.GetSize(); ++i)
	{
		skd::Node& Node = Nodes[i];

		const anm::Transform& BoneMS = InPose->GetBoneMS(Node.BoneIndex);
		const anm::Transform& BoneLS = InPose->GetBoneLS(Node.BoneIndex);

		Node.CachedPositionMS = BoneMS.Position;
		Node.CachedPositionLS = BoneLS.Position;

		uint16 ParentBoneIndex = Skeleton->GetParentBoneIndices()[Node.BoneIndex];

		if (ParentBoneIndex != NO_INDEX)
		{
			const anm::Transform& ParentBoneMS = InPose->GetBoneMS(ParentBoneIndex);

			Node.CachedDirectionMS = BoneMS.Position - ParentBoneMS.Position;

			if (mm::Vec3::IsNearlyZero(Node.CachedDirectionMS))
			{
				Node.CachedDirectionMS = -mm::Vec3::UnitY;
			}
			else
			{
				Node.CachedDirectionMS = mm::Vec3::Normalize(Node.CachedDirectionMS);
			}
		}
		else
		{
			Node.CachedDirectionMS = -mm::Vec3::UnitY;
		}
	}
}

void skd::Solver::BlendNodes(float InDeltaTime)
{
	float BlendAlpha = 1.0f - mm::Math::Pow(1.0f - BlendWeight, InDeltaTime * skd::FRAME_RATE);

	for (uint32 i = 0; i < Nodes.GetSize(); ++i)
	{
		skd::Node& Node = Nodes[i];

		Node.NewPositionMS = mm::Vec3::Lerp(Node.NewPositionMS, Node.CachedPositionMS, BlendAlpha);
	}
}

void skd::Solver::ApplyPose(anm::Pose* InPose)
{
	const anm::Skeleton* Skeleton = InPose->GetSkeleton();

	for (uint32 i = 1; i < Nodes.GetSize(); ++i)
	{
		skd::Node& Node = Nodes[i];

		anm::Transform BoneMS = InPose->GetBoneMS(Node.BoneIndex);

		BoneMS.Position = Node.NewPositionMS;

		uint16 ParentBoneIndex = Skeleton->GetParentBoneIndices()[Node.BoneIndex];

		if (ParentBoneIndex != NO_INDEX)
		{
			const anm::Transform& ParentBoneMS = InPose->GetBoneMS(ParentBoneIndex);
			mm::Vec3 DirectionMS = Node.NewPositionMS - ParentBoneMS.Position;

			if (mm::Vec3::IsNearlyZero(DirectionMS))
			{
				DirectionMS = Node.CachedDirectionMS;
			}
			else
			{
				DirectionMS = mm::Vec3::Normalize(DirectionMS);
			}

			BoneMS.Rotation = mm::Quat::Mul(BoneMS.Rotation, anm::Util::CalcShortestRotation(Node.CachedDirectionMS, DirectionMS));
			Node.RotationMS = BoneMS.Rotation;
		}

		InPose->SetBoneMS(Node.BoneIndex, BoneMS, false);
	}
}

void skd::Solver::WriteBackNodes(anm::Pose* InPose)
{
	const anm::Skeleton* Skeleton = InPose->GetSkeleton();

	for (uint32 i = 0; i < Nodes.GetSize(); ++i)
	{
		skd::Node& Node = Nodes[i];

		Node.PrevPositionMS = Node.PositionMS;
		Node.PositionMS = Node.NewPositionMS;

		uint16 ParentBoneIndex = Skeleton->GetParentBoneIndices()[Node.BoneIndex];

		if (ParentBoneIndex != NO_INDEX)
		{
			const anm::Transform& ParentBoneMS = InPose->GetBoneMS(ParentBoneIndex);

			Node.ParentPositionMS = ParentBoneMS.Position;
			Node.ParentRotationMS = ParentBoneMS.Rotation;
		}
	}
}

const skd::ResSolver* skd::Solver::GetResSolver() const
{
	return ResSolver;
}

uint32 skd::Solver::GetIndex() const
{
	return Index;
}

uint32 skd::Solver::GetNodeCount() const
{
	return Nodes.GetSize();
}

const skd::Node& skd::Solver::GetNode(uint32 InIndex) const
{
	return Nodes[InIndex];
}

bool skd::Solver::IsPoseJump(float InDeltaTime) const
{
	for (uint32 i = 0; i < Nodes.GetSize(); ++i)
	{
		const skd::Node& Node = Nodes[i];

		if (ResSolver->Nodes[i].Flags & skd::ResNodeFlag_Fixed)
		{
			float Distance = mm::Vec3::Distance(Node.PositionMS, Node.NewPositionMS);
			float PrevDistance = mm::Vec3::Distance(Node.PrevPositionMS, Node.PositionMS);

			if (Distance > 0.01f and Distance / InDeltaTime > (PrevDistance / PrevDeltaTime) * 4.0f)
			{
				return true;
			}
		}
	}

	return false;
}
