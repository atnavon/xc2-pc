#include "TranslateLocalIkSolver.h"

#include "anm/Pose.h"

fw::TranslateLocalIkSolver* fw::TranslateLocalIkSolver::Create(uint16 InBoneIndex, fw::ReferenceFrame* InFrame, anm::Pose* InPose)
{
	fw::TranslateLocalIkSolver* Solver = mm::New<fw::TranslateLocalIkSolver>(MM_TAG_ALLOC(fw::Mem_Proc));

	if (not Solver->Setup(InBoneIndex, InFrame, InPose))
	{
		mm::SafeRelease(Solver);
	}

	return Solver;
}

fw::TranslateLocalIkSolver::TranslateLocalIkSolver()
{
}

fw::TranslateLocalIkSolver::~TranslateLocalIkSolver()
{
}

void fw::TranslateLocalIkSolver::CalcIk(const fw::UpdateInfo& InUpdateInfo)
{
	if (not Pose)
	{
		return;
	}

	Pose->SetPositionLS(BoneIndex, Pose->GetPositionLS(BoneIndex) + (Target * FadeAlpha));
}
