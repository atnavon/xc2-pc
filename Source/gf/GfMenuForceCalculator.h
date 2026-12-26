#pragma once

#include "gf.h"

#include "fw/DynamicsForceCalculator.h"

#include "mm/RTTI.h"

MM_NAMESPACE(gf)

class GfMenuForceCalculator : public fw::DynamicsForceCalculator
{
public:
	MM_RTTI_CHILD(GfMenuForceCalculator, fw::DynamicsForceCalculator);

	static GfMenuForceCalculator* Create();

	GfMenuForceCalculator();
	virtual ~GfMenuForceCalculator() override;
	virtual void AddForces(float InDeltaTime, const skd::Solver& InSolver, mm::Vec3* OutForces) override;

private:
	float ElapsedTime = 0.0f;
};

MM_NAMESPACE_END()
