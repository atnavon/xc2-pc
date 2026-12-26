#pragma once

#include "anm.h"

MM_NAMESPACE(anm)

struct LookAtIkSolverLimit
{
	mm::Vec3 ForwardLS;
	mm::Vec3 LimitAxisMS;
	float LimitAngle;
};

struct LookAtIkSolverRangeLimit
{
	float AngleUp;
	float AngleDown;
	float AngleLeft;
	float AngleRight;
	mm::Vec3 UpAxisMS;
};

class LookAtIkSolver : public mm::NoInstance
{
public:
	static void Solve(const anm::LookAtIkSolverLimit& InLimit, const mm::Vec3& InTargetMS, float InWeight, anm::Transform& InOutBoneMS, const anm::LookAtIkSolverRangeLimit* InRangeLimit);
};

MM_NAMESPACE_END()
