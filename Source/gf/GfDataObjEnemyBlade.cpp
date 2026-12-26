#include "GfDataObjEnemyBlade.h"

#include "GfBdat_CHR_EnArrange.h"
#include "GfBdat_ITM_PcWpn.h"
#include "GfDataBlade.h"
#include "GfObjSetupEnemy.h"
#include "GfObjUtil.h"
#include "GfSaveData.h"

#include "ui/Str.h"

GfDataObjEnemyBlade::GfDataObjEnemyBlade(GfObjHandle InObjHandle)
	: GfDataObjEnemy(InObjHandle)
{
	ObjSetup = GfObjUtil::GetSetupEnemy(InObjHandle);
	BladeData = ObjSetup->BladeData;
}

GfGender GfDataObjEnemyBlade::GetGender() const
{
	return (GfGender)BladeData->Gender;
}

GfAttribute GfDataObjEnemyBlade::GetAttribute(bool bInVirtual, uint32 InBladeSlot) const
{
	if (uint32 ArrangeId = ObjSetup->ArrangeId)
	{
		if (GfAttribute Attribute = (GfAttribute)CHR_EnArrange_BladeAtr(ArrangeId))
		{
			return Attribute;
		}
	}

	return (GfAttribute)BladeData->Attribute;
}

uint32 GfDataObjEnemyBlade::GetWeaponItemId(bool bInVirtual, uint32 InBladeSlot) const
{
	return BladeData->WeaponItemId;
}

uint32 GfDataObjEnemyBlade::GetWeaponTypeId(bool bInVirtual, uint32 InBladeSlot) const
{
	return BladeData->WeaponTypeId;
}

uint32 GfDataObjEnemyBlade::GetPhysicalArmor(bool bInVirtual) const
{
	uint32 PhysicalArmor = BladeData->PhysicalArmor;

	if (uint32 WeaponItemId = GetWeaponItemId(bInVirtual, NO_INDEX))
	{
		PhysicalArmor += ITM_PcWpn_PArmor(WeaponItemId);
	}

	return PhysicalArmor;
}

uint32 GfDataObjEnemyBlade::GetEtherArmor(bool bInVirtual) const
{
	uint32 EtherArmor = BladeData->EtherArmor;

	if (uint32 WeaponItemId = GetWeaponItemId(bInVirtual, NO_INDEX))
	{
		EtherArmor += ITM_PcWpn_EArmor(WeaponItemId);
	}

	return EtherArmor;
}

uint32 GfDataObjEnemyBlade::GetCriticalRate(bool bInVirtual) const
{
	if (uint32 WeaponItemId = GetWeaponItemId(bInVirtual, NO_INDEX))
	{
		return ITM_PcWpn_CriRate(WeaponItemId);
	}

	return 0;
}

uint32 GfDataObjEnemyBlade::GetGuardRate(bool bInVirtual) const
{
	if (uint32 WeaponItemId = GetWeaponItemId(bInVirtual, NO_INDEX))
	{
		return ITM_PcWpn_GuardRate(WeaponItemId);
	}

	return 0;
}

uint32 GfDataObjEnemyBlade::GetWeaponDamage(bool bInVirtual) const
{
	if (uint32 WeaponItemId = GetWeaponItemId(bInVirtual, NO_INDEX))
	{
		return ITM_PcWpn_Damage(WeaponItemId);
	}

	return 0;
}

uint32 GfDataObjEnemyBlade::GetWeaponStability(bool bInVirtual) const
{
	if (uint32 WeaponItemId = GetWeaponItemId(bInVirtual, NO_INDEX))
	{
		return ITM_PcWpn_Stability(WeaponItemId);
	}

	return 0;
}

uint32 GfDataObjEnemyBlade::GetBladeArtsId(bool bInVirtual, uint32 InIndex) const
{
	return BladeData->Arts[InIndex].Id;
}

uint8 GfDataObjEnemyBlade::GetBladeArtsLevel(bool bInVirtual, uint32 InIndex) const
{
	return BladeData->Arts[InIndex].Level;
}

uint8 GfDataObjEnemyBlade::GetBladeArtsRev(bool bInVirtual, uint32 InIndex) const
{
	return BladeData->Arts[InIndex].Rev;
}

uint32 GfDataObjEnemyBlade::GetBladeArtsExId(bool bInVirtual) const
{
	return BladeData->ArtsEx[0].Id;
}

uint8 GfDataObjEnemyBlade::GetBladeArtsExRev(bool bInVirtual) const
{
	return BladeData->ArtsEx[0].Rev;
}

uint32 GfDataObjEnemyBlade::GetBladeArtsEx2Id(bool bInVirtual) const
{
	return BladeData->ArtsEx[1].Id;
}

uint8 GfDataObjEnemyBlade::GetBladeArtsEx2Rev(bool bInVirtual) const
{
	return BladeData->ArtsEx[1].Rev;
}

uint32 GfDataObjEnemyBlade::GetBladeSupportArtsId(bool bInVirtual, uint32 InIndex) const
{
	return BladeData->SupportArts[InIndex].Id;
}

uint8 GfDataObjEnemyBlade::GetBladeSupportArtsRev(bool bInVirtual, uint32 InIndex) const
{
	return BladeData->SupportArts[InIndex].Rev;
}

uint32 GfDataObjEnemyBlade::GetPersonality() const
{
	return BladeData->Personality;
}

uint32 GfDataObjEnemyBlade::GetCoolTime() const
{
	return BladeData->CoolTime;
}

ui::Str GfDataObjEnemyBlade::GetName() const
{
	return GfDataBlade::GetName(ObjSetup->BladeId);
}

const char* GfDataObjEnemyBlade::GetModelResourceName() const
{
	return BladeData->ModelResource;
}

const char* GfDataObjEnemyBlade::GetMotionResourceName() const
{
	return BladeData->MotionResource;
}

const char* GfDataObjEnemyBlade::GetEffectResourceName() const
{
	return BladeData->EffectResource;
}

bool GfDataObjEnemyBlade::IsDispInitialExtraPart(uint32 InIndex) const
{
	if (uint8 ExtraPartDispBitmap = EnemyData->ExtraPartDispBitmap)
	{
		return mm::Bit::Test(ExtraPartDispBitmap, InIndex);
	}

	return BladeData->bExtraParts[InIndex];
}

bool GfDataObjEnemyBlade::IsEnableTarget() const
{
	return false;
}

GfEyeRotationType GfDataObjEnemyBlade::GetEyeRotationType() const
{
	return (GfEyeRotationType)BladeData->EyeRotationType;
}

uint32 GfDataObjEnemyBlade::GetFaceIconId() const
{
	return BladeData->StillId;
}

uint16 GfDataObjEnemyBlade::GetChestHeight() const
{
	return BladeData->ChestHeight;
}

uint16 GfDataObjEnemyBlade::GetLandingHeight() const
{
	return BladeData->LandingHeight;
}
