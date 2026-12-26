#include "CollisionObject.h"

#include "ResDynamics.h"

#include "anm/Pose.h"
#include "anm/Skeleton.h"
#include "anm/Transform.h"

skd::CollisionObject::CollisionObject(const skd::ResCollisionArray* InResCollisionArray, anm::Pose* InPose, mm::MemHandle InMemHandle)
	: mm::BinaryRefObj(InMemHandle)
{
	Pose = InPose;
	Pose->AddRef();

	CollisionArray.ResCollisionArray = InResCollisionArray;

	const anm::Skeleton* Skeleton = InPose->GetSkeleton();

	CollisionArray.Spheres.Initialize(InMemHandle, InResCollisionArray->Spheres.GetSize());

	for (uint32 i = 0; i < InResCollisionArray->Spheres.GetSize(); ++i)
	{
		const skd::ResCollisionSphere* ResSphere = &InResCollisionArray->Spheres[i];
		skd::CollisionSphere Sphere;

		Sphere.ResSphere = ResSphere;
		Sphere.Position = mm::Vec3::Zero;
		Sphere.BoneIndex = Skeleton->GetBoneIndex(ResSphere->BindJointName);

		if (Sphere.BoneIndex != NO_INDEX)
		{
			CollisionArray.Spheres.Add(Sphere);
		}
	}

	CollisionArray.Capsules.Initialize(InMemHandle, InResCollisionArray->Capsules.GetSize());

	for (uint32 i = 0; i < InResCollisionArray->Capsules.GetSize(); ++i)
	{
		const skd::ResCollisionCapsule* ResCapsule = &InResCollisionArray->Capsules[i];
		skd::CollisionCapsule Capsule;

		Capsule.ResCapsule = ResCapsule;
		Capsule.Position = mm::Vec3::Zero;
		Capsule.Direction = mm::Vec3::Zero;
		Capsule.BoneIndex = Skeleton->GetBoneIndex(ResCapsule->BindJointName);

		if (Capsule.BoneIndex != NO_INDEX)
		{
			CollisionArray.Capsules.Add(Capsule);
		}
	}

	CollisionArray.Planes.Initialize(InMemHandle, InResCollisionArray->Planes.GetSize());

	for (uint32 i = 0; i < InResCollisionArray->Planes.GetSize(); ++i)
	{
		const skd::ResCollisionPlane* ResPlane = &InResCollisionArray->Planes[i];
		skd::CollisionPlane Plane;

		Plane.ResPlane = ResPlane;
		Plane.Plane = mm::Plane::UnitY;
		Plane.Position = mm::Vec3::Zero;
		Plane.Rotation = mm::Quat::Identity;
		Plane.BoneIndex = Skeleton->GetBoneIndex(ResPlane->BindJointName);

		if (Plane.BoneIndex != NO_INDEX)
		{
			CollisionArray.Planes.Add(Plane);
		}
	}
}

skd::CollisionObject::~CollisionObject()
{
	mm::Release(Pose);
}

void skd::CollisionObject::Update()
{
	for (uint32 i = 0; i < CollisionArray.Spheres.GetSize(); ++i)
	{
		skd::CollisionSphere& Sphere = CollisionArray.Spheres[i];
		const skd::ResCollisionSphere* ResSphere = Sphere.ResSphere;

		const anm::Transform& BoneMS = Pose->GetBoneMS(Sphere.BoneIndex);

		Sphere.Position = anm::Transform::TransformPos(BoneMS, ResSphere->Position);
	}

	for (uint32 i = 0; i < CollisionArray.Capsules.GetSize(); ++i)
	{
		skd::CollisionCapsule& Capsule = CollisionArray.Capsules[i];
		const skd::ResCollisionCapsule* ResCapsule = Capsule.ResCapsule;

		const anm::Transform& BoneMS = Pose->GetBoneMS(Capsule.BoneIndex);
		float HalfHeight = ResCapsule->Height * 0.5f;

		Capsule.Direction = mm::Quat::Rotate(anm::Transform::TransformRot(BoneMS, ResCapsule->Rotation), mm::Vec3::UnitY);
		Capsule.Position = anm::Transform::TransformPos(BoneMS, ResCapsule->Position) - (Capsule.Direction * HalfHeight);
	}

	for (uint32 i = 0; i < CollisionArray.Planes.GetSize(); ++i)
	{
		skd::CollisionPlane& Plane = CollisionArray.Planes[i];
		const skd::ResCollisionPlane* ResPlane = Plane.ResPlane;

		const anm::Transform& BoneMS = Pose->GetBoneMS(Plane.BoneIndex);

		Plane.Position = anm::Transform::TransformPos(BoneMS, ResPlane->Position);
		Plane.Rotation = anm::Transform::TransformRot(BoneMS, ResPlane->Rotation);
		Plane.Plane = mm::Plane(Plane.Position, mm::Quat::Rotate(Plane.Rotation, mm::Vec3::UnitY));
	}
}

const skd::CollisionArray& skd::CollisionObject::GetCollisionArray() const
{
	return CollisionArray;
}
