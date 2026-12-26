#include "WindForceCalculator.h"

#include "ReferenceFrame.h"
#include "WindProbe.h"

#include "skd/ResDynamics.h"
#include "skd/Solver.h"

#include "wnd/LocalWind.h"
#include "wnd/Probe.h"

fw::WindForceCalculator* fw::WindForceCalculator::Create()
{
	return mm::New<fw::WindForceCalculator>(MM_TAG_ALLOC(fw::Mem_Proc), fw::Mem_Proc);
}

fw::WindForceCalculator::WindForceCalculator(mm::MemHandle InMemHandle)
	: fw::DynamicsForceCalculator(InMemHandle)
{
}

fw::WindForceCalculator::~WindForceCalculator()
{
}

void fw::WindForceCalculator::AddForces(float InDeltaTime, const skd::Solver& InSolver, mm::Vec3* OutForces)
{
	if (not WindProbe)
	{
		return;
	}

	fw::ReferenceFrame* Frame = WindProbe->GetFrame();

	if (not Frame)
	{
		return;
	}

	wnd::Probe* Probe = WindProbe->GetProbe();

	if (not Probe)
	{
		return;
	}

	if (not Probe->GetGlobalWind())
	{
		return;
	}

	const skd::ResSolver* ResSolver = InSolver.GetResSolver();
	mm::Vec3 GlobalWindForce = mm::Quat::InverseRotate(Frame->GetWorldRotation(), Probe->GetWindForce(InSolver.GetIndex()));

	for (uint32 i = 0; i < InSolver.GetNodeCount(); ++i)
	{
		OutForces[i] = GlobalWindForce * ResSolver->Nodes[i].PowerGain * Gain;
	}

	for (uint32 i = 0; i < InSolver.GetNodeCount(); ++i)
	{
		for (const wnd::LocalWind* LocalWind : Probe->GetLocalWindHitCache())
		{
			mm::Vec3 NodePosition = fw::Transform::TransformPos(Frame->GetWorldTransform(), InSolver.GetNode(i).PositionMS);
			mm::Vec3 LocalWindForce = mm::Quat::InverseRotate(Frame->GetWorldRotation(), LocalWind->CalcWindForce(NodePosition));

			OutForces[i] += LocalWindForce * ResSolver->Nodes[i].PowerGain * Gain;
		}
	}
}

void fw::WindForceCalculator::BindProbe(fw::WindProbe* InProbe)
{
	WindProbe = InProbe;
}

void fw::WindForceCalculator::UnbindProbe()
{
	mm::SafeRelease(WindProbe);
}
