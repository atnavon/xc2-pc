#include "AttachUtil.h"

#include "fw/EffectManager.h"

#include "gf/GfComEffectCaster.h"
#include "gf/GfObj.h"
#include "gf/GfObjUtil.h"

void event::AttachUtil::SetEffectCaster(bool bInEnable, GfObjHandle InGameObjHandle, fw::EffectHandle InEffectHandle)
{
	if (not InGameObjHandle)
	{
		return;
	}

	if (bInEnable)
	{
		GfComEffectCaster* EffectCasterComponent = GfObjUtil::GetObj(InGameObjHandle)->GetEffectCasterComponent();

		fw::EffectManager::Get().SetCaster(InEffectHandle, EffectCasterComponent->GetCaster(), 1.0f);
	}
	else
	{
		fw::EffectManager::Get().SetCaster(InEffectHandle, nullptr, 1.0f);
	}
}

void event::AttachUtil::SetEffectMount(bool bInEnable, GfObjHandle InGameObjHandle, fw::EffectHandle InEffectHandle, const char* InName, const mm::Vec3& InOffset, bool bInBone, event::AttachType InAttachType)
{
	if (not InGameObjHandle)
	{
		return;
	}

	GfComEffectCaster* EffectCasterComponent = GfObjUtil::GetObj(InGameObjHandle)->GetEffectCasterComponent();

	if (bInEnable)
	{
		GfComEffectCasterEventMountParams Params;

		Params.EffectHandle = InEffectHandle;
		Params.Offset = InOffset;
		Params.Name = InName;
		Params.bBone = bInBone;
		Params.bLocal = false;
		Params.bIgnoreRotation = InAttachType == event::AttachType_Pos;

		EffectCasterComponent->AddEventMount(Params);
	}
	else
	{
		EffectCasterComponent->RemoveEventMount(InEffectHandle);
	}
}
