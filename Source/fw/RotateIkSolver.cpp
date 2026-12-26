#include "RotateIkSolver.h"

#include "anm/Pose.h"
#include "anm/Skeleton.h"

fw::RotateIkSolver* fw::RotateIkSolver::Create(uint16 InBoneIndex, fw::ReferenceFrame* InFrame, anm::Pose* InPose)
{
	fw::RotateIkSolver* Solver = mm::New<fw::RotateIkSolver>(MM_TAG_ALLOC(fw::Mem_Proc));

	if (not Solver->Setup(InBoneIndex, InFrame, InPose))
	{
		mm::SafeRelease(Solver);
	}

	return Solver;
}

fw::RotateIkSolver::RotateIkSolver()
{
}

fw::RotateIkSolver::~RotateIkSolver()
{
}

void fw::RotateIkSolver::CalcIk(const fw::UpdateInfo& InUpdateInfo)
{
	if (not Pose)
	{
		return;
	}

	Pose->SetRotationMS(BoneIndex, mm::Quat::Mul(Pose->GetRotationMS(BoneIndex), mm::Quat::YawPitchRoll(Target * FadeAlpha)), true);
}

bool fw::RotateIkSolver::Setup(uint16 InBoneIndex, fw::ReferenceFrame* InFrame, anm::Pose* InPose)
{
	Bind(InFrame, InPose);

	if (InBoneIndex == NO_INDEX)
	{
		return false;
	}

	BoneIndex = InBoneIndex;

	return true;
}

void fw::RotateIkSolver::SetTarget(const mm::Vec3& InRotation)
{
	Target = InRotation;
}
