#include "TranslateIkSolver.h"

#include "anm/Pose.h"
#include "anm/Skeleton.h"

fw::TranslateIkSolver* fw::TranslateIkSolver::Create(uint16 InBoneIndex, fw::ReferenceFrame* InFrame, anm::Pose* InPose)
{
	fw::TranslateIkSolver* Solver = mm::New<fw::TranslateIkSolver>(MM_TAG_ALLOC(fw::Mem_Proc));

	if (not Solver->Setup(InBoneIndex, InFrame, InPose))
	{
		mm::SafeRelease(Solver);
	}

	return Solver;
}

fw::TranslateIkSolver::TranslateIkSolver()
{
}

fw::TranslateIkSolver::~TranslateIkSolver()
{
}

void fw::TranslateIkSolver::CalcIk(const fw::UpdateInfo& InUpdateInfo)
{
	if (not Pose)
	{
		return;
	}

	Pose->SetPositionMS(BoneIndex, Pose->GetPositionMS(BoneIndex) + (Target * FadeAlpha), true);
}

bool fw::TranslateIkSolver::Setup(uint16 InBoneIndex, fw::ReferenceFrame* InFrame, anm::Pose* InPose)
{
	Bind(InFrame, InPose);

	if (InBoneIndex == NO_INDEX)
	{
		return false;
	}

	BoneIndex = InBoneIndex;

	return true;
}

void fw::TranslateIkSolver::SetTarget(const mm::Vec3& InTranslation)
{
	Target = InTranslation;
}
