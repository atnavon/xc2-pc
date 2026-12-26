#include "GfLipSyncPlugin.h"

#include "GfComAsm.h"
#include "GfComBehavior.h"
#include "GfGameUtil.h"
#include "GfObj.h"
#include "GfObjUtil.h"

GfLipSyncPlugin::GfLipSyncPlugin()
{
}

GfLipSyncPlugin::~GfLipSyncPlugin()
{
}

void GfLipSyncPlugin::OnActivate()
{
	Weight = 1.0f;
	Speed = 1.0f;
}

void GfLipSyncPlugin::OnDeactivate()
{
	if (GfComAsm* AsmComponent = BehaviorComponent->GetObj()->GetAsmComponent())
	{
		if (bTalking)
		{
			AsmComponent->EaseOutAdditiveState(STATE_NAME, 0.0f, GfAnimLayer_Lip);

			bTalking = false;
		}
	}
}

bool GfLipSyncPlugin::OnSetup(GfComBehavior* InBehaviorComponent)
{
	BehaviorComponent = InBehaviorComponent;

	return true;
}

void GfLipSyncPlugin::OnCleanup(GfComBehavior* InBehaviorComponent)
{
	BehaviorComponent = nullptr;
}

void GfLipSyncPlugin::OnUpdate(GfComBehavior* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	if (GfComAsm* AsmComponent = BehaviorComponent->GetObj()->GetAsmComponent())
	{
		GfObjHandle ObjHandle = InBehaviorComponent->GetObjHandle();
		bool bNewTalking = GfGameUtil::IsPlayVoice(ObjHandle) or GfObjUtil::IsTalking(ObjHandle) or bTalkAction;

		if (bTalking != bNewTalking)
		{
			if (bNewTalking)
			{
				AsmComponent->EaseInAdditiveState(STATE_NAME, 0.0f, GfAnimLayer_Lip);
				AsmComponent->SetAdditiveStateWeight(STATE_NAME, Weight, GfAnimLayer_Lip);
				AsmComponent->SetAdditiveStateSpeed(STATE_NAME, Speed, GfAnimLayer_Lip);
			}
			else
			{
				AsmComponent->EaseOutAdditiveState(STATE_NAME, 0.05f, GfAnimLayer_Lip);
			}

			bTalking = bNewTalking;
		}
	}
}

void GfLipSyncPlugin::SetWeight(float InWeight)
{
	Weight = InWeight;

	if (GfComAsm* AsmComponent = BehaviorComponent->GetObj()->GetAsmComponent())
	{
		if (AsmComponent->IsActiveAdditiveState(STATE_NAME, GfAnimLayer_Lip))
		{
			AsmComponent->SetAdditiveStateWeight(STATE_NAME, Weight, GfAnimLayer_Lip);
		}
	}
}

void GfLipSyncPlugin::SetSpeed(float InSpeed)
{
	Speed = InSpeed;

	if (GfComAsm* AsmComponent = BehaviorComponent->GetObj()->GetAsmComponent())
	{
		if (AsmComponent->IsActiveAdditiveState(STATE_NAME, GfAnimLayer_Lip))
		{
			AsmComponent->SetAdditiveStateSpeed(STATE_NAME, Speed, GfAnimLayer_Lip);
		}
	}
}

void GfLipSyncPlugin::SetTalkAction(bool bInEnable)
{
	bTalkAction = bInEnable;
}
