#include "SpineIkSolver.h"

#include "anm/Pose.h"
#include "anm/Skeleton.h"
#include "anm/Transform.h"

fw::SpineIkSolver* fw::SpineIkSolver::Create(const fw::SpineIkParams* InParams, uint16 InBoneIndex0, uint16 InBoneIndex1, fw::ReferenceFrame* InFrame, anm::Pose* InPose)
{
	fw::SpineIkSolver* Solver = mm::New<fw::SpineIkSolver>(MM_TAG_ALLOC(fw::Mem_Proc));

	if (not Solver->Setup(InParams, InBoneIndex0, InBoneIndex1, InFrame, InPose))
	{
		mm::SafeRelease(Solver);
	}

	return Solver;
}

fw::SpineIkSolver::SpineIkSolver()
{
}

fw::SpineIkSolver::~SpineIkSolver()
{
}

void fw::SpineIkSolver::OnDisable()
{
	bTargetFade = false;
	TargetFadeStartRotation0 = mm::Quat::Identity;
	TargetFadeStartRotation1 = mm::Quat::Identity;
	TargetFadeDuration = 0.0f;
	TargetFadeElapsed = 0.0f;
}

void fw::SpineIkSolver::CalcIk(const fw::UpdateInfo& InUpdateInfo)
{
	if (FadeType != fw::FadeIkType_Out)
	{
		TargetMS = fw::Transform::InverseTransformPos(Frame->GetWorldTransform(), Target);
	}

	anm::SpineIkSolverInput SolverInput;
	anm::Transform Bone0MS;
	anm::Transform Bone1MS;

	if (BoneIndex0 != NO_INDEX)
	{
		Bone0MS = Pose->GetBoneMS(BoneIndex0);

		SolverInput.Weight0 = FadeAlpha;
	}
	else
	{
		SolverInput.Weight0 = 0.0f;
	}

	if (BoneIndex1 != NO_INDEX)
	{
		Bone1MS = Pose->GetBoneMS(BoneIndex1);

		SolverInput.Weight1 = FadeAlpha;
	}
	else
	{
		SolverInput.Weight1 = 0.0f;
	}

	SolverInput.TargetMS = TargetMS;
	SolverInput.LimitAxisMS = AxisMS;

	anm::SpineIkSolverOutput SolverOutput;

	anm::SpineIkSolver::Solve(SolverDesc, SolverInput, Bone0MS, Bone1MS, SolverOutput);

	if (bTargetFade)
	{
		TargetFadeElapsed += InUpdateInfo.ElapsedGameTime;

		float TargetFadeAlpha;

		if (TargetFadeElapsed >= TargetFadeDuration)
		{
			bTargetFade = false;

			TargetFadeAlpha = 1.0f;
		}
		else
		{
			TargetFadeAlpha = TargetFadeElapsed / TargetFadeDuration;
		}

		float Alpha = CalcBezier(TargetFadeAlpha, 0.0f, 1.0f);

		if (BoneIndex0 != NO_INDEX)
		{
			Bone0MS.Rotation = mm::Quat::NlerpShortest(TargetFadeStartRotation0, Bone0MS.Rotation, Alpha);

			SolverOutput.bChanged0 = true;
		}

		if (BoneIndex1 != NO_INDEX)
		{
			Bone1MS.Rotation = mm::Quat::NlerpShortest(TargetFadeStartRotation1, Bone1MS.Rotation, Alpha);

			SolverOutput.bChanged1 = true;
		}
	}

	if (SolverOutput.bChanged0 and SolverOutput.bChanged1)
	{
		Pose->SetBoneMS(BoneIndex0, Bone0MS, false);
		Pose->SetBoneMS(BoneIndex1, Bone1MS, true);
	}
	else if (SolverOutput.bChanged0)
	{
		Pose->SetBoneMS(BoneIndex0, Bone0MS, true);
	}
	else if (SolverOutput.bChanged1)
	{
		Pose->SetBoneMS(BoneIndex1, Bone1MS, true);
	}
}

bool fw::SpineIkSolver::Setup(const fw::SpineIkParams* InParams, uint16 InBoneIndex0, uint16 InBoneIndex1, fw::ReferenceFrame* InFrame, anm::Pose* InPose)
{
	Bind(InFrame, InPose);

	if (InBoneIndex0 == NO_INDEX and InBoneIndex1 == NO_INDEX)
	{
		return false;
	}

	BoneIndex0 = InBoneIndex0;
	BoneIndex1 = InBoneIndex1;
	SolverDesc.ThresholdAngle0 = mm::Math::DegToRad(InParams->ThresholdAngle0);
	SolverDesc.ThresholdAngle1 = mm::Math::DegToRad(InParams->ThresholdAngle1);
	SolverDesc.Response0 = InParams->Response0;
	SolverDesc.Response1 = InParams->Response1;
	SolverDesc.LimitAngle0 = mm::Math::DegToRad(InParams->LimitAngle0);
	SolverDesc.LimitAngle1 = mm::Math::DegToRad(InParams->LimitAngle1);

	return true;
}

void fw::SpineIkSolver::SetTarget(const mm::Vec3& InTarget)
{
	Target = InTarget;
}

void fw::SpineIkSolver::SetAxisMS(const mm::Vec3& InAxis)
{
	AxisMS = InAxis;
}

void fw::SpineIkSolver::StartTargetFade(float InDuration)
{
	if (InDuration <= 0.0f)
	{
		return;
	}

	bTargetFade = true;

	if (BoneIndex0 != NO_INDEX)
	{
		TargetFadeStartRotation0 = Pose->GetRotationMS(BoneIndex0);
	}

	if (BoneIndex1 != NO_INDEX)
	{
		TargetFadeStartRotation1 = Pose->GetRotationMS(BoneIndex1);
	}

	TargetFadeDuration = InDuration;
	TargetFadeElapsed = 0.0f;
}
