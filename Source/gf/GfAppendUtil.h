#pragma once

#include "gf.h"

MM_NAMESPACE(gf)

class GfAppendUtil : public mm::NoInstance
{
public:
	static void SetupWeapon(GfObjMountSlot InMountSlot, GfAppendInfo& InAppendInfo, uint32 InWeaponItemId, uint32 InDriverId, uint32 InBladeId);
	static void SetupPartyBlade(GfObjMountSlot InMountSlot, GfObjHandle InObjHandle, uint32 InWeaponItemId, uint32 InDriverId, uint32 InBladeId);
	static void SetupEnemy(GfObjMountSlot InMountSlot, GfObjHandle InObjHandle, GfObjHandle InBladeObjHandle, uint32 InArrangeId);
	static void SetupEnemyBlade(GfObjMountSlot InMountSlot, GfObjHandle InObjHandle, GfObjHandle InBladeObjHandle);
	static void SetupEnemyBladeWithNoDriver(GfObjMountSlot InMountSlot, GfObjHandle InObjHandle, uint32 InBladeId);
	static void SetupEventActViewerEnemy(GfObjMountSlot InMountSlot, GfObjHandle InObjHandle, uint32 InArrangeId);
	static void SetupBelongingDriver(GfObjHandle InObjHandle, uint32 InDriverId, bool bInSalvage);
	static void SetupBelongingNpc(GfObjHandle InObjHandle, uint32 InMountPoint, uint32 InMountResourceId, uint32 InMountPoint2, uint32 InMountResourceId2);
	static void SetupExtraModel(GfObjHandle InObjHandle, GfObjHandle InParentObjHandle);
};

MM_NAMESPACE_END()
