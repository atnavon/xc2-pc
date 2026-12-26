#include "PlacementGroundIkSolver.h"

#include "FootIkSolver.h"
#include "IGroundIkInterface.h"

#include "anm/Pose.h"

fw::PlacementGroundIkSolver* fw::PlacementGroundIkSolver::Create(const fw::PlacementGroundIkSolverDesc& InDesc, fw::ReferenceFrame* InFrame, anm::Pose* InPose, fw::IGroundIKInterface* InGroundInterface)
{
	fw::PlacementGroundIkSolver* Solver = mm::New<fw::PlacementGroundIkSolver>(MM_TAG_ALLOC(fw::Mem_Proc));

	if (not Solver->Setup(InDesc, InFrame, InPose, InGroundInterface))
	{
		mm::SafeRelease(Solver);
	}

	return Solver;
}

fw::PlacementGroundIkSolver::PlacementGroundIkSolver()
{
}

fw::PlacementGroundIkSolver::~PlacementGroundIkSolver()
{
}

void fw::PlacementGroundIkSolver::Solve(const fw::UpdateInfo& InUpdateInfo)
{
	if (not GroundInterface)
	{
		return;
	}

	if (not bDownIk and DownOffset == 0.0f and not bFootIk)
	{
		return;
	}

	if (bDownIk or DownOffset != 0.0f)
	{
		float TargetOffset;

		if (bDownIk)
		{
			float FrameHeight = Frame->GetWorldPosition().Y;
			float HeightMin = FrameHeight;

			for (uint32 i = 0; i < FootSolvers.GetSize(); ++i)
			{
				if (FootSolvers[i])
				{
					if (const mm::Vec3* HitPos = GroundInterface->IGroundIKInterface_GetPos(i + 1))
					{
						HeightMin = mm::Math::Min(HeightMin, HitPos->Y);
					}
				}
			}

			TargetOffset = mm::Math::Clamp(HeightMin - FrameHeight, -Desc.OffsetLimit, 0.0f);
		}
		else
		{
			TargetOffset = 0.0f;
		}

		float DeltaFrame = ml::TimeToFrame(InUpdateInfo.ElapsedRealTime);
		float NewOffset;

		if (TargetOffset > DownOffset)
		{
			NewOffset = mm::Math::Min(DownOffset + (0.05f * DeltaFrame), TargetOffset);
		}
		else
		{
			NewOffset = mm::Math::Max(DownOffset - (0.03f * DeltaFrame), TargetOffset);
		}

		if (NewOffset != 0.0f)
		{
			Pose->SetPositionMS(0, Pose->GetPositionMS(0) + (mm::Vec3::UnitY * NewOffset), true);
		}

		DownOffset = NewOffset;
	}

	for (fw::FootIkSolver* Solver : FootSolvers)
	{
		if (Solver)
		{
			Solver->SetDownOffset(DownOffset);
			Solver->Solve(InUpdateInfo);
		}
	}
}

bool fw::PlacementGroundIkSolver::Setup(const fw::PlacementGroundIkSolverDesc& InDesc, fw::ReferenceFrame* InFrame, anm::Pose* InPose, fw::IGroundIKInterface* InGroundInterface)
{
	Bind(InFrame, InPose);

	Desc = InDesc;
	GroundInterface = InGroundInterface;

	FootSolvers.Resize(InDesc.FootCount);

	return true;
}

fw::FootIkSolver* fw::PlacementGroundIkSolver::CreateFoot(uint32 InIndex, const fw::FootIkParams* InParams, uint16 InHipBoneIndex, uint16 InKneeBoneIndex, uint16 InAnkleBoneIndex, bool bInInvertKnee)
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

void fw::PlacementGroundIkSolver::SetEnableFootIk(bool bInEnable)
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

void fw::PlacementGroundIkSolver::SetEnableDownIk(bool bInEnable)
{
	bDownIk = bInEnable;
}

void fw::PlacementGroundIkSolver::SetSlopeRotation(const mm::Quat& InRotation)
{
	for (fw::FootIkSolver* Solver : FootSolvers)
	{
		if (Solver)
		{
			Solver->SetSlopeRotation(InRotation);
		}
	}
}

void fw::PlacementGroundIkSolver::OverrideRaycastDown(float InDistance)
{
	for (fw::FootIkSolver* Solver : FootSolvers)
	{
		if (Solver)
		{
			Solver->OverrideRaycastDown(InDistance);
		}
	}
}

void fw::PlacementGroundIkSolver::OverrideRaycastUp(float InDistance)
{
	for (fw::FootIkSolver* Solver : FootSolvers)
	{
		if (Solver)
		{
			Solver->OverrideRaycastUp(InDistance);
		}
	}
}

void fw::PlacementGroundIkSolver::ResetRaycastDown()
{
	for (fw::FootIkSolver* Solver : FootSolvers)
	{
		if (Solver)
		{
			Solver->ResetRaycastDown();
		}
	}
}

void fw::PlacementGroundIkSolver::ResetRaycastUp()
{
	for (fw::FootIkSolver* Solver : FootSolvers)
	{
		if (Solver)
		{
			Solver->ResetRaycastUp();
		}
	}
}
