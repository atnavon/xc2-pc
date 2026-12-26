#include "IkSolver.h"

#include "anm/Pose.h"

fw::IkSolver::IkSolver()
	: mm::RefObj(fw::Mem_Proc)
{
}

fw::IkSolver::~IkSolver()
{
	Unbind();
}

void fw::IkSolver::Bind(fw::ReferenceFrame* InFrame, anm::Pose* InPose)
{
	Frame = InFrame;

	Pose = InPose;
	Pose->AddRef();
}

void fw::IkSolver::Unbind()
{
	mm::SafeRelease(Frame);
	mm::SafeRelease(Pose);
}
