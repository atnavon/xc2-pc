#include "CharaIkUpdater.h"

#include "CharaFacialUtil.h"

#include "fw/LookAtIkSolver.h"
#include "fw/LookIkSolver.h"
#include "fw/SpineIkSolver.h"

#include "gf/GfComAsm.h"
#include "gf/GfComBehaviorEvent.h"
#include "gf/GfComIk.h"
#include "gf/GfObj.h"
#include "gf/GfObjUtil.h"

event::CharaIkUpdater::CharaIkUpdater()
{
}

event::CharaIkUpdater::~CharaIkUpdater()
{
}

void event::CharaIkUpdater::Setup(GfObjHandle InGameObjHandle)
{
	GameObjHandle = InGameObjHandle;

	if (GfObj* GameObj = GfObjUtil::GetObj(GameObjHandle))
	{
		event::CharaFacialUtil::GetLensLimit(GameObj, LensTranslateMin, LensTranslateMax, LensRotateMin, LensRotateMax);
	}

	Flags.Clear();
	Flags.Set(event::CharaIkUpdaterFlag_All);
	Flags.Set(event::CharaIkUpdaterFlag_FootMain);
	Flags.Set(event::CharaIkUpdaterFlag_FootWalk);
	Flags.Set(event::CharaIkUpdaterFlag_FootMotion);
}

void event::CharaIkUpdater::Cleanup()
{
	Update();

	GameObjHandle = GfObjHandle();
	Flags.Clear();
	DirtyFlags.Clear();
}

void event::CharaIkUpdater::Update()
{
	GfObj* GameObj = GfObjUtil::GetObj(GameObjHandle);

	if (not GameObj)
	{
		return;
	}

	GfComAsm* AsmComponent = GameObj->GetAsmComponent();

	GfComBehaviorEvent* BehaviorEventComponent = GameObj->GetBehaviorEventComponent();
	fw::LookIkSolver* LookSolver = nullptr;
	fw::LookAtIkSolver* LookAtSolver = nullptr;
	fw::SpineIkSolver* SpineSolver = nullptr;

	if (GfComIk* IkComponent = GameObj->GetIkComponent())
	{
		LookSolver = IkComponent->GetSolver<fw::LookIkSolver>(GfIkSolverSlot_Look);

		if (LookSolver)
		{
			LookAtSolver = LookSolver->GetLookAtSolver();
			SpineSolver = LookSolver->GetSpineSolver();
		}
	}

	if (DirtyFlags.Test(event::CharaIkUpdaterDirtyFlag_All))
	{
		GfObjUtil::SetEnableAllIk(GameObjHandle, Flags.Test(event::CharaIkUpdaterFlag_All), 0.0f);
	}

	if (Flags.Test(event::CharaIkUpdaterFlag_All))
	{
		if (DirtyFlags.Test(event::CharaIkUpdaterDirtyFlag_Foot))
		{
			GfObjUtil::SetEnableFootIk(GameObjHandle, Flags.Test(event::CharaIkUpdaterFlag_FootMain) or Flags.Test(event::CharaIkUpdaterFlag_FootWalk) or Flags.Test(event::CharaIkUpdaterFlag_FootMotion));
		}

		if (DirtyFlags.Test(event::CharaIkUpdaterDirtyFlag_Target))
		{
			float FadeDuration = ml::FrameToTime(TargetFadeDuration);

			if (BehaviorEventComponent)
			{
				if (Flags.Test(event::CharaIkUpdaterFlag_Target))
				{
					BehaviorEventComponent->SetTargetIk(true, FadeDuration, Flags.Test(event::CharaIkUpdaterFlag_TargetNoSpine));
				}
				else
				{
					BehaviorEventComponent->SetTargetIk(false, FadeDuration, false);
				}
			}
			else if (LookAtSolver and SpineSolver and AsmComponent)
			{
				if (Flags.Test(event::CharaIkUpdaterFlag_Target))
				{
					if (not Flags.Test(event::CharaIkUpdaterFlag_TargetNoSpine))
					{
						SpineSolver->FadeIn(FadeDuration);
						SpineSolver->StartTargetFade(FadeDuration);
					}

					LookAtSolver->FadeIn(FadeDuration);
					LookAtSolver->StartTargetFade(FadeDuration);
				}
				else
				{
					if (not Flags.Test(event::CharaIkUpdaterFlag_TargetNoSpine))
					{
						SpineSolver->StartTargetFade(FadeDuration);
						SpineSolver->FadeOut(FadeDuration);
					}

					LookAtSolver->StartTargetFade(FadeDuration);
					LookAtSolver->FadeOut(FadeDuration);
				}
			}
		}

		if (DirtyFlags.Test(event::CharaIkUpdaterDirtyFlag_TargetPos) and Flags.Test(event::CharaIkUpdaterFlag_Target))
		{
			if (BehaviorEventComponent)
			{
				BehaviorEventComponent->SetTargetIkPosition(TargetPos);
			}
			else if (LookSolver)
			{
				LookSolver->SetTarget(TargetPos);
			}
		}

		if (DirtyFlags.Test(event::CharaIkUpdaterDirtyFlag_Lens))
		{
			GfEyeIkType EyeIkType = GfObjUtil::GetEyeIkType(GameObjHandle);

			if (EyeIkType == GfEyeIkType_Translate)
			{
				float EyeSide = LensTarget.X;
				float EyeUp = LensTarget.Y;

				if (EyeSide < 0.0f)
				{
					EyeSide *= -LensTranslateMin.X;
				}
				else if (EyeSide > 0.0f)
				{
					EyeSide *= LensTranslateMax.X;
				}

				if (EyeUp < 0.0f)
				{
					EyeUp *= -LensTranslateMin.Y;
				}
				else if (EyeUp > 0.0f)
				{
					EyeUp *= LensTranslateMax.Y;
				}

				GfObjUtil::SetEnableEyeIk(GameObjHandle, Flags.Test(event::CharaIkUpdaterFlag_Lens), 0.0f);
				GfObjUtil::SetMoveEyeIk(GameObjHandle, EyeUp, EyeSide);
			}
			else if (EyeIkType == GfEyeIkType_Rotate)
			{
				float EyeSide = LensTarget.X;
				float EyeUp = LensTarget.Y;

				if (EyeSide < 0.0f)
				{
					EyeSide *= -LensRotateMin.X;
				}
				else if (EyeSide > 0.0f)
				{
					EyeSide *= LensRotateMax.X;
				}

				if (EyeUp < 0.0f)
				{
					EyeUp *= -LensRotateMin.Y;
				}
				else if (EyeUp > 0.0f)
				{
					EyeUp *= LensRotateMax.Y;
				}

				GfObjUtil::SetEnableEyeIk(GameObjHandle, Flags.Test(event::CharaIkUpdaterFlag_Lens), 0.0f);
				GfObjUtil::SetMoveEyeIk(GameObjHandle, EyeUp, EyeSide);
			}
		}
	}

	DirtyFlags.Clear();
}

