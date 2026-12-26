#include "BlowRotateIkSolver.h"

#include "anm/Pose.h"
#include "anm/Transform.h"

fw::BlowRotateIkSolver* fw::BlowRotateIkSolver::Create(uint16 InBoneIndex, fw::ReferenceFrame* InFrame, anm::Pose* InPose)
{
	fw::BlowRotateIkSolver* Solver = mm::New<fw::BlowRotateIkSolver>(MM_TAG_ALLOC(fw::Mem_Proc));

	if (not Solver->Setup(InBoneIndex, InFrame, InPose))
	{
		mm::SafeRelease(Solver);
	}

	return Solver;
}

fw::BlowRotateIkSolver::BlowRotateIkSolver()
{
}

fw::BlowRotateIkSolver::~BlowRotateIkSolver()
{
}

void fw::BlowRotateIkSolver::CalcIk(const fw::UpdateInfo& InUpdateInfo)
{
	if (not Pose)
	{
		return;
	}

	anm::Transform BoneMS = Pose->GetBoneMS(BoneIndex);

	BoneMS.Rotation = mm::Quat::SlerpShortest(BoneMS.Rotation, mm::Quat::Mul(Rotation, BoneMS.Rotation), FadeAlpha);

	Pose->SetBoneMS(BoneIndex, BoneMS, true);
}

bool fw::BlowRotateIkSolver::Setup(uint16 InBoneIndex, fw::ReferenceFrame* InFrame, anm::Pose* InPose)
{
	Bind(InFrame, InPose);

	if (InBoneIndex == NO_INDEX)
	{
		return false;
	}

	BoneIndex = InBoneIndex;

	return true;
}

void fw::BlowRotateIkSolver::SetRotation(const mm::Quat& InRotation)
{
	Rotation = InRotation;
}
