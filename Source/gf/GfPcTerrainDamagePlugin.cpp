#include "GfPcTerrainDamagePlugin.h"

#include "GfComBehavior.h"
#include "GfComBehaviorPc.h"
#include "GfComPropertyPc.h"
#include "GfEnvCommon.h"
#include "GfFieldDamageManager.h"
#include "GfMessage.h"
#include "GfObj.h"

GfPcTerrainDamagePlugin::GfPcTerrainDamagePlugin()
{
}

GfPcTerrainDamagePlugin::~GfPcTerrainDamagePlugin()
{
}

void GfPcTerrainDamagePlugin::OnActivate()
{
	Elapsed = 0.0f;
	bDamage = false;
}

bool GfPcTerrainDamagePlugin::OnSetup(GfComBehavior* InBehaviorComponent)
{
	return true;
}

void GfPcTerrainDamagePlugin::OnCleanup(GfComBehavior* InBehaviorComponent)
{
}

void GfPcTerrainDamagePlugin::OnUpdate(GfComBehavior* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();
	const GfEnvGroundInfo* GroundInfo = PropertyComponent->GetGroundInfo();
	const GfEnvWaterInfo* WaterInfo = PropertyComponent->GetWaterInfo();
	const GfFieldDamageInfo* DmgInfo = nullptr;

	if (GroundInfo and WaterInfo)
	{
		DmgInfo = GfFieldDamageManager::FindInfo(WaterInfo->DamageId);
	}

	if (DmgInfo and PropertyComponent->GetTransform().Position.Y - WaterInfo->Height <= (bDamage ? 3.0f : 0.0f))
	{
		if (not bDamage)
		{
			bDamage = true;

			GfMsgObjStopAutoHeal StopAutoHealMsg;

			StopAutoHealMsg.bStop = true;

			InBehaviorComponent->GetObj()->ReceiveMessage(StopAutoHealMsg);
		}

		Elapsed += InUpdateInfo.ElapsedGameTime;

		if (Elapsed >= DmgInfo->Interval)
		{
			Elapsed -= DmgInfo->Interval;

			InBehaviorComponent->GetObj()->GetBehaviorPcComponent()->ApplyFieldDamage(DmgInfo->PlayerDamageRate);
		}
	}
	else if (bDamage)
	{
		GfMsgObjStopAutoHeal StopAutoHealMsg;

		StopAutoHealMsg.bStop = false;

		InBehaviorComponent->GetObj()->ReceiveMessage(StopAutoHealMsg);

		Elapsed = 0.0f;
		bDamage = false;
	}
}
