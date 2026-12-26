#pragma once

#include "skd.h"

#include "mm/BinaryRefObj.h"
#include "mm/Vector.h"

MM_NAMESPACE(skd)

struct CollisionSphere
{
	const skd::ResCollisionSphere* ResSphere;
	mm::Vec3 Position;
	uint16 BoneIndex;
};

struct CollisionCapsule
{
	const skd::ResCollisionCapsule* ResCapsule;
	mm::Vec3 Position;
	mm::Vec3 Direction;
	uint16 BoneIndex;
};

struct CollisionPlane
{
	const skd::ResCollisionPlane* ResPlane;
	mm::Plane Plane;
	mm::Vec3 Position;
	mm::Quat Rotation;
	uint16 BoneIndex;
};

struct CollisionArray
{
	const skd::ResCollisionArray* ResCollisionArray = nullptr;
	mm::Vector<skd::CollisionSphere> Spheres;
	mm::Vector<skd::CollisionCapsule> Capsules;
	mm::Vector<skd::CollisionPlane> Planes;
};

class CollisionObject : public mm::BinaryRefObj
{
public:
	explicit CollisionObject(const skd::ResCollisionArray* InResCollisionArray, anm::Pose* InPose, mm::MemHandle InMemHandle);
	virtual ~CollisionObject() override;
	void Update();
	const skd::CollisionArray& GetCollisionArray() const;

private:
	anm::Pose* Pose = nullptr;
	skd::CollisionArray CollisionArray;
};

MM_NAMESPACE_END()
