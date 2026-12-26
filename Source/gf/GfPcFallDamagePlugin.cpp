#include "GfPcFallDamagePlugin.h"

#include "GfComBehavior.h"
#include "GfComBehaviorPc.h"
#include "GfComProperty.h"
#include "GfComPropertyPc.h"
#include "GfGameManager.h"
#include "GfMessage.h"
#include "GfObj.h"
#include "GfPcAttachPlugin.h"

GfPcFallDamagePlugin::GfPcFallDamagePlugin()
{
}

GfPcFallDamagePlugin::~GfPcFallDamagePlugin()
{
}

void GfPcFallDamagePlugin::OnActivate()
{
	CacheMaxHeight(true);
}

void GfPcFallDamagePlugin::OnDeactivate()
{
	if (bDisableDamage)
	{
		return;
	}

	if (AttachObjHandle and GetAttachObjHandle() == AttachObjHandle)
	{
		return;
	}

	GfStatusProperty* StatusProperty = PropertyComponent->GetStatusProperty();
	float FallHeight = MaxHeight - PropertyComponent->GetTransform().Position.Y + 1.0f;
	float DamageRate = mm::Math::Sat(mm::Math::Floor(FallHeight / 10.0f) * 0.2f);
	uint32 Damage = StatusProperty->HpMax * DamageRate;

	if (Damage >= StatusProperty->Hp and not PropertyComponent->IsPadControl() and not PropertyComponent->IsBattle())
	{
		Damage = StatusProperty->Hp - 1;
	}

	if (Damage == 0)
	{
		return;
	}

	if (GfGameManager::IsEvent(false) or GfGameManager::IsTalking())
	{
		return;
	}

	GfMsgObjDamage DamageMsg;

	DamageMsg.Type = GfDamageType_FallHit;
	DamageMsg.HpDamage = Damage;
	DamageMsg.DisplayDamage = Damage;
	DamageMsg.bDispUI = true;
	DamageMsg.FallHeight = FallHeight;

	PropertyComponent->GetObj()->ReceiveMessage(DamageMsg);
}

bool GfPcFallDamagePlugin::OnSetup(GfComBehavior* InBehaviorComponent)
{
	PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();

	return true;
}

void GfPcFallDamagePlugin::OnCleanup(GfComBehavior* InBehaviorComponent)
{
}

void GfPcFallDamagePlugin::OnUpdate(GfComBehavior* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	CacheMaxHeight(false);
}

void GfPcFallDamagePlugin::ProcMsgPcFieldGetFallMaxHeight(fw::MessageObj* InSender, GfMsgPcFieldGetFallMaxHeight& InMsg)
{
	InMsg.bValid = bActive;

	if (bActive)
	{
		InMsg.MaxHeight = MaxHeight;
	}
}

void GfPcFallDamagePlugin::ProcMsgPcFieldSetFallMaxHeight(fw::MessageObj* InSender, GfMsgPcFieldSetFallMaxHeight& InMsg)
{
	if (bActive)
	{
		MaxHeight = InMsg.MaxHeight;
	}
}

void GfPcFallDamagePlugin::CacheMaxHeight(bool bInForce)
{
	float Height = PropertyComponent->GetTransform().Position.Y;

	if (bInForce)
	{
		MaxHeight = Height;
	}
	else
	{
		MaxHeight = mm::Math::Max(MaxHeight, Height);
	}

	AttachObjHandle = GetAttachObjHandle();
}

void GfPcFallDamagePlugin::SetDisableDamage(bool bInDisable)
{
	bDisableDamage = bInDisable;
}

bool GfPcFallDamagePlugin::IsDisableDamage() const
{
	return bDisableDamage;
}

GfObjHandle GfPcFallDamagePlugin::GetAttachObjHandle() const
{
	if (not PropertyComponent)
	{
		return GfObjHandle();
	}

	GfComBehaviorPc* BehaviorComponent = PropertyComponent->GetObj()->GetBehaviorPcComponent();

	return BehaviorComponent->GetPluginManager().GetPlugin<GfPcAttachPlugin>()->GetParentObjHandle();
}
