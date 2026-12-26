#include "GfPcDeadColiPlugin.h"

#include "GfComBehavior.h"
#include "GfComCollider.h"
#include "GfComPropertyPc.h"
#include "GfMessage.h"
#include "GfObj.h"
#include "GfObjUtil.h"

#include "fw/ColiObj.h"

GfPcDeadColiPlugin::GfPcDeadColiPlugin()
{
}

GfPcDeadColiPlugin::~GfPcDeadColiPlugin()
{
}

bool GfPcDeadColiPlugin::OnSetup(GfComBehavior* InBehaviorComponent)
{
	return true;
}

void GfPcDeadColiPlugin::OnCleanup(GfComBehavior* InBehaviorComponent)
{
}

void GfPcDeadColiPlugin::OnUpdate(GfComBehavior* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	if (not TestDead(InBehaviorComponent))
	{
		return;
	}

	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();
	uint32 Hp = PropertyComponent->GetStatusProperty()->Hp;

	if (PropertyComponent->IsPadControl())
	{
		if (Hp > 0)
		{
			GfMsgObjDamage DamageMsg;

			DamageMsg.Type = GfDamageType_FallOut;
			DamageMsg.HpDamage = Hp;
			DamageMsg.DisplayDamage = Hp;
			DamageMsg.bDispUI = true;

			InBehaviorComponent->GetObj()->ReceiveMessage(DamageMsg);
		}
	}
	else
	{
		if (Hp > 1)
		{
			GfMsgObjDamage DamageMsg;

			DamageMsg.Type = GfDamageType_FallOut;
			DamageMsg.HpDamage = Hp - 1;
			DamageMsg.DisplayDamage = Hp - 1;
			DamageMsg.bDispUI = true;

			InBehaviorComponent->GetObj()->ReceiveMessage(DamageMsg);
		}

		GfMsgObjStopAutoHeal StopAutoHealMsg;

		StopAutoHealMsg.bStop = true;

		InBehaviorComponent->GetObj()->ReceiveMessage(StopAutoHealMsg);
	}
}

bool GfPcDeadColiPlugin::TestDead(GfComBehavior* InBehaviorComponent)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();

	if (const GfEnvKillInfo* KillPlaneInfo = PropertyComponent->GetKillPlaneInfo())
	{
		if (PropertyComponent->GetPrevPrevTransform().Position.Y > KillPlaneInfo->Position.Y and PropertyComponent->GetTransform().Position.Y <= KillPlaneInfo->Position.Y)
		{
			return true;
		}
	}
	else if (PropertyComponent->IsPadControl())
	{
		fw::ColiObj* ColiObj = InBehaviorComponent->GetObj()->GetColliderComponent()->GetColiObj(0);

		if (ColiObj->TestAttr(fw::ColiObjAttr_OutOfBounds))
		{
			return true;
		}
	}

	return false;
}
