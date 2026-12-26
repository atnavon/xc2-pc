#include "SlopeGroundIkSolver.h"

#include "FootIkSolver.h"
#include "IGroundIkInterface.h"

#include "anm/Pose.h"

fw::SlopeGroundIkSolver* fw::SlopeGroundIkSolver::Create(const fw::SlopeGroundIkSolverDesc& InDesc, fw::ReferenceFrame* InFrame, anm::Pose* InPose, fw::IGroundIKInterface* InGroundInterface)
{
	fw::SlopeGroundIkSolver* Solver = mm::New<fw::SlopeGroundIkSolver>(MM_TAG_ALLOC(fw::Mem_Proc));

	if (not Solver->Setup(InDesc, InFrame, InPose, InGroundInterface))
	{
		mm::SafeRelease(Solver);
	}

	return Solver;
}

fw::SlopeGroundIkSolver::SlopeGroundIkSolver()
{
}

fw::SlopeGroundIkSolver::~SlopeGroundIkSolver()
{
}

void fw::SlopeGroundIkSolver::Solve(const fw::UpdateInfo& InUpdateInfo)
{
	if (not GroundInterface)
	{
		return;
	}

	const mm::Plane* GroundPlane = GroundInterface->IGroundIKInterface_GetPlane();

	if (GroundPlane and bSlopeIk)
	{
		mm::Quat FrameRotation = Frame->GetSyncedWorldRotation();
		mm::Vec3 GroundUp = mm::Plane::GetNormal(*GroundPlane);
		mm::Vec3 GroundSide = mm::Vec3::Cross(mm::Vec3::UnitY, GroundUp);
		mm::Vec3 TargetAxis;

		if (mm::Vec3::IsNearlyZero(GroundSide))
		{
			TargetAxis = mm::Vec3::UnitX;
		}
		else
		{
			TargetAxis = mm::Vec3::Normalize(mm::Quat::InverseRotate(mm::Quat::Normalize(FrameRotation), GroundSide));
		}

		float TargetAngle = mm::Vec3::Angle(GroundUp, mm::Vec3::UnitY);
		mm::Quat TargetRotation = mm::Quat::NormalAngle(TargetAxis, TargetAngle);
		mm::Vec3 CurUp = mm::Quat::Rotate(SlopeRotation, mm::Vec3::UnitY);
		mm::Vec3 TargetUp = mm::Quat::Rotate(TargetRotation, mm::Vec3::UnitY);
		mm::Vec3 TargetAngles = mm::Quat::ToYawPitchRoll(TargetRotation);
		float TargetPitch = mm::Math::Clamp(TargetAngles.X, -Desc.PitchLimit, Desc.PitchLimit);
		float TargetRoll = mm::Math::Clamp(TargetAngles.Z, -Desc.RollLimit, Desc.RollLimit);
		float DiffAngle = mm::Vec3::Angle(CurUp, TargetUp);
		float Gain = mm::Math::LerpStable(Desc.NearGain, Desc.FarGain, mm::Math::Min(mm::Math::Abs(DiffAngle) / MM_HALF_PI, 1.0f));

		SlopeRotation = CalcRotation(SlopeRotation, mm::Quat::RollPitchYaw(mm::Vec3(TargetPitch, 0.0f, TargetRoll)), Gain * InUpdateInfo.ElapsedGameTime);
	}
	else if (not mm::Quat::IsNearlyEqual(SlopeRotation, mm::Quat::Identity))
	{
		SlopeRotation = CalcRotation(SlopeRotation, mm::Quat::Identity, Desc.OffGain * InUpdateInfo.ElapsedGameTime);
	}

	Pose->SetRotationMS(0, mm::Quat::Mul(SlopeRotation, Pose->GetRotationMS(0)), true);

	for (fw::FootIkSolver* Solver : FootSolvers)
	{
		if (Solver)
		{
			Solver->SetSlopeRotation(SlopeRotation);
			Solver->Solve(InUpdateInfo);
		}
	}
}

bool fw::SlopeGroundIkSolver::Setup(const fw::SlopeGroundIkSolverDesc& InDesc, fw::ReferenceFrame* InFrame, anm::Pose* InPose, fw::IGroundIKInterface* InGroundInterface)
{
	Bind(InFrame, InPose);

	Desc = InDesc;
	GroundInterface = InGroundInterface;

	FootSolvers.Resize(InDesc.FootCount);

	return true;
}

fw::FootIkSolver* fw::SlopeGroundIkSolver::CreateFoot(uint32 InIndex, const fw::FootIkParams* InParams, uint16 InHipBoneIndex, uint16 InKneeBoneIndex, uint16 InAnkleBoneIndex, bool bInInvertKnee)
{
	if (InIndex >= FootSolvers.GetSize())
	{
		return nullptr;
	}

	fw::FootIkSolverDesc FootSolverDesc;

	FootSolverDesc.HipBoneIndex = InHipBoneIndex;
	FootSolverDesc.KneeBoneIndex = InKneeBoneIndex;
	FootSolverDesc.AnkleBoneIndex = InAnkleBoneIndex;
	FootSolverDesc.bInvertKnee = bInInvertKnee;
	FootSolverDesc.Params = InParams;

	fw::FootIkSolver* Solver = fw::FootIkSolver::Create(FootSolverDesc, Frame, Pose, GroundInterface, InIndex + 1);

	FootSolvers[InIndex] <<= Solver;

	return Solver;
}

mm::Quat fw::SlopeGroundIkSolver::CalcRotation(const mm::Quat& InRotation0, const mm::Quat& InRotation1, float InGain)
{
	mm::Vec3 Up0 = mm::Quat::Rotate(InRotation0, mm::Vec3::UnitY);
	mm::Vec3 Up1 = mm::Quat::Rotate(InRotation1, mm::Vec3::UnitY);
	float Angle = mm::Vec3::Angle(Up0, Up1);
	float Alpha;

	if (Angle > FLT_EPSILON)
	{
		Alpha = mm::Math::Sat(InGain / Angle);
	}
	else
	{
		Alpha = 1.0f;
	}

	return mm::Quat::Normalize(mm::Quat::SlerpShortest(InRotation0, InRotation1, Alpha));
}

void fw::SlopeGroundIkSolver::SetEnableFootIk(bool bInEnable)
{
	bFootIk = bInEnable;

	for (fw::FootIkSolver* Solver : FootSolvers)
	{
		if (Solver)
		{
			Solver->SetEnable(bInEnable);
		}
	}
}

void fw::SlopeGroundIkSolver::SetEnableSlopeIk(bool bInEnable)
{
	bSlopeIk = bInEnable;
}
