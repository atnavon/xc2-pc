#include "LookAtIkSolver.h"

#include "anm/LookAtIkSolver.h"
#include "anm/Pose.h"
#include "anm/Skeleton.h"
#include "anm/Transform.h"

fw::LookAtIkSolver* fw::LookAtIkSolver::Create(const fw::LookAtIkParams* InParams, uint16 InBoneIndex, fw::ReferenceFrame* InFrame, anm::Pose* InPose)
{
	fw::LookAtIkSolver* Solver = mm::New<fw::LookAtIkSolver>(MM_TAG_ALLOC(fw::Mem_Proc));

	if (not Solver->Setup(InParams, InBoneIndex, InFrame, InPose))
	{
		mm::SafeRelease(Solver);
	}

	return Solver;
}

fw::LookAtIkSolver::LookAtIkSolver()
{
}

fw::LookAtIkSolver::~LookAtIkSolver()
{
}

void fw::LookAtIkSolver::OnDisable()
{
	bTargetFade = false;
	TargetFadeStartRotation = mm::Quat::Identity;
	TargetFadeDuration = 0.0f;
	TargetFadeElapsed = 0.0f;
}

void fw::LookAtIkSolver::CalcIk(const fw::UpdateInfo& InUpdateInfo)
{
	if (FadeType != fw::FadeIkType_Out)
	{
		TargetMS = fw::Transform::InverseTransformPos(Frame->GetWorldTransform(), Target);
	}

	mm::Vec3 InputTargetMS = TargetMS;

	if (TargetMS.Y >= 0.0f)
	{
		InputTargetMS.Y *= UpRatio;
	}
	else
	{
		InputTargetMS.Y *= DownRatio;
	}

	anm::Transform BoneMS = Pose->GetBoneMS(BoneIndex);

	anm::LookAtIkSolver::Solve(Limit, InputTargetMS, FadeAlpha, BoneMS, &RangeLimit);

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

		BoneMS.Rotation = mm::Quat::NlerpShortest(TargetFadeStartRotation, BoneMS.Rotation, Alpha);
	}

	Pose->SetBoneMS(BoneIndex, BoneMS, true);
}

bool fw::LookAtIkSolver::Setup(const fw::LookAtIkParams* InParams, uint16 InBoneIndex, fw::ReferenceFrame* InFrame, anm::Pose* InPose)
{
	Bind(InFrame, InPose);

	if (InBoneIndex == NO_INDEX)
	{
		return false;
	}

	BoneIndex = InBoneIndex;

	Limit.ForwardLS = mm::Quat::InverseRotate(Pose->GetRotationMS(BoneIndex), mm::Vec3::UnitZ);
	Limit.LimitAxisMS = mm::Vec3::UnitZ;
	Limit.LimitAngle = MM_PI;

	RangeLimit.UpAxisMS = mm::Vec3::UnitY;
	RangeLimit.AngleUp = mm::Math::DegToRad(InParams->AngleLimitUp);
	RangeLimit.AngleDown = mm::Math::DegToRad(InParams->AngleLimitDown);
	RangeLimit.AngleLeft = mm::Math::DegToRad(InParams->AngleLimitLeft);
	RangeLimit.AngleRight = mm::Math::DegToRad(InParams->AngleLimitRight);

	return true;
}

void fw::LookAtIkSolver::SetTarget(const mm::Vec3& InTarget)
{
	Target = InTarget;
}

void fw::LookAtIkSolver::SetAxisMS(const mm::Vec3& InAxis)
{
	Limit.LimitAxisMS = InAxis;
}

void fw::LookAtIkSolver::SetTargetUpRatio(float InRatio)
{
	UpRatio = InRatio;
}

void fw::LookAtIkSolver::SetTargetDownRatio(float InRatio)
{
	DownRatio = InRatio;
}

void fw::LookAtIkSolver::StartTargetFade(float InDuration)
{
	if (InDuration <= 0.0f)
	{
		return;
	}

	bTargetFade = true;
	TargetFadeStartRotation = Pose->GetRotationMS(BoneIndex);
	TargetFadeDuration = InDuration;
	TargetFadeElapsed = 0.0f;
}
