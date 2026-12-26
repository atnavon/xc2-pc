#pragma once

#include "skd.h"

MM_NAMESPACE(skd)

class IForceInterface : public mm::NoCopy
{
public:
	virtual ~IForceInterface() = default;
	virtual void AddForces(float InDeltaTime, const skd::Solver& InSolver, mm::Vec3* OutForces) = 0;
};

MM_NAMESPACE_END()
