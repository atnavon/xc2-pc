#include "GfFootIkControllerPlugin.h"

#include "GfComAsm.h"
#include "GfComBehavior.h"
#include "GfComIk.h"
#include "GfObj.h"

#include "fw/PlacementGroundIkSolver.h"
#include "fw/SlopeGroundIkSolver.h"
#include "fw/TwoCharaGroundIkSolver.h"

GfFootIkControllerPlugin::GfFootIkControllerPlugin()
{
}

GfFootIkControllerPlugin::~GfFootIkControllerPlugin()
{
}

bool GfFootIkControllerPlugin::OnSetup(GfComBehavior* InBehaviorComponent)
{
	BehaviorComponent = InBehaviorComponent;

	if (GfComIk* IkComponent = InBehaviorComponent->GetObj()->GetIkComponent())
	{
		fw::PlacementGroundIkSolver* PlacementGroundSolver = IkComponent->GetSolver<fw::PlacementGroundIkSolver>(GfIkSolverSlot_Feet);
		fw::SlopeGroundIkSolver* SlopeGroundSolver = IkComponent->GetSolver<fw::SlopeGroundIkSolver>(GfIkSolverSlot_Rotate);

		if (IkComponent->GetSolver<fw::TwoCharaGroundIkSolver>(GfIkSolverSlot_Feet))
		{
			Mode = GfFootIkControllerMode_TwoChara;
		}
		else if (SlopeGroundSolver)
		{
			Mode = GfFootIkControllerMode_Slope;

			if (PlacementGroundSolver)
			{
				bEnableSwitch = true;
			}
		}
		else if (PlacementGroundSolver)
		{
			Mode = GfFootIkControllerMode_Placement;
		}
	}

	uint64 AsmAttribute = GetAsmAttribute();

	SetEnableGroundPlacement(bGroundPlacementAsmAttribute and (AsmAttribute & GfAnimAttributeFlag_GroundPlacement));

	return true;
}

void GfFootIkControllerPlugin::OnCleanup(GfComBehavior* InBehaviorComponent)
{
	BehaviorComponent = nullptr;
}

void GfFootIkControllerPlugin::OnUpdate(GfComBehavior* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	uint64 AsmAttribute = GetAsmAttribute();

	SetEnableGroundPlacement(bGroundPlacementAsmAttribute and (AsmAttribute & GfAnimAttributeFlag_GroundPlacement));

	bool bEnableDownIk = false;

	if (bGroundPlacement)
	{
		if (mm::OneOf(Mode, GfFootIkControllerMode_Placement, GfFootIkControllerMode_TwoChara))
		{
			if ((AsmAttribute & GfAnimAttributeFlag_PlacementDownIk) or bDownIk)
			{
				bEnableDownIk = true;
			}
		}
	}

	if (GfComIk* IkComponent = InBehaviorComponent->GetObj()->GetIkComponent())
	{
		if (Mode == GfFootIkControllerMode_Placement)
		{
			if (fw::PlacementGroundIkSolver* PlacementGroundSolver = IkComponent->GetSolver<fw::PlacementGroundIkSolver>(GfIkSolverSlot_Feet))
			{
				PlacementGroundSolver->SetEnableDownIk(bEnableDownIk);
			}
		}
		else if (Mode == GfFootIkControllerMode_TwoChara)
		{
			if (fw::TwoCharaGroundIkSolver* TwoCharaGroundSolver = IkComponent->GetSolver<fw::TwoCharaGroundIkSolver>(GfIkSolverSlot_Feet))
			{
				TwoCharaGroundSolver->SetEnableDownIk(bEnableDownIk);
				TwoCharaGroundSolver->SetSyncDown((AsmAttribute & GfAnimAttributeFlag_TwoCharaSyncDownIk) or bTwoCharaSyncDown);
			}
		}
	}
}

void GfFootIkControllerPlugin::SwitchMode(GfFootIkControllerMode InMode)
{
	if (bEnableSwitch and Mode != InMode)
	{
		bDownIk = false;

		SetEnableGroundPlacement(false);

		Mode = InMode;
	}
}

void GfFootIkControllerPlugin::SetEnableGroundPlacement(bool bInEnable)
{
	if (BehaviorComponent)
	{
		if (GfComIk* IkComponent = BehaviorComponent->GetObj()->GetIkComponent())
		{
			switch (Mode)
			{
				case GfFootIkControllerMode_Placement:
				{
					if (fw::PlacementGroundIkSolver* PlacementGroundSolver = IkComponent->GetSolver<fw::PlacementGroundIkSolver>(GfIkSolverSlot_Feet))
					{
						PlacementGroundSolver->SetEnableFootIk(bInEnable);
					}

					break;
				}
				case GfFootIkControllerMode_Slope:
				{
					if (fw::SlopeGroundIkSolver* SlopeGroundSolver = IkComponent->GetSolver<fw::SlopeGroundIkSolver>(GfIkSolverSlot_Rotate))
					{
						SlopeGroundSolver->SetEnableFootIk(bInEnable);
						SlopeGroundSolver->SetEnableSlopeIk(bInEnable);
					}

					break;
				}
				case GfFootIkControllerMode_TwoChara:
				{
					if (fw::TwoCharaGroundIkSolver* TwoCharaGroundSolver = IkComponent->GetSolver<fw::TwoCharaGroundIkSolver>(GfIkSolverSlot_Feet))
					{
						TwoCharaGroundSolver->SetEnableFootIk(bInEnable);
					}

					break;
				}
			}
		}

		bGroundPlacement = bInEnable;
	}
}

void GfFootIkControllerPlugin::SetEnableDownIk(bool bInEnable)
{
	bDownIk = bInEnable;
}

void GfFootIkControllerPlugin::SetTwoCharaSyncDown(bool bInEnable)
{
	bTwoCharaSyncDown = bInEnable;
}

uint64 GfFootIkControllerPlugin::GetAsmAttribute() const
{
	if (BehaviorComponent)
	{
		if (GfComAsm* AsmComponent = BehaviorComponent->GetObj()->GetAsmComponent())
		{
			return AsmComponent->GetAttribute();
		}
	}

	return 0;
}

bool GfFootIkControllerPlugin::IsEnableSwitch() const
{
	return bEnableSwitch;
}
