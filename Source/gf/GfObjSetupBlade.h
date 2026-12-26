#pragma once

#include "gf.h"

#include "GfObjSetup.h"

MM_NAMESPACE(gf)

struct GfObjParamsBlade : GfObjParams
{
	GfAssetSetupBlade* AssetSetup = nullptr;
	uint32 WeaponItemId = 0;
	uint32 BladeSlot = NO_INDEX;
	GfObjMountSlot WeaponMountSlot = GfObjMountSlot_Weapon;
	bool bStay = false;
	bool bStaying = true;
	bool bUseHood = false;
	bool bVolumeFadeControl = false;

	GfObjParamsBlade()
	{
		Type = GfObjType_Blade;
		Layer = GfObjLayer_Game1;
		bModelCameraClip = true;
		bModelCameraFade = true;
	}
};

class GfObjSetupBlade : public GfObjSetup
{
public:
	MM_RTTI_CHILD(GfObjSetupBlade, GfObjSetup);

	explicit GfObjSetupBlade(const GfObjParamsBlade& InParams);
	virtual ~GfObjSetupBlade() override;

public:
	uint32 BladeSlot = NO_INDEX;
	uint32 FormationIndex = NO_INDEX;
	bool bCondModel = false;
	GfObjParamsBlade Params;
};

MM_NAMESPACE_END()
