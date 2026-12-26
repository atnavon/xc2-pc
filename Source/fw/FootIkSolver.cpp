#include "FootIkSolver.h"

#include "IGroundIkInterface.h"

#include "anm/FootIkSolver.h"
#include "anm/Pose.h"
#include "anm/Transform.h"

fw::FootIkSolver* fw::FootIkSolver::Create(const fw::FootIkSolverDesc& InDesc, fw::ReferenceFrame* InFrame, anm::Pose* InPose, fw::IGroundIKInterface* InGroundInterface, uint32 InGroundIndex)
{
	fw::FootIkSolver* Solver = mm::New<fw::FootIkSolver>(MM_TAG_ALLOC(fw::Mem_Proc));

	if (not Solver->Setup(InDesc, InFrame, InPose, InGroundInterface, InGroundIndex))
	{
		mm::SafeRelease(Solver);
	}

	return Solver;
}

fw::FootIkSolver::FootIkSolver()
{
}

fw::FootIkSolver::~FootIkSolver()
{
	mm::SafeRelease(Solver);
}

void fw::FootIkSolver::Solve(const fw::UpdateInfo& InUpdateInfo)
{
	anm::FootIkSolverInput SolverInput;

	SolverInput.WorldTransform = anm::Transform(Frame->GetWorldPosition(), Frame->GetWorldRotation(), mm::Vec3::One);
	SolverInput.RaycastInterface = this;
	SolverInput.bEnablePlacement = Flags.Test(fw::FootIkSolverFlag_Enable);
	SolverInput.SlopeNormalMS = mm::Quat::Rotate(SlopeRotation, mm::Vec3::UnitY);
	SolverInput.RaycastUp = GetRaycastUp();
	SolverInput.RaycastDown = GetRaycastDown();
	SolverInput.DownOffset = DownOffset;
	SolverInput.OnOffGain = mm::Math::RateAlpha(SolverInput.OnOffGain, ml::TimeToFrame(InUpdateInfo.ElapsedRealTime));

	anm::FootIkSolverOutput SolverOutput;

	Solver->Solve(SolverInput, SolverOutput, Pose);
}

bool fw::FootIkSolver::CastRay(const mm::Vec3& InStartPos, const mm::Vec3& InEndPos, mm::Vec3& OutPosition, mm::Vec3& OutNormal)
{
	if (GroundInterface)
	{
		if (const mm::Plane* Plane = GroundInterface->IGroundIKInterface_GetPlane(GroundIndex))
		{
			float StartDistance = mm::Plane::Distance(*Plane, InStartPos);

			if (StartDistance >= 0.0f)
			{
				float EndDistance = mm::Plane::Distance(*Plane, InEndPos);

				if (EndDistance <= 0.0f)
				{
					float Slope = mm::Math::Abs(mm::Plane::Dot(*Plane, InEndPos - InStartPos));
					float Alpha;

					if (Slope > FLT_EPSILON)
					{
						Alpha = mm::Math::Abs(StartDistance) / Slope;
					}
					else
					{
						Alpha = 0.0f;
					}

					OutPosition = mm::Vec3::Lerp(InStartPos, InEndPos, Alpha);
					OutNormal = mm::Plane::GetNormal(*Plane);

					return true;
				}
			}
		}
	}

	return false;
}

