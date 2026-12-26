#include "RotateLocalIkSolver.h"

#include "anm/Pose.h"

fw::RotateLocalIkSolver* fw::RotateLocalIkSolver::Create(uint16 InBoneIndex, fw::ReferenceFrame* InFrame, anm::Pose* InPose)
{
	fw::RotateLocalIkSolver* Solver = mm::New<fw::RotateLocalIkSolver>(MM_TAG_ALLOC(fw::Mem_Proc));

	if (not Solver->Setup(InBoneIndex, InFrame, InPose))
	{
		mm::SafeRelease(Solver);
	}

	return Solver;
}

fw::RotateLocalIkSolver::RotateLocalIkSolver()
{
}

fw::RotateLocalIkSolver::~RotateLocalIkSolver()
{
}

void fw::RotateLocalIkSolver::CalcIk(const fw::UpdateInfo& InUpdateInfo)
{
	if (not Pose)
	{
		return;
	}

	Pose->SetRotationLS(BoneIndex, mm::Quat::Mul(Pose->GetRotationLS(BoneIndex), mm::Quat::YawPitchRoll(Target * FadeAlpha)));
}
