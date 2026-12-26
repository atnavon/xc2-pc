#include "SpineRotateIkSolver.h"

#include "anm/Pose.h"
#include "anm/Transform.h"

fw::SpineRotateIkSolver* fw::SpineRotateIkSolver::Create(const fw::SpineRotateIkParams* InParams, uint16 InBoneIndex0, uint16 InBoneIndex1, fw::ReferenceFrame* InFrame, anm::Pose* InPose)
{
	fw::SpineRotateIkSolver* Solver = mm::New<fw::SpineRotateIkSolver>(MM_TAG_ALLOC(fw::Mem_Proc));

	if (not Solver->Setup(InParams, InBoneIndex0, InBoneIndex1, InFrame, InPose))
	{
		mm::SafeRelease(Solver);
	}

	return Solver;
}

fw::SpineRotateIkSolver::SpineRotateIkSolver()
{
}

fw::SpineRotateIkSolver::~SpineRotateIkSolver()
{
}

void fw::SpineRotateIkSolver::CalcIk(const fw::UpdateInfo& InUpdateInfo)
{
	if (not Pose)
	{
		return;
	}

	float Yaw0 = 0.0f;
	float Pitch0 = 0.0f;

	if (BoneIndex0 != NO_INDEX)
	{
		Pitch0 = mm::Math::Clamp(PitchAngle * Params->Ratio, Params->MinPitch0, Params->MaxPitch0);
		Yaw0 = mm::Math::Clamp(YawAngle * Params->Ratio, Params->MinYaw0, Params->MaxYaw0);

		mm::Quat Rotation = Pose->GetRotationMS(BoneIndex0);

		Rotation = mm::Quat::Mul(Rotation, mm::Quat::YawPitchRoll(mm::Vec3(mm::Math::DegToRad(Pitch0), mm::Math::DegToRad(Yaw0), 0.0f) * FadeAlpha));

		Pose->SetRotationMS(BoneIndex0, Rotation, true);
	}

	if (BoneIndex1 != NO_INDEX)
	{
		float Pitch1 = mm::Math::Clamp(PitchAngle - Pitch0, Params->MinPitch1, Params->MaxPitch1);
		float Yaw1 = mm::Math::Clamp(YawAngle - Yaw0, Params->MinYaw1, Params->MaxYaw1);

		mm::Quat Rotation = Pose->GetRotationMS(BoneIndex1);

		Rotation = mm::Quat::Mul(Rotation, mm::Quat::YawPitchRoll(mm::Vec3(mm::Math::DegToRad(Pitch1), mm::Math::DegToRad(Yaw1), 0.0f) * FadeAlpha));

		Pose->SetRotationMS(BoneIndex1, Rotation, true);
	}
}

bool fw::SpineRotateIkSolver::Setup(const fw::SpineRotateIkParams* InParams, uint16 InBoneIndex0, uint16 InBoneIndex1, fw::ReferenceFrame* InFrame, anm::Pose* InPose)
{
	Bind(InFrame, InPose);

	if (InBoneIndex0 == NO_INDEX and InBoneIndex1 == NO_INDEX)
	{
		return false;
	}

	Params = InParams;
	BoneIndex0 = InBoneIndex0;
	BoneIndex1 = InBoneIndex1;

	return true;
}

void fw::SpineRotateIkSolver::SetAngles(float InPitch, float InYaw)
{
	PitchAngle = InPitch;
	YawAngle = InYaw;
}
