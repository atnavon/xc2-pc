#include "TwoCharaGroundIkSolver.h"

#include "FootIkSolver.h"
#include "IGroundIkInterface.h"

#include "anm/Pose.h"

fw::TwoCharaGroundIkSolver* fw::TwoCharaGroundIkSolver::Create(const fw::TwoCharaGroundIkSolverDesc& InDesc, fw::ReferenceFrame* InFrame, anm::Pose* InPose, fw::IGroundIKInterface* InGroundInterface)
{
	fw::TwoCharaGroundIkSolver* Solver = mm::New<fw::TwoCharaGroundIkSolver>(MM_TAG_ALLOC(fw::Mem_Proc));

	if (not Solver->Setup(InDesc, InFrame, InPose, InGroundInterface))
	{
		mm::SafeRelease(Solver);
	}

	return Solver;
}

fw::TwoCharaGroundIkSolver::TwoCharaGroundIkSolver()
{
}

fw::TwoCharaGroundIkSolver::~TwoCharaGroundIkSolver()
{
}

void fw::TwoCharaGroundIkSolver::Solve(const fw::UpdateInfo& InUpdateInfo)
{
	if (not GroundInterface)
	{
		return;
	}

	if (not bDownIk and MainOffset == 0.0f and SubOffset == 0.0f and not bFootIk)
	{
		return;
	}

	SolveRoot(InUpdateInfo);
	SolveFeet(InUpdateInfo);
}

bool fw::TwoCharaGroundIkSolver::Setup(const fw::TwoCharaGroundIkSolverDesc& InDesc, fw::ReferenceFrame* InFrame, anm::Pose* InPose, fw::IGroundIKInterface* InGroundInterface)
{
	Bind(InFrame, InPose);

	Desc = InDesc;
	GroundInterface = InGroundInterface;

	MainFootSolvers.Resize(InDesc.FootCount);
	SubFootSolvers.Resize(InDesc.FootCount);

	return InDesc.MainBoneIndex != NO_INDEX and InDesc.SubBoneIndex != NO_INDEX;
}

fw::FootIkSolver* fw::TwoCharaGroundIkSolver::CreateMainFoot(uint32 InIndex, const fw::FootIkParams* InParams, uint16 InHipBoneIndex, uint16 InKneeBoneIndex, uint16 InAnkleBoneIndex, bool bInInvertKnee)
{
	if (InIndex >= MainFootSolvers.GetSize())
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

	MainFootSolvers[InIndex] <<= Solver;

	return Solver;
}

fw::FootIkSolver* fw::TwoCharaGroundIkSolver::CreateSubFoot(uint32 InIndex, const fw::FootIkParams* InParams, uint16 InHipBoneIndex, uint16 InKneeBoneIndex, uint16 InAnkleBoneIndex, bool bInInvertKnee)
{
	if (InIndex >= SubFootSolvers.GetSize())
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

	SubFootSolvers[InIndex] <<= Solver;

	return Solver;
}

void fw::TwoCharaGroundIkSolver::SetEnableFootIk(bool bInEnable)
{
	bFootIk = bInEnable;

	for (fw::FootIkSolver* Solver : MainFootSolvers)
	{
		if (Solver)
		{
			Solver->SetEnable(bInEnable);
		}
	}

	for (fw::FootIkSolver* Solver : SubFootSolvers)
	{
		if (Solver)
		{
			Solver->SetEnable(bInEnable);
		}
	}
}

void fw::TwoCharaGroundIkSolver::SetEnableDownIk(bool bInEnable)
{
	bDownIk = bInEnable;
}

void fw::TwoCharaGroundIkSolver::SetSyncDown(bool bInEnable)
{
	bSyncDown = bInEnable;
}

