#pragma once

#include "skd.h"

#include "mm/BinaryArray.h"
#include "mm/BinaryRefObj.h"

MM_NAMESPACE(skd)

enum ResCollisionType : uint32
{
	ResCollisionType_Sphere,
	ResCollisionType_Capsule,
	ResCollisionType_Plane,
};

struct ResCollision
{
	skd::ResCollisionType Type;
	const char* Name;
	const char* BindJointName;
	uint32 Group;
	mm::Vec3 Position;
	mm::Quat Rotation;
};

struct ResCollisionSphere : ResCollision
{
	float Radius;
};

struct ResCollisionCapsule : ResCollision
{
	float Radius;
	float Height;
};

struct ResCollisionPlane : ResCollision
{
};

struct ResCollisionArray
{
	mm::BinaryArray<skd::ResCollisionSphere> Spheres;
	mm::BinaryArray<skd::ResCollisionCapsule> Capsules;
	mm::BinaryArray<skd::ResCollisionPlane> Planes;
};

enum ResNodeFlags : uint16
{
	ResNodeFlag_None = 0x0,
	ResNodeFlag_Fixed = 0x1,
};

struct ResNode
{
	const char* Name;
	const char* BindJointName;
	float RestoreMS;
	float RestoreLS;
	float Damping;
	float PowerGain;
	float Mass;
	skd::ResNodeFlags Flags;
};

struct ResNodeCollision
{
	uint16 BindNodeIndex0;
	uint16 BindNodeIndex1;
	float BindWeight;
	float Radius;
	uint32 GroupMask;
};

struct ResConstraint
{
	const char* Name;
	float Distance;
	uint16 BindNodeIndex0;
	uint16 BindNodeIndex1;
};

enum ResStickConstraintFlags : uint32
{
	ResStickConstraintFlag_None = 0x0,
	ResStickConstraintFlag_Limit = 0x1,
};

struct ResStickConstraint : ResConstraint
{
	float Angle;
	skd::ResStickConstraintFlags Flags;
};

struct ResSpringConstraint : ResConstraint
{
	float Spring;
	float ExtendMax;
	float ShrinkMax;
};

enum ResHingeConstraintFlags : uint32
{
	ResHingeConstraintFlag_None = 0x0,
	ResHingeConstraintFlag_Limit = 0x1,
};

struct ResHingeConstraint : ResConstraint
{
	mm::Vec3 Axis;
	float Angle;
	skd::ResHingeConstraintFlags Flags;
};

struct ResSolver
{
	const char* Name;
	mm::BinaryArray<skd::ResNode> Nodes;
	mm::BinaryArray<skd::ResNodeCollision> NodeCollisions;
	mm::BinaryArray<skd::ResStickConstraint> StickConstraints;
	mm::BinaryArray<skd::ResSpringConstraint> SpringConstraints;
	mm::BinaryArray<skd::ResHingeConstraint> HingeConstraints;
};

struct ResSolverArray
{
	mm::BinaryArray<skd::ResSolver> Solvers;
};

class ResDynamics : public mm::BinaryRefObj
{
public:
	static skd::ResDynamics* Import(const void* InBinData);

	explicit ResDynamics(mm::BinarySerialize);
	virtual ~ResDynamics() override;
	const skd::ResCollisionArray* GetCollisionArray() const;
	const skd::ResSolverArray* GetSolverArray() const;

private:
	skd::ResCollisionArray* CollisionArray;
	skd::ResSolverArray* SolverArray;
};

MM_NAMESPACE_END()
