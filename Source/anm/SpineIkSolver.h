#pragma once

#include "anm.h"

MM_NAMESPACE(anm)

struct SpineIkSolverDesc
{
	float ThresholdAngle0 = 0.0f;
	float ThresholdAngle1 = 0.0f;
	float Response0 = 0.1f;
	float Response1 = 0.1f;
	float LimitAngle0 = 1.5f;
	float LimitAngle1 = 1.5f;
};

struct SpineIkSolverInput
{
	mm::Vec3 TargetMS;
	mm::Vec3 LimitAxisMS;
	float Weight0;
	float Weight1;
};

struct SpineIkSolverOutput
{
	bool bChanged0;
	bool bChanged1;
	float Angle0;
	float Angle1;
};

class SpineIkSolver : public mm::NoInstance
{
public:
	static void Solve(const anm::SpineIkSolverDesc& InDesc, const anm::SpineIkSolverInput& InInput, anm::Transform& InOutBone0MS, anm::Transform& InOutBone1MS, anm::SpineIkSolverOutput& OutOutput);
};

MM_NAMESPACE_END()
