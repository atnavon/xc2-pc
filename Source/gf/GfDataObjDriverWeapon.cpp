#include "GfDataObjDriverWeapon.h"

#include "GfBdat_ITM_PcWpn.h"
#include "GfDataBlade.h"
#include "GfDataDriver.h"
#include "GfDataItem.h"
#include "GfDataObjAcc.h"
#include "GfDataParty.h"
#include "GfDataWeapon.h"
#include "GfGameParty.h"
#include "GfObjAcc.h"
#include "GfObjCommon.h"
#include "GfObjSetup.h"
#include "GfObjUtil.h"

#include "ui/Str.h"

GfDataObjDriverWeapon::GfDataObjDriverWeapon(GfObjHandle InObjHandle)
{
	ObjHandle = InObjHandle;

	GfObjAcc ObjAcc(InObjHandle);

	WeaponItemId = ObjAcc.GetId();
}

GfDataObjDriverWeapon::GfDataObjDriverWeapon(uint32 InObjId)
{
	WeaponItemId = InObjId;
}

bool GfDataObjDriverWeapon::IsValid() const
{
	return WeaponItemId != 0;
}

uint32 GfDataObjDriverWeapon::GetId() const
{
	return WeaponItemId;
}

GfObjType GfDataObjDriverWeapon::GetType() const
{
	return GfObjType_DriverWeapon;
}

GfAttribute GfDataObjDriverWeapon::GetAttribute(bool bInVirtual, uint32 InBladeSlot) const
{
	if (not ObjHandle)
	{
		return GfAttribute_None;
	}

	uint32 PartyIndex = GfObjUtil::GetSetup(ObjHandle)->PartyIndex;

	if (PartyIndex == NO_INDEX)
	{
		return GfAttribute_None;
	}

	GfObjHandle BladeObjHandle = GfGameParty::GetHandleBlade(PartyIndex, InBladeSlot);
	GfDataObjAcc BladeDataAcc(BladeObjHandle);

	return BladeDataAcc.GetAttribute();
}

uint32 GfDataObjDriverWeapon::GetWeaponItemId(bool bInVirtual, uint32 InBladeSlot) const
{
	return WeaponItemId;
}

uint32 GfDataObjDriverWeapon::GetWeaponTypeId(bool bInVirtual, uint32 InBladeSlot) const
{
	return GfDataWeapon::GetTypeId(WeaponItemId);
}

uint32 GfDataObjDriverWeapon::GetActiveBladeSlot(bool bInVirtual) const
{
	if (not ObjHandle)
	{
		return NO_INDEX;
	}

	uint32 PartyIndex = GfObjUtil::GetSetup(ObjHandle)->PartyIndex;

	if (PartyIndex == NO_INDEX)
	{
		return NO_INDEX;
	}

	uint32 DriverId = GfDataParty::GetDriverId(PartyIndex);

	if (not DriverId)
	{
		return NO_INDEX;
	}

	uint32 BladeSlotCount = GfDataDriver::GetBladeSlotCount(DriverId);

	for (uint32 i = 0; i < BladeSlotCount; ++i)
	{
		uint32 BladeId = GfDataDriver::GetBladeId(DriverId, i);

		if (BladeId and GfDataBlade::GetWeaponItemId(BladeId) == WeaponItemId)
		{
			return i;
		}
	}

	return NO_INDEX;
}

uint32 GfDataObjDriverWeapon::GetWeaponDamage(bool bInVirtual) const
{
	return ITM_PcWpn_Damage(WeaponItemId);
}

uint32 GfDataObjDriverWeapon::GetWeaponStability(bool bInVirtual) const
{
	return ITM_PcWpn_Stability(WeaponItemId);
}

ui::Str GfDataObjDriverWeapon::GetName() const
{
	return GfDataItem::GetName(WeaponItemId);
}

bool GfDataObjDriverWeapon::IsEnableTarget() const
{
	return false;
}
