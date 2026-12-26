#pragma once

#include "gf.h"

MM_NAMESPACE(gf)

class GfDataParty : public mm::NoInstance
{
public:
	static GfPartyData& GetPartyData();
	static GfPartyMemberData& GetMemberData(uint32 InPartyIndex);
	static bool SetDriver(uint32 InPartyIndex, uint32 InDriverId);
	static uint32 GetDriverId(uint32 InPartyIndex);
	static const mm::Vec3& GetDriverSavedPosition(uint32 InPartyIndex);
	static const mm::Vec3& GetDriverSavedRotation(uint32 InPartyIndex);
	static const mm::Vec3& GetBladeSavedPosition(uint32 InPartyIndex);
	static const mm::Vec3& GetBladeSavedRotation(uint32 InPartyIndex);
	static uint32 GetFixedObjIndexForDriver(uint32 InPartyIndex);
	static uint32 GetFixedObjIndexForBlade(uint32 InPartyIndex, uint32 InBladeSlot);
	static uint32 GetFixedObjIndexForWeapon(uint32 InPartyIndex, uint32 InBladeSlot, uint32 InWeaponIndex);
	static uint32 GetDriverPartyIndex(uint32 InDriverId);
	static bool IsEmpty();
	static bool IsActivateMember(uint32 InId);
	static bool IsRideChar(uint32 InId);
	static bool IsPartyMember(uint32 InId);
	static bool IsPartyBattleMember(uint32 InId);
	static bool IsExistDriver(uint32 InDriverId);
	static bool IsExistBlade(uint32 InBladeId);
	static bool IsExistBlade(uint32 InPartyIndex, uint32 InBladeId);
};

MM_NAMESPACE_END()
