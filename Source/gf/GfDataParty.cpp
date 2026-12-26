#include "GfDataParty.h"

#include "GfDataBlade.h"
#include "GfDataDriver.h"
#include "GfDataManager.h"
#include "GfSaveData.h"

GfPartyData& GfDataParty::GetPartyData()
{
	return GfDataManager::GetGameData().Party;
}

GfPartyMemberData& GfDataParty::GetMemberData(uint32 InPartyIndex)
{
	return GetPartyData().Members[InPartyIndex];
}

bool GfDataParty::SetDriver(uint32 InPartyIndex, uint32 InDriverId)
{
	GfPartyMemberData& MemberData = GetMemberData(InPartyIndex);
	uint32 PrevDriverId = MemberData.DriverId;

	MemberData.DriverId = InDriverId;
	MemberData.DriverHierarchy = 0;
	MemberData.BladeHierarchy = 0;

	return PrevDriverId != InDriverId;
}

uint32 GfDataParty::GetDriverId(uint32 InPartyIndex)
{
	return GetMemberData(InPartyIndex).DriverId;
}

const mm::Vec3& GfDataParty::GetDriverSavedPosition(uint32 InPartyIndex)
{
	GfGameData& GameData = GfDataManager::GetGameData();

	return GameData.Map.DriverPositions[InPartyIndex];
}

const mm::Vec3& GfDataParty::GetDriverSavedRotation(uint32 InPartyIndex)
{
	GfGameData& GameData = GfDataManager::GetGameData();

	return GameData.Map.DriverRotations[InPartyIndex];
}

const mm::Vec3& GfDataParty::GetBladeSavedPosition(uint32 InPartyIndex)
{
	GfGameData& GameData = GfDataManager::GetGameData();

	return GameData.Map.BladePositions[InPartyIndex];
}

const mm::Vec3& GfDataParty::GetBladeSavedRotation(uint32 InPartyIndex)
{
	GfGameData& GameData = GfDataManager::GetGameData();

	return GameData.Map.BladeRotations[InPartyIndex];
}

uint32 GfDataParty::GetFixedObjIndexForDriver(uint32 InPartyIndex)
{
	return InPartyIndex;
}

uint32 GfDataParty::GetFixedObjIndexForBlade(uint32 InPartyIndex, uint32 InBladeSlot)
{
	return GF_PARTY_ACTIVE_MAX + (GF_DRIVER_BLADE_SLOT_MAX_WITH_RULE * InPartyIndex) + InBladeSlot;
}

uint32 GfDataParty::GetFixedObjIndexForWeapon(uint32 InPartyIndex, uint32 InBladeSlot, uint32 InWeaponIndex)
{
	constexpr uint32 BladeWeaponCount = GF_BLADE_WEAPON_SLOT_MAX * 2;
	constexpr uint32 DriverWeaponCount = BladeWeaponCount * GF_DRIVER_BLADE_SLOT_MAX_WITH_RULE;
	constexpr uint32 WeaponStart = GF_PARTY_ACTIVE_MAX + GF_DRIVER_BLADE_SLOT_MAX_WITH_RULE * GF_PARTY_ACTIVE_MAX;

	return WeaponStart + (DriverWeaponCount * InPartyIndex) + (BladeWeaponCount * InBladeSlot) + InWeaponIndex;
}

uint32 GfDataParty::GetDriverPartyIndex(uint32 InDriverId)
{
	if (not InDriverId)
	{
		return NO_INDEX;
	}

	for (uint32 i = 0; i < GF_PARTY_MAX; ++i)
	{
		if (GetMemberData(i).DriverId == InDriverId)
		{
			return i;
		}
	}

	return NO_INDEX;
}

bool GfDataParty::IsEmpty()
{
	for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
	{
		if (GetMemberData(i).DriverId)
		{
			return false;
		}
	}

	return true;
}

bool GfDataParty::IsActivateMember(uint32 InId)
{
	if (GfDataDriver::IsValidId(InId))
	{
		if (GfDataDriver::IsActivateUnuse(InId))
		{
			return false;
		}
	}
	else if (GfDataBlade::IsValidId(InId))
	{
		if (InId != GfBladeId_Nia)
		{
			uint32 DriverId = GfDataBlade::GetDriverId(InId);

			if (not DriverId)
			{
				return false;
			}

			if (GfDataDriver::IsActivateUnuse(DriverId))
			{
				return false;
			}
		}

		if (GfDataBlade::IsActivateMercenaryTeam(InId))
		{
			return false;
		}

		if (GfDataBlade::IsActivateUnuse(InId))
		{
			return false;
		}
	}
	else
	{
		return false;
	}

	return true;
}

bool GfDataParty::IsRideChar(uint32 InId)
{
	return mm::OneOf(InId, GfDriverId_Nia, GfBladeId_Byakko);
}

bool GfDataParty::IsPartyMember(uint32 InId)
{
	uint32 DriverId = 0;

	if (GfDataDriver::IsValidId(InId))
	{
		DriverId = InId;
	}
	else if (GfDataBlade::IsValidId(InId))
	{
		DriverId = GfDataBlade::GetDriverId(InId);
	}

	if (not GfDataDriver::IsActivatePartyAll(DriverId))
	{
		return false;
	}

	return true;
}

bool GfDataParty::IsPartyBattleMember(uint32 InId)
{
	uint32 DriverId = 0;

	if (GfDataDriver::IsValidId(InId))
	{
		DriverId = InId;
	}
	else if (GfDataBlade::IsValidId(InId))
	{
		DriverId = GfDataBlade::GetDriverId(InId);
	}

	if (not GfDataDriver::IsActivateParty(DriverId))
	{
		return false;
	}

	for (uint32 i = 0; i < GF_PARTY_MAX; ++i)
	{
		if (GetMemberData(i).DriverId == DriverId)
		{
			return true;
		}
	}

	return false;
}

bool GfDataParty::IsExistDriver(uint32 InDriverId)
{
	for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
	{
		if (GetDriverId(i) == InDriverId)
		{
			return true;
		}
	}

	return false;
}

bool GfDataParty::IsExistBlade(uint32 InBladeId)
{
	if (InBladeId)
	{
		for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
		{
			if (IsExistBlade(i, InBladeId))
			{
				return true;
			}
		}
	}

	return false;
}

bool GfDataParty::IsExistBlade(uint32 InPartyIndex, uint32 InBladeId)
{
	if (InPartyIndex == NO_INDEX)
	{
		return false;
	}

	if (uint32 DriverId = GetDriverId(InPartyIndex))
	{
		if (GfDataDriver::GetBladeSlot(DriverId, InBladeId) != NO_INDEX)
		{
			return true;
		}
	}

	return false;
}
