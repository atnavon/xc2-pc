#include "GfDataWeapon.h"

#include "GfBdat_ITM_PcWpn.h"
#include "GfBdat_ITM_PcWpnChip.h"
#include "GfBdat_ITM_PcWpnType.h"
#include "GfBdat_MSG_itm_pcwpn_ms.h"
#include "GfBdat_MSG_itm_pcwpntype_ms.h"
#include "GfBdat_RSC_PcWpn.h"

#include "ui/Str.h"

uint32 GfDataWeapon::GetTypeId(uint32 InWeaponItemId)
{
	return ITM_PcWpn_WpnType(InWeaponItemId);
}

uint32 GfDataWeapon::GetEnhance(uint32 InWeaponItemId)
{
	return ITM_PcWpn_Enhance1(InWeaponItemId);
}

uint32 GfDataWeapon::GetDamage(uint32 InWeaponItemId)
{
	return ITM_PcWpn_Damage(InWeaponItemId);
}

uint32 GfDataWeapon::GetGuardRate(uint32 InWeaponItemId)
{
	return ITM_PcWpn_GuardRate(InWeaponItemId);
}

uint32 GfDataWeapon::GetCriticalRate(uint32 InWeaponItemId)
{
	return ITM_PcWpn_CriRate(InWeaponItemId);
}

uint32 GfDataWeapon::GetStability(uint32 InWeaponItemId)
{
	return ITM_PcWpn_Stability(InWeaponItemId);
}

uint32 GfDataWeapon::GetNewWeapon(uint32 InWeaponItemId, uint32 InChipItemId)
{
	uint32 TableNumber = 0;

#ifdef SWITCH2_EDITION
	TableNumber = ITM_PcWpn_ChipTableNumber(InWeaponItemId);
#endif

	if (TableNumber == 0)
	{
		TableNumber = GetTypeId(InWeaponItemId);
	}

	if (TableNumber == 0)
	{
		return 0;
	}

	return ITM_PcWpnChip_CreateWpn(InChipItemId, TableNumber - 1);
}

ui::Str GfDataWeapon::GetName(uint32 InWeaponItemId)
{
	return ui::Str(itm_pcwpn_ms, ITM_PcWpn_Name(InWeaponItemId));
}

ui::Str GfDataWeapon::GetTypeName(uint32 InWeaponTypeId)
{
	return ui::Str(itm_pcwpntype_ms, ITM_PcWpnType_Name(InWeaponTypeId));
}

ui::Str GfDataWeapon::GetTypeNameByItem(uint32 InWeaponItemId)
{
	uint32 WeaponTypeId = GetTypeId(InWeaponItemId);

	if (not WeaponTypeId)
	{
		return ui::Str();
	}

	return GfDataWeapon::GetTypeName(WeaponTypeId);
}

uint32 GfDataWeapon::GetAsmWeaponTypeId(uint32 InWeaponTypeId)
{
	if (not InWeaponTypeId)
	{
		return 0;
	}

	return ITM_PcWpnType_Motion(InWeaponTypeId);
}

uint32 GfDataWeapon::GetEffectWeaponTypeId(uint32 InWeaponTypeId)
{
	if (not InWeaponTypeId)
	{
		return 0;
	}

	if (InWeaponTypeId == GfWeaponTypeId_Broadsword)
	{
		return GfWeaponTypeId_Broadsword;
	}

	return ITM_PcWpnType_Motion(InWeaponTypeId);
}

const char* GfDataWeapon::GetModelResourceName(uint32 InResourceId)
{
	return RSC_PcWpn_Model(InResourceId);
}

const char* GfDataWeapon::GetMotionResourceName(uint32 InResourceId)
{
	return RSC_PcWpn_Motion(InResourceId);
}
