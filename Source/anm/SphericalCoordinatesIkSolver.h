#pragma once

#include "anm.h"

MM_NAMESPACE(anm)

struct SphericalCoordinatesIkSolverLimit
{
	mm::Vec3 ForwardLS;
	mm::Vec3 UpAxisMS;
	float AngleUp;
	float AngleDown;
	float AngleLeft;
	float AngleRight;
	bool bEnableAngleLimit;
};

class SphericalCoordinatesIkSolver : public mm::NoInstance
{
public:
	static void Solve(const anm::SphericalCoordinatesIkSolverLimit& InLimit, const mm::Vec3& InTargetMS, float InWeight, anm::Transform& InOutBoneMS);
};

MM_NAMESPACE_END()
