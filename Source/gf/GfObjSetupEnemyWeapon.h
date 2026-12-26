#pragma once

#include "gf.h"

#include "GfAppend.h"
#include "GfObjSetup.h"

MM_NAMESPACE(gf)

struct GfObjParamsEnemyWeapon : GfObjParams
{
	GfAssetSetupEnemyWeapon* AssetSetup = nullptr;
	uint32 ArrangeId = 0;
	GfObjHandle BladeObjHandle;
	GfObjMountSlot MountSlot = GfObjMountSlot_Weapon;
	GfAppend Append;

	GfObjParamsEnemyWeapon()
	{
		Type = GfObjType_EnemyWeapon;
		Layer = GfObjLayer_Game3;
	}
};

class GfObjSetupEnemyWeapon : public GfObjSetup
{
public:
	MM_RTTI_CHILD(GfObjSetupEnemyWeapon, GfObjSetup);

	explicit GfObjSetupEnemyWeapon(const GfObjParamsEnemyWeapon& InParams);
	virtual ~GfObjSetupEnemyWeapon() override;

	uint32 MountIndex = NO_INDEX;
};

MM_NAMESPACE_END()
