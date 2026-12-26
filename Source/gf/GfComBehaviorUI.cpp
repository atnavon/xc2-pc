#include "GfComBehaviorUI.h"

#include "GfComAsm.h"
#include "GfEyeBlinkPlugin.h"
#include "GfObj.h"

GfComBehaviorUI::GfComBehaviorUI()
{
}

GfComBehaviorUI::~GfComBehaviorUI()
{
}

void GfComBehaviorUI::Update(const fw::UpdateInfo& InUpdateInfo)
{
	if (GfComAsm* AsmComponent = GetObj()->GetAsmComponent())
	{
		bool bEyeBlink = true;

		if (const char* AsmState = AsmComponent->GetState())
		{
			bEyeBlink = not mm::String::Equals(AsmState, "S_hold_00") and not mm::String::Equals(AsmState, "S_hold_01");

			PluginManager.SetPluginActive<GfEyeBlinkPlugin>(bEyeBlink);
		}
	}
}

void GfComBehaviorUI::Cleanup()
{
	PluginManager.Cleanup();
}

void GfComBehaviorUI::Setup(const GfComBehaviorUIParams& InParams)
{
	if (GfComAsm* AsmComponent = GetObj()->GetAsmComponent())
	{
		AsmComponent->SetCallback(GfAsmNotifyLayer_System, GF_ASM_NOTIFY_NAME_SYSTEM, GfAsmCallback(this, &GfComBehavior::AsmCallback));
	}

	PluginManager.BeginSetup(this, 4);
	PluginManager.RegisterPlugin<GfEyeBlinkPlugin>(InParams.bEyeBlink);
	PluginManager.EndSetup();
	PluginManager.SetPluginActive<GfEyeBlinkPlugin>(true);
}
