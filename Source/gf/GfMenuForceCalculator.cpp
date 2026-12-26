#include "GfMenuForceCalculator.h"

#include "skd/ResDynamics.h"
#include "skd/Solver.h"

GfMenuForceCalculator* GfMenuForceCalculator::Create()
{
	return mm::New<GfMenuForceCalculator>(MM_TAG_ALLOC(fw::Mem_Proc));
}

GfMenuForceCalculator::GfMenuForceCalculator()
	: fw::DynamicsForceCalculator(fw::Mem_Proc)
{
}

GfMenuForceCalculator::~GfMenuForceCalculator()
{
}

void GfMenuForceCalculator::AddForces(float InDeltaTime, const skd::Solver& InSolver, mm::Vec3* OutForces)
{
	if (InSolver.GetIndex() == 0)
	{
		ElapsedTime += InDeltaTime;
	}

	mm::Vec3 Force = mm::Vec3::Zero;

	if (ElapsedTime >= 1.0f and ElapsedTime < 10.0f)
	{
		Force.Z = mm::Math::Sin(((ElapsedTime - 1.0f) / 9.0f) * MM_PI2) * 100.0f;
	}

	const skd::ResSolver* ResSolver = InSolver.GetResSolver();

	for (uint32 i = 0; i < InSolver.GetNodeCount(); ++i)
	{
		OutForces[i] = Force * ResSolver->Nodes[i].PowerGain;
	}
}
