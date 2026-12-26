#pragma once

#include "gf.h"

#include "GfAppend.h"
#include "GfAppendHandles.h"
#include "GfObjSetup.h"

MM_NAMESPACE(gf)

struct GfObjParamsWeapon : GfObjParams
{
	GfAssetSetupWeapon* AssetSetup = nullptr;
	uint32 BladeSlot = NO_INDEX;
	GfObjHandle PartyOwnerObjHandle;
	uint32 DriverId = 0;
	uint32 BladeId = 0;
	uint8 Hand = UINT8_MAX;
	bool bStay = false;
	bool bStaying = false;
	bool bEnemyBladeWithNoDriver = false;
	GfObjMountSlot MountSlot = GfObjMountSlot_Weapon;
	GfAppend Append;
	GfAppendHandles FallbackAppendHandles;

	GfObjParamsWeapon()
	{
		Type = GfObjType_DriverWeapon;
		Layer = GfObjLayer_Game3;
	}
};

class GfObjSetupWeapon : public GfObjSetup
{
public:
	MM_RTTI_CHILD(GfObjSetupWeapon, GfObjSetup);

	explicit GfObjSetupWeapon(const GfObjParamsWeapon& InParams);
	virtual ~GfObjSetupWeapon() override;

	uint32 BladeSlot = NO_INDEX;
	uint32 MountIndex = NO_INDEX;
	bool bBattle = false;
	bool bAlternate = false;
	GfObjParamsWeapon Params;
};

MM_NAMESPACE_END()
