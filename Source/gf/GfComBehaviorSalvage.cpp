#include "GfComBehaviorSalvage.h"

#include "GfComAsm.h"
#include "GfFootstepPlugin.h"
#include "GfObj.h"

GfComBehaviorSalvage::GfComBehaviorSalvage()
{
}

GfComBehaviorSalvage::~GfComBehaviorSalvage()
{
}

void GfComBehaviorSalvage::Update(const fw::UpdateInfo& InUpdateInfo)
{
	PluginManager.Update(InUpdateInfo);
}

void GfComBehaviorSalvage::ProcAsmCallback(GfComAsm* InAsmComponent, const GfAsmCallbackData& InData)
{
	if (Callback)
	{
		if (mm::String::Equals(InData.Notify->Name, GF_ASM_NOTIFY_NAME_SALVAGE_STEP) or mm::String::Equals(InData.Notify->Name, GF_ASM_NOTIFY_NAME_VIBRATION))
		{
			Callback();
		}
	}
}

void GfComBehaviorSalvage::Cleanup()
{
	PluginManager.Cleanup();
}

void GfComBehaviorSalvage::Setup()
{
	if (GfComAsm* AsmComponent = GetObj()->GetAsmComponent())
	{
		AsmComponent->SetCallback(GfAsmNotifyLayer_System, GF_ASM_NOTIFY_NAME_SYSTEM, GfAsmCallback(this, &GfComBehavior::AsmCallback));
	}

	PluginManager.BeginSetup(this, 4);
	PluginManager.RegisterPlugin<GfFootstepPlugin>(true);
	PluginManager.EndSetup();
	PluginManager.SetPluginActive<GfFootstepPlugin>(true);
}

void GfComBehaviorSalvage::SetActionCallback(const GfSalvageActionCallback& InCallback)
{
	Callback = InCallback;
}
