#pragma once

#include "anm.h"

MM_NAMESPACE(anm)

struct TwoJointIkSolverDesc
{
	uint16 Bone0Index = NO_INDEX;
	uint16 Bone1Index = NO_INDEX;
	uint16 Bone2Index = NO_INDEX;
	float CosMaxAngle = -1.0f;
	float CosMinAngle = 0.0f;
	mm::Vec3 AxisLS = mm::Vec3::Zero;
	mm::Vec3 OffsetPos = mm::Vec3::Zero;
	mm::Quat OffsetRot = mm::Quat::Identity;
};

struct TwoJointIkSolverInput
{
	mm::Vec3 TargetPos = mm::Vec3::Zero;
	mm::Quat TargetRot = mm::Quat::Identity;
	bool bTranslate = true;
	bool bRotate = true;
	float Alpha0 = 1.0f;
	float Alpha1 = 1.0f;
	float Alpha2 = 1.0f;
};

class TwoJointIkSolver : public mm::NoInstance
{
public:
	static void Solve(const anm::TwoJointIkSolverDesc& InDesc, const anm::TwoJointIkSolverInput& InInput, anm::Pose* InPose);
};

MM_NAMESPACE_END()
