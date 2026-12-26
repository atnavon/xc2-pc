#pragma once

#include "skd.h"

#include "mm/Vector.h"

MM_NAMESPACE(skd)

struct Node
{
	mm::Vec3 PositionMS;
	mm::Quat RotationMS;
	mm::Vec3 PrevPositionMS;
	mm::Vec3 ParentPositionMS;
	mm::Quat ParentRotationMS;
	mm::Vec3 NewPositionMS;
	mm::Vec3 Acceleration;
	mm::Vec3 CachedPositionMS;
	mm::Vec3 CachedPositionLS;
	mm::Vec3 CachedDirectionMS;
	uint16 BoneIndex;
};

class Solver : public mm::NoCopy
{
public:
	explicit Solver(const skd::ResSolver* InResSolver, uint32 InIndex, mm::MemHandle InMemHandle);
	~Solver();
	void Initialize(anm::Pose* InPose);
	void SetBlendWeight(float InWeight);
	void Solve(float InDeltaTime, skd::CollisionObject* InCollisionObject, skd::IForceInterface* InForceInterface, anm::Pose* InPose, uint32 InCollisionIterCount);
	void NotifyMovement(const anm::Transform& InTransform);
	void Integrate(float InDeltaTime);
	void AddForceRestore();
	void AddForceSpring();
	void ApplyForce();
	void ApplySpringConstraints();
	void ApplyHingeConstraints();
	void ApplyStickConstraints();
	void ApplyDistanceConstraint(const skd::ResConstraint* InConstraint);
	void ApplySpringConstraint(const skd::ResSpringConstraint* InConstraint);
	void ApplyConeConstraint(const skd::ResStickConstraint* InConstraint);
	void ApplyHingeConstraint(const skd::ResHingeConstraint* InConstraint);
	void DetectCollision(const skd::CollisionArray& InCollisionArray);
	void DetectCollisionSpheres(const skd::ResNodeCollision* InResNodeCollision, const skd::CollisionArray& InCollisionArray);
	void DetectCollisionCapsules(const skd::ResNodeCollision* InResNodeCollision, const skd::CollisionArray& InCollisionArray);
	void DetectCollisionPlanes(const skd::ResNodeCollision* InResNodeCollision, const skd::CollisionArray& InCollisionArray);
	bool CheckCollisionSphere(const skd::CollisionSphere& InSphere, const mm::Vec3& InCenter, float InRadius, mm::Vec3& OutMTV);
	bool CheckCollisionCapsule(const skd::CollisionCapsule& InCapsule, const mm::Vec3& InCenter, float InRadius, mm::Vec3& OutMTV);
	bool CheckCollisionPlane(const skd::CollisionPlane& InPlane, const mm::Vec3& InCenter, float InRadius, mm::Vec3& OutMTV);
	void CacheNodes(anm::Pose* InPose);
	void BlendNodes(float InDeltaTime);
	void ApplyPose(anm::Pose* InPose);
	void WriteBackNodes(anm::Pose* InPose);
	const skd::ResSolver* GetResSolver() const;
	uint32 GetIndex() const;
	uint32 GetNodeCount() const;
	const skd::Node& GetNode(uint32 InIndex) const;
	bool IsPoseJump(float InDeltaTime) const;

private:
	const skd::ResSolver* ResSolver = nullptr;
	uint32 Index = NO_INDEX;
	float BlendWeight = 0.0f;
	float PrevDeltaTime = 1.0f / skd::FRAME_RATE;
	bool bValid = false;
	mm::Vector<skd::Node> Nodes;
	mm::Vector<mm::Vec3> Forces;
};

MM_NAMESPACE_END()
