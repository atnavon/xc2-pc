#include "GfEyeBlinkPlugin.h"

#include "GfComAsm.h"
#include "GfComBehavior.h"
#include "GfManager.h"
#include "GfObj.h"

#include "fw/ParamList.h"

GfEyeBlinkPlugin::GfEyeBlinkPlugin()
{
}

GfEyeBlinkPlugin::~GfEyeBlinkPlugin()
{
}

void GfEyeBlinkPlugin::OnActivate()
{
	SetState(GfEyeBlinkState_Wait);
	ResetTimer();
}

void GfEyeBlinkPlugin::OnDeactivate()
{
	if (State == GfEyeBlinkState_Wait)
	{
		return;
	}

	if (GfComAsm* AsmComponent = BehaviorComponent->GetObj()->GetAsmComponent())
	{
		AsmComponent->EaseOutAdditiveState(STATE_NAME, Params->OpenTime, GfAnimLayer_Eye);
	}
}

bool GfEyeBlinkPlugin::OnSetup(GfComBehavior* InBehaviorComponent)
{
	Params = GfManager::GetParamList(GfParamList_EyeBlink)->GetParam<GfEyeBlinkParams>(0);
	BehaviorComponent = InBehaviorComponent;

	return true;
}

void GfEyeBlinkPlugin::OnCleanup(GfComBehavior* InBehaviorComponent)
{
	BehaviorComponent = nullptr;
}

void GfEyeBlinkPlugin::OnUpdate(GfComBehavior* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	Timer -= InUpdateInfo.ElapsedGameTime;

	if (Timer > 0.0f)
	{
		return;
	}

	switch (State)
	{
		case GfEyeBlinkState_Wait:
		{
			SetState(GfEyeBlinkState_Close);

			break;
		}
		case GfEyeBlinkState_Close:
		{
			SetState(GfEyeBlinkState_Open);

			break;
		}
		case GfEyeBlinkState_Open:
		{
			if (mm::ThreadRand::Float() < Params->DoubleBlink)
			{
				SetState(GfEyeBlinkState_DoubleClose);
			}
			else
			{
				SetState(GfEyeBlinkState_Wait);
			}

			break;
		}
		case GfEyeBlinkState_DoubleClose:
		{
			SetState(GfEyeBlinkState_DoubleOpen);

			break;
		}
		case GfEyeBlinkState_DoubleOpen:
		{
			SetState(GfEyeBlinkState_Wait);

			break;
		}
	}
}

void GfEyeBlinkPlugin::SetState(GfEyeBlinkState InState)
{
	if (not Params)
	{
		return;
	}

	if (State == InState)
	{
		return;
	}

	if (GfComAsm* AsmComponent = BehaviorComponent->GetObj()->GetAsmComponent())
	{
		switch (InState)
		{
			case GfEyeBlinkState_Wait:
			{
				ResetTimer();

				break;
			}
			case GfEyeBlinkState_Close:
			case GfEyeBlinkState_DoubleClose:
			{
				AsmComponent->EaseInAdditiveState(STATE_NAME, Params->CloseTime, GfAnimLayer_Eye);

				Timer = Params->CloseTime + Params->WaitTime;

				break;
			}
			case GfEyeBlinkState_Open:
			case GfEyeBlinkState_DoubleOpen:
			{
				AsmComponent->EaseOutAdditiveState(STATE_NAME, Params->OpenTime, GfAnimLayer_Eye);

				Timer = Params->OpenTime;

				break;
			}
		}
	}

	State = InState;
}

void GfEyeBlinkPlugin::ResetTimer()
{
	if (not Params)
	{
		return;
	}

	Timer = mm::Math::LerpStable(Params->IntervalMin, Params->IntervalMax, mm::ThreadRand::Float());
}
