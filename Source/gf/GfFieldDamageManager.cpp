#include "GfFieldDamageManager.h"

#include "GfBdat_FLD_DMGFloor.h"
#include "GfDataObjAcc.h"
#include "GfEventManager.h"
#include "GfMessage.h"
#include "GfObj.h"
#include "GfObjUtil.h"

#include "bdat/Sheet.h"

const GfFieldDamageInfo* GfFieldDamageManager::FindInfo(uint32 InAttributeId)
{
	for (const GfFieldDamageInfo& Info : This->Infos)
	{
		if (Info.AttributeId == InAttributeId)
		{
			return &Info;
		}
	}

	return nullptr;
}

uint32 GfFieldDamageManager::CalculateDamage(uint32 InHpMax, uint32 InDamageRate, float InReduceRate)
{
	uint32 Damage = mm::Math::Trunc((InHpMax * InDamageRate) / 100.0f);

	return Damage - mm::Math::Trunc(Damage * InReduceRate);
}

bool GfFieldDamageManager::ApplyDamage(GfObjHandle InObjHandle, uint32 InDamageRate)
{
	GfObj* Obj = GfObjUtil::GetObj(InObjHandle);

	if (not Obj)
	{
		return false;
	}

	GfDataObjAcc DataAcc(InObjHandle);
	uint32 Damage = mm::Math::Min(GfFieldDamageManager::CalculateDamage(DataAcc.GetHpMax(), InDamageRate, 0.0f), DataAcc.GetHp() - 1);

	if (Damage != 0)
	{
		GfMsgObjDamage DamageMsg;

		DamageMsg.Type = GfDamageType_Field;
		DamageMsg.HpDamage = Damage;
		DamageMsg.DisplayDamage = Damage;
		DamageMsg.bDispUI = true;

		Obj->ReceiveMessage(DamageMsg);
	}

	return true;
}

GfFieldDamageManager::GfFieldDamageManager()
{
	Infos.Initialize(GfMem_Program, FLD_DMGFloor->GetRowCount());

	GfEventManager::AddListener(this);
}

GfFieldDamageManager::~GfFieldDamageManager()
{
	GfEventManager::RemoveListener(this);
}

void GfFieldDamageManager::IGfEvent_MapJump(GfEventType InType, const GfMapJumpEventParams& InParams)
{
	if (InType != GfEventType_MapJumpAfterCreate)
	{
		return;
	}

	Infos.Clear();

	for (uint32 IterFloorId : FLD_DMGFloor)
	{
		if (FLD_DMGFloor_MAPID(IterFloorId) == InParams.MapId)
		{
			GfFieldDamageInfo& Info = Infos.Add();

			Info.ConditionId = FLD_DMGFloor_Condition(IterFloorId);
			Info.AttributeId = FLD_DMGFloor_attributeID(IterFloorId);
			Info.Interval = FLD_DMGFloor_DMG_interval(IterFloorId);
			Info.PlayerDamageRate = FLD_DMGFloor_Pc_dmg(IterFloorId);
			Info.EnemyDamageRate = FLD_DMGFloor_EN_dmg(IterFloorId);
		}
	}
}