void fw::TwoCharaGroundIkSolver::SolveRoot(const fw::UpdateInfo& InUpdateInfo)
{
	float DeltaFrame = ml::TimeToFrame(InUpdateInfo.ElapsedRealTime);

	if (bSyncDown)
	{
		if (bDownIk or MainOffset != 0.0f)
		{
			float TargetOffset = 0.0f;

			if (bDownIk)
			{
				float FrameHeight = Frame->GetWorldPosition().Y;
				float HeightMin = FrameHeight;

				for (uint32 i = 0; i < SubFootSolvers.GetSize(); ++i)
				{
					if (SubFootSolvers[i])
					{
						if (const mm::Vec3* HitPos = GroundInterface->IGroundIKInterface_GetPos(i + 1))
						{
							HeightMin = mm::Math::Min(HeightMin, HitPos->Y);
						}
					}
				}

				TargetOffset = mm::Math::Clamp(HeightMin - FrameHeight, -Desc.OffsetLimit, 0.0f);
			}

			float NewOffset;

			if (TargetOffset > MainOffset)
			{
				NewOffset = mm::Math::Min(MainOffset + (0.05f * DeltaFrame), TargetOffset);
			}
			else
			{
				NewOffset = mm::Math::Max(MainOffset - (0.03f * DeltaFrame), TargetOffset);
			}

			if (NewOffset != 0.0f)
			{
				Pose->SetPositionMS(Desc.MainBoneIndex, Pose->GetPositionMS(Desc.MainBoneIndex) + (mm::Vec3::UnitY * NewOffset), true);
				Pose->SetPositionMS(Desc.SubBoneIndex, Pose->GetPositionMS(Desc.SubBoneIndex) + (mm::Vec3::UnitY * NewOffset), true);
			}

			MainOffset = NewOffset;
			SubOffset = NewOffset;
		}
	}
	else
	{
		if (bDownIk or MainOffset != 0.0f)
		{
			float TargetOffset = 0.0f;

			if (bDownIk)
			{
				float MainHeight = GetBoneHeight(Desc.MainBoneIndex);
				float HeightMin = MainHeight;

				for (uint32 i = 0; i < MainFootSolvers.GetSize(); ++i)
				{
					if (MainFootSolvers[i])
					{
						if (const mm::Vec3* HitPos = GroundInterface->IGroundIKInterface_GetPos(i + 1))
						{
							HeightMin = mm::Math::Min(HeightMin, HitPos->Y);
						}
					}
				}

				TargetOffset = mm::Math::Clamp(HeightMin - MainHeight, -Desc.OffsetLimit, 0.0f);
			}

			float NewOffset;

			if (TargetOffset > MainOffset)
			{
				NewOffset = mm::Math::Min(MainOffset + (0.05f * DeltaFrame), TargetOffset);
			}
			else
			{
				NewOffset = mm::Math::Max(MainOffset - (0.03f * DeltaFrame), TargetOffset);
			}

			if (NewOffset != 0.0f)
			{
				Pose->SetPositionMS(Desc.MainBoneIndex, Pose->GetPositionMS(Desc.MainBoneIndex) + (mm::Vec3::UnitY * NewOffset), true);
			}

			MainOffset = NewOffset;
		}

		if (bDownIk or SubOffset != 0.0f)
		{
			float TargetOffset = 0.0f;

			if (bDownIk)
			{
				float SubHeight;

				if (const mm::Vec3* SubGroundPos = GroundInterface->IGroundIKInterface_GetPos(Desc.SubGroundIndex))
				{
					SubHeight = SubGroundPos->Y;
				}
				else
				{
					SubHeight = GetBoneHeight(Desc.MainBoneIndex);
				}

				float HeightMin = SubHeight;

				for (uint32 i = 0; i < SubFootSolvers.GetSize(); ++i)
				{
					if (SubFootSolvers[i])
					{
						if (const mm::Vec3* HitPos = GroundInterface->IGroundIKInterface_GetPos(i + 1))
						{
							HeightMin = mm::Math::Min(HeightMin, HitPos->Y);
						}
					}
				}

				TargetOffset = HeightMin - GetBoneHeight(Desc.MainBoneIndex);
			}

			float NewOffset;

			if (TargetOffset > SubOffset)
			{
				NewOffset = mm::Math::Min(SubOffset + DeltaFrame, TargetOffset);
			}
			else
			{
				NewOffset = mm::Math::Max(SubOffset - DeltaFrame, TargetOffset);
			}

			if (NewOffset != 0.0f)
			{
				Pose->SetPositionMS(Desc.SubBoneIndex, Pose->GetPositionMS(Desc.SubBoneIndex) + (mm::Vec3::UnitY * NewOffset), true);
			}

			SubOffset = NewOffset;
		}
	}
}

void fw::TwoCharaGroundIkSolver::SolveFeet(const fw::UpdateInfo& InUpdateInfo)
{
	for (fw::FootIkSolver* Solver : MainFootSolvers)
	{
		if (Solver)
		{
			if (bSyncDown)
			{
				Solver->SetEnable(false);
			}

			Solver->SetDownOffset(MainOffset);
			Solver->Solve(InUpdateInfo);
		}
	}

	for (fw::FootIkSolver* Solver : SubFootSolvers)
	{
		if (Solver)
		{
			Solver->SetDownOffset(SubOffset);
			Solver->Solve(InUpdateInfo);
		}
	}
}

float fw::TwoCharaGroundIkSolver::GetBoneHeight(uint16 InBoneIndex) const
{
	return fw::Transform::TransformPos(Frame->GetWorldTransform(), Pose->GetPositionMS(InBoneIndex)).Y;
}
