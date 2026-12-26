#include "GfComBehavior.h"

#include "GfAppendHandles.h"
#include "GfComAsm.h"
#include "GfComEffectCaster.h"
#include "GfFootIkControllerPlugin.h"
#include "GfFootstepPlugin.h"
#include "GfMessage.h"
#include "GfMountManager.h"
#include "GfObj.h"

GfComBehavior::GfComBehavior()
	: PluginManager(fw::Mem_Proc)
{
}

GfComBehavior::~GfComBehavior()
{
}

void GfComBehavior::ProcAsmCallback(GfComAsm* InAsmComponent, const GfAsmCallbackData& InData)
{
}

void GfComBehavior::AsmCallback(GfComAsm* InAsmComponent, const GfAsmCallbackData& InData)
{
	if (ProcAsmCallbackCommon(InData))
	{
		return;
	}

	if (mm::String::Equals(InData.Notify->Name, GF_ASM_NOTIFY_NAME_WEAPON_ATTACH))
	{
		GfMountManager::ExecMount(GetObjHandle(), GfObjMountSlot_Weapon, GfObjMountType_Out);

		if (GfComEffectCaster* EffectCasterComponent = GetObj()->GetEffectCasterComponent())
		{
			GfMsgFxWeapon WeaponMsg;

			WeaponMsg.bDetach = false;

			EffectCasterComponent->ReceiveMessage(GetObj(), WeaponMsg);
		}
	}
	else if (mm::String::Equals(InData.Notify->Name, GF_ASM_NOTIFY_NAME_WEAPON_DETACH))
	{
		GfMountManager::ExecMount(GetObjHandle(), GfObjMountSlot_Weapon, GfObjMountType_In);

		if (GfComEffectCaster* EffectCasterComponent = GetObj()->GetEffectCasterComponent())
		{
			GfMsgFxWeapon WeaponMsg;

			WeaponMsg.bDetach = true;

			EffectCasterComponent->ReceiveMessage(GetObj(), WeaponMsg);
		}
	}
	else if (mm::String::Equals(InData.Notify->Name, GF_ASM_NOTIFY_NAME_WEAPON_CHANGE))
	{
		if (GfComEffectCaster* EffectCasterComponent = GetObj()->GetEffectCasterComponent())
		{
			GfMsgObjNotifyAsmCallback NotifyAsmCallbackMsg;

			NotifyAsmCallbackMsg.Notify = InData.Notify;

			EffectCasterComponent->ReceiveMessage(GetObj(), NotifyAsmCallbackMsg);
		}

		ProcAsmCallback(InAsmComponent, InData);
	}
	else if (mm::String::Equals(InData.Notify->Name, GF_ASM_NOTIFY_NAME_WEAPON_TRANSFORM) or mm::String::Equals(InData.Notify->Name, GF_ASM_NOTIFY_NAME_BATTLE_START_END))
	{
		GfMsgObjNotifyAsmCallback NotifyAsmCallbackMsg;

		NotifyAsmCallbackMsg.Notify = InData.Notify;

		GfMountManager::ReceiveMessage(GetObjHandle(), GfObjMountSlot_Weapon, GetObj(), NotifyAsmCallbackMsg);
	}
	else if (mm::String::Equals(InData.Notify->Name, GF_ASM_NOTIFY_NAME_IK_EVENT))
	{
		if (GfFootIkControllerPlugin* FootIkControllerPlugin = PluginManager.GetPlugin<GfFootIkControllerPlugin>())
		{
			if (mm::String::Equals(InData.Notify->Data.String, "syncDownOn"))
			{
				FootIkControllerPlugin->SetTwoCharaSyncDown(true);
			}
			else if (mm::String::Equals(InData.Notify->Data.String, "syncDownOff"))
			{
				FootIkControllerPlugin->SetTwoCharaSyncDown(false);
			}
		}
	}
	else
	{
		ProcAsmCallback(InAsmComponent, InData);
	}
}

void GfComBehavior::EventAnimCallback(GfComEventAnim* InEventAnimComponent, const GfAsmCallbackData& InData)
{
	ProcAsmCallbackCommon(InData);
}

bool GfComBehavior::ProcAsmCallbackCommon(const GfAsmCallbackData& InData)
{
	if (mm::String::Equals(InData.Notify->Name, GF_ASM_NOTIFY_NAME_FOOTSTEP))
	{
		if (GfFootstepPlugin* FootstepPlugin = PluginManager.GetPlugin<GfFootstepPlugin>())
		{
			FootstepPlugin->NotifyStep(this, InData.Notify->Data.String);
		}
	}
	else if (mm::String::Equals(InData.Notify->Name, GF_ASM_NOTIFY_NAME_ATTACHMENT_TRANSFER))
	{
		if (GfAppendHandles* AppendHandles = GfMountManager::GetAppendHandles(GetObjHandle(), GfObjMountSlot_Extra))
		{
			GfMsgObjNotifyAsmCallback NotifyAsmCallbackMsg;

			NotifyAsmCallbackMsg.Notify = InData.Notify;

			AppendHandles->ReceiveMessage(GetObj(), NotifyAsmCallbackMsg);
		}
	}

	return false;
}

GfPluginManager& GfComBehavior::GetPluginManager()
{
	return PluginManager;
}
