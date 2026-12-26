#include "GfFieldEnemyDamage.h"

#include "GfFieldDamageManager.h"

void GfFieldEnemyDamage::Create(const GfFieldDamageParams& InParams)
{
	Dispose();

	bApplyDamage = InParams.bApplyDamage;
	bEnable = true;
}

void GfFieldEnemyDamage::Dispose()
{
	Info = nullptr;
	DamageId = NO_INDEX;
	Elapsed = 0.0f;
	bApplyDamage = true;
	bEnable = false;
}

void GfFieldEnemyDamage::Update(GfObjHandle InObjHandle, uint32 InDamageId, float InDeltaTime)
{
	if (not bEnable)
	{
		return;
	}

	if (DamageId != InDamageId)
	{
		if (InDamageId != NO_INDEX)
		{
			Info = GfFieldDamageManager::FindInfo(InDamageId);
		}
		else
		{
			Info = nullptr;
		}

		DamageId = InDamageId;
		Elapsed = 0.0f;
	}

	if (not Info)
	{
		return;
	}

	Elapsed += InDeltaTime;

	if (Elapsed >= Info->Interval)
	{
		Elapsed = 0.0f;

		if (bApplyDamage)
		{
			GfFieldDamageManager::ApplyDamage(InObjHandle, Info->EnemyDamageRate);
		}
	}
}
