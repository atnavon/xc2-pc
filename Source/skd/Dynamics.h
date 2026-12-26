#pragma once

#include "skd.h"

#include "mm/BinaryArray.h"
#include "mm/BinaryRefObj.h"
#include "mm/Vector.h"

MM_NAMESPACE(skd)

class Dynamics : public mm::BinaryRefObj
{
public:
	explicit Dynamics(const skd::ResSolverArray* InResSolverArray, skd::CollisionObject* InCollisionObject, anm::Pose* InPose, skd::IForceInterface* InForceInterface, mm::MemHandle InMemHandle);
	virtual ~Dynamics() override;
	void Update(float InDeltaTime);
	void Reset();
	void NotifyMovement(float InDeltaTime, const mm::Vec3& InNewTranslation, const mm::Quat& InNewRotation, const mm::Vec3& InPrevTranslation, const mm::Quat& InPrevRotation);
	void CreateSolvers();
	void DestroySolvers();
	void SetBlendWeight(float InWeight);
	void SetCollisionIterCount(uint32 InIterCount);
	void SetMovementDistanceLimit(float InLimit);
	void SetMovementAngleLimit(float InLimit);
	anm::Pose* GetPose();

private:
	const skd::ResSolverArray* ResSolverArray = nullptr;
	anm::Pose* Pose = nullptr;
	skd::CollisionObject* CollisionObject = nullptr;
	skd::IForceInterface* ForceInterface = nullptr;
	mm::Vector<skd::Solver*> Solvers;
	uint32 CollisionIterCount = 6;
	float MovementDistanceLimit = 0.1f;
	float MovementAngleLimit = 0.0f;
};

MM_NAMESPACE_END()
