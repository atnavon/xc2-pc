#include "AnimIkResolver.h"

#include "IkSolver.h"

#include "mm/Vector.h"

fw::AnimIkResolver::AnimIkResolver()
{
}

fw::AnimIkResolver::~AnimIkResolver()
{
}

void fw::AnimIkResolver::Initialize(mm::MemHandle InMemHandle, uint32 InSolverCount)
{
	Solvers.Initialize(InMemHandle, InSolverCount);
	Solvers.Resize(InSolverCount);
}

void fw::AnimIkResolver::Finalize()
{
	Solvers.Finalize();
}

void fw::AnimIkResolver::SetSolver(uint32 InIndex, fw::IkSolver* InSolver)
{
	Solvers[InIndex] = InSolver;
}

fw::IkSolver* fw::AnimIkResolver::GetSolver(uint32 InIndex) const
{
	return Solvers[InIndex];
}

void fw::AnimIkResolver::Resolve(const fw::UpdateInfo& InUpdateInfo)
{
	for (uint32 i = 0; i < Solvers.GetSize(); ++i)
	{
		if (Solvers[i])
		{
			Solvers[i]->Solve(InUpdateInfo);
		}
	}
}