void event::CharaIkUpdater::SetAllEnable(bool bInEnable)
{
	TargetFadeDuration = 0.0f;

	if (bInEnable)
	{
		Flags.Set(event::CharaIkUpdaterFlag_All);
	}
	else
	{
		Flags.Clear(event::CharaIkUpdaterFlag_All);
	}

	DirtyFlags.Set(event::CharaIkUpdaterDirtyFlag_All);
	DirtyFlags.Set(event::CharaIkUpdaterDirtyFlag_Foot);
	DirtyFlags.Set(event::CharaIkUpdaterDirtyFlag_Target);
	DirtyFlags.Set(event::CharaIkUpdaterDirtyFlag_TargetPos);
	DirtyFlags.Set(event::CharaIkUpdaterDirtyFlag_Lens);
}

void event::CharaIkUpdater::SetFootEnable(bool bInEnable, event::CharaIkUpdaterFootType InType)
{
	switch (InType)
	{
		case event::CharaIkUpdaterFootType_Main:
		{
			if (bInEnable)
			{
				Flags.Set(event::CharaIkUpdaterFlag_FootMain);
			}
			else
			{
				Flags.Clear(event::CharaIkUpdaterFlag_FootMain);
			}

			break;
		}
		case event::CharaIkUpdaterFootType_Walk:
		{
			if (bInEnable)
			{
				Flags.Set(event::CharaIkUpdaterFlag_FootWalk);
			}
			else
			{
				Flags.Clear(event::CharaIkUpdaterFlag_FootWalk);
			}

			break;
		}
		case event::CharaIkUpdaterFootType_Motion:
		{
			if (bInEnable)
			{
				Flags.Set(event::CharaIkUpdaterFlag_FootMotion);
			}
			else
			{
				Flags.Clear(event::CharaIkUpdaterFlag_FootMotion);
			}

			break;
		}
	}

	DirtyFlags.Set(event::CharaIkUpdaterDirtyFlag_Foot);
}

void event::CharaIkUpdater::SetTargetEnable(bool bInEnable, float InFadeDuration, bool bInNoSpine)
{
	if (bInEnable)
	{
		Flags.Set(event::CharaIkUpdaterFlag_Target);
	}
	else
	{
		if (not Flags.Test(event::CharaIkUpdaterFlag_Target))
		{
			return;
		}

		Flags.Clear(event::CharaIkUpdaterFlag_Target);
	}

	if (bInNoSpine)
	{
		Flags.Set(event::CharaIkUpdaterFlag_TargetNoSpine);
	}
	else
	{
		Flags.Clear(event::CharaIkUpdaterFlag_TargetNoSpine);
	}

	TargetFadeDuration = InFadeDuration;
	DirtyFlags.Set(event::CharaIkUpdaterDirtyFlag_Target);
}

void event::CharaIkUpdater::SetTargetPos(const mm::Vec3& InPos)
{
	TargetPos = InPos;
	DirtyFlags.Set(event::CharaIkUpdaterDirtyFlag_TargetPos);
}

void event::CharaIkUpdater::SetLensEnable(bool bInEnable, const mm::Vec2& InTarget)
{
	if (bInEnable)
	{
		Flags.Set(event::CharaIkUpdaterFlag_Lens);
	}
	else
	{
		Flags.Clear(event::CharaIkUpdaterFlag_Lens);
	}

	LensTarget = InTarget;
	DirtyFlags.Set(event::CharaIkUpdaterDirtyFlag_Lens);
}

bool event::CharaIkUpdater::IsTargetEnable() const
{
	return Flags.Test(event::CharaIkUpdaterFlag_Target);
}

bool event::CharaIkUpdater::IsLensEnable() const
{
	return Flags.Test(event::CharaIkUpdaterFlag_Lens);
}