bool fw::FootIkSolver::Setup(const fw::FootIkSolverDesc& InDesc, fw::ReferenceFrame* InFrame, anm::Pose* InPose, fw::IGroundIKInterface* InGroundInterface, uint32 InGroundIndex)
{
	Bind(InFrame, InPose);

	if (InDesc.HipBoneIndex == NO_INDEX or InDesc.KneeBoneIndex == NO_INDEX or InDesc.AnkleBoneIndex == NO_INDEX)
	{
		return false;
	}

	Desc = InDesc;
	GroundInterface = InGroundInterface;
	GroundIndex = InGroundIndex;

	anm::FootIkSolverDesc SolverDesc;
	const anm::Skeleton* Skeleton = InPose->GetSkeleton();

	SolverDesc.Skeleton = Skeleton;
	SolverDesc.HipBoneIndex = InDesc.HipBoneIndex;
	SolverDesc.KneeBoneIndex = InDesc.KneeBoneIndex;
	SolverDesc.AnkleBoneIndex = InDesc.AnkleBoneIndex;

	const anm::Transform& AnkleTransform = Pose->GetBoneMS(SolverDesc.AnkleBoneIndex);
	const mm::Quat& KneeRotation = Pose->GetRotationMS(SolverDesc.KneeBoneIndex);

	SolverDesc.KneeAxisLS = mm::Vec3::Normalize(mm::Quat::InverseRotate(KneeRotation, mm::Vec3::UnitX));

	if (InDesc.bInvertKnee)
	{
		SolverDesc.KneeAxisLS = -SolverDesc.KneeAxisLS;
	}

	SolverDesc.CosMaxKneeAngle = mm::Math::Cos(mm::Math::DegToRad(InDesc.KneeAngleMax));
	SolverDesc.CosMinKneeAngle = mm::Math::Cos(mm::Math::DegToRad(InDesc.KneeAngleMin));
	SolverDesc.MinAnkleHeightMS = AnkleTransform.Position.Y - 0.05f;

	if (InDesc.Params)
	{
		SolverDesc.MaxAnkleHeightMS = InDesc.Params->MaxAngleHeight;
		SolverDesc.RaisedAnkleHeightMS = SolverDesc.MinAnkleHeightMS + InDesc.Params->RaisedAnkleOffset;
		SolverDesc.PlantedAnkleHeightMS = SolverDesc.MinAnkleHeightMS + InDesc.Params->PlantedAnkleOffset;
	}

	SolverDesc.ForwardOffsetLS = mm::Quat::InverseRotate(AnkleTransform.Rotation, mm::Vec3(0.0f, 0.0f, Desc.FootLength));

	Solver = anm::FootIkSolver::Create(SolverDesc, fw::Mem_Proc);

	return true;
}

void fw::FootIkSolver::SetEnable(bool bInEnable)
{
	if (bInEnable)
	{
		Flags.Set(fw::FootIkSolverFlag_Enable);
	}
	else
	{
		Flags.Clear(fw::FootIkSolverFlag_Enable);
	}
}

void fw::FootIkSolver::SetDownOffset(float InDownOffset)
{
	DownOffset = InDownOffset;
}

void fw::FootIkSolver::SetSlopeRotation(const mm::Quat& InRotation)
{
	SlopeRotation = InRotation;
}

void fw::FootIkSolver::OverrideRaycastDown(float InDistance)
{
	Flags.Set(fw::FootIkSolverFlag_RaycastDownOverride);
	RaycastDownOverride = InDistance;
}

void fw::FootIkSolver::OverrideRaycastUp(float InDistance)
{
	Flags.Set(fw::FootIkSolverFlag_RaycastUpOverride);
	RaycastUpOverride = InDistance;
}

void fw::FootIkSolver::ResetRaycastDown()
{
	Flags.Clear(fw::FootIkSolverFlag_RaycastDownOverride);
}

void fw::FootIkSolver::ResetRaycastUp()
{
	Flags.Clear(fw::FootIkSolverFlag_RaycastUpOverride);
}

float fw::FootIkSolver::GetRaycastUp() const
{
	if (Flags.Test(fw::FootIkSolverFlag_RaycastUpOverride))
	{
		return RaycastUpOverride;
	}
	else
	{
		const anm::FootIkSolverDesc& SolverDesc = Solver->GetDesc();

		return mm::Math::Max(SolverDesc.MaxAnkleHeightMS - Pose->GetPositionMS(SolverDesc.AnkleBoneIndex).Y, 0.0f);
	}
}

float fw::FootIkSolver::GetRaycastDown() const
{
	if (Flags.Test(fw::FootIkSolverFlag_RaycastDownOverride))
	{
		return RaycastDownOverride;
	}
	else
	{
		const anm::FootIkSolverDesc& SolverDesc = Solver->GetDesc();

		return mm::Math::Max(Pose->GetPositionMS(SolverDesc.AnkleBoneIndex).Y - SolverDesc.MinAnkleHeightMS, 0.0f) + 0.1f;
	}
}
