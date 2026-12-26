#include "LookIkSolver.h"

#include "LookAtIkSolver.h"
#include "SpineIkSolver.h"

fw::LookIkSolver* fw::LookIkSolver::Create(const fw::LookIkSolverDesc& InDesc, fw::ReferenceFrame* InFrame, anm::Pose* InPose)
{
	fw::LookIkSolver* Solver = mm::New<fw::LookIkSolver>(MM_TAG_ALLOC(fw::Mem_Proc));

	Solver->Desc = InDesc;
	Solver->Bind(InFrame, InPose);

	return Solver;
}

fw::LookIkSolver::LookIkSolver()
{
}

fw::LookIkSolver::~LookIkSolver()
{
}

void fw::LookIkSolver::Solve(const fw::UpdateInfo& InUpdateInfo)
{
	if (SpineSolver)
	{
		SpineSolver->Solve(InUpdateInfo);
	}

	if (LookAtSolver)
	{
		LookAtSolver->Solve(InUpdateInfo);
	}
}

fw::SpineIkSolver* fw::LookIkSolver::CreateSpine(const fw::SpineIkParams* InParams, uint16 InBoneIndex0, uint16 InBoneIndex1)
{
	SpineSolver <<= fw::SpineIkSolver::Create(InParams, InBoneIndex0, InBoneIndex1, Frame, Pose);

	return SpineSolver;
}

fw::LookAtIkSolver* fw::LookIkSolver::CreateLookAt(const fw::LookAtIkParams* InParams, uint16 InBoneIndex)
{
	LookAtSolver <<= fw::LookAtIkSolver::Create(InParams, InBoneIndex, Frame, Pose);

	return LookAtSolver;
}

void fw::LookIkSolver::SetTarget(const mm::Vec3& InTarget)
{
	if (SpineSolver and bEnableSpine)
	{
		SpineSolver->SetTarget(InTarget);
	}

	if (LookAtSolver)
	{
		LookAtSolver->SetTarget(InTarget);
	}
}

void fw::LookIkSolver::SetAxisMS(const mm::Vec3& InAxis)
{
	if (SpineSolver)
	{
		SpineSolver->SetAxisMS(InAxis);
	}

	if (LookAtSolver)
	{
		LookAtSolver->SetAxisMS(InAxis);
	}
}

void fw::LookIkSolver::SetTargetUpRatio(float InRatio)
{
	if (LookAtSolver)
	{
		LookAtSolver->SetTargetUpRatio(InRatio);
	}
}

void fw::LookIkSolver::SetTargetDownRatio(float InRatio)
{
	if (LookAtSolver)
	{
		LookAtSolver->SetTargetDownRatio(InRatio);
	}
}

void fw::LookIkSolver::SetEnableSpine(bool bInEnable)
{
	if (not SpineSolver)
	{
		return;
	}

	if (bEnableSpine == bInEnable)
	{
		return;
	}

	if (bInEnable)
	{
		if (not SpineSolver->IsEnable())
		{
			if (not LookAtSolver or LookAtSolver->IsEnable())
			{
				SpineSolver->FadeIn(Desc.SpineFadeInDuration);
			}
		}
	}
	else
	{
		if (SpineSolver->IsEnable() or SpineSolver->IsFadeIn())
		{
			SpineSolver->FadeOut(Desc.SpineFadeOutDuration);
		}
	}

	bEnableSpine = bInEnable;
}

void fw::LookIkSolver::StartTargetFade(float InDuration)
{
	if (SpineSolver and bEnableSpine)
	{
		SpineSolver->StartTargetFade(InDuration);
	}

	if (LookAtSolver)
	{
		LookAtSolver->StartTargetFade(InDuration);
	}
}

void fw::LookIkSolver::FadeIn(float InDuration)
{
	if (SpineSolver and bEnableSpine)
	{
		SpineSolver->FadeIn(InDuration);
	}

	if (LookAtSolver)
	{
		LookAtSolver->FadeIn(InDuration);
	}
}

void fw::LookIkSolver::FadeOut(float InDuration)
{
	if (SpineSolver and bEnableSpine)
	{
		SpineSolver->FadeOut(InDuration);
	}

	if (LookAtSolver)
	{
		LookAtSolver->FadeOut(InDuration);
	}
}

fw::SpineIkSolver* fw::LookIkSolver::GetSpineSolver() const
{
	return SpineSolver;
}

fw::LookAtIkSolver* fw::LookIkSolver::GetLookAtSolver() const
{
	return LookAtSolver;
}

bool fw::LookIkSolver::IsEnable() const
{
	if (LookAtSolver and LookAtSolver->IsEnable())
	{
		return true;
	}

	if (SpineSolver and SpineSolver->IsEnable())
	{
		return true;
	}

	return false;
}

bool fw::LookIkSolver::IsFade() const
{
	if (LookAtSolver)
	{
		return LookAtSolver->IsFade();
	}

	if (SpineSolver)
	{
		return SpineSolver->IsFade();
	}

	return false;
}

bool fw::LookIkSolver::IsFadeIn() const
{
	if (LookAtSolver)
	{
		return LookAtSolver->IsFadeIn();
	}

	if (SpineSolver)
	{
		return SpineSolver->IsFadeIn();
	}

	return false;
}

bool fw::LookIkSolver::IsFadeOut() const
{
	if (LookAtSolver)
	{
		return LookAtSolver->IsFadeOut();
	}

	if (SpineSolver)
	{
		return SpineSolver->IsFadeOut();
	}

	return false;
}
