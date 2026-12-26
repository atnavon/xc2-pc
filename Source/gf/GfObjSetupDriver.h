#pragma once

#include "gf.h"

#include "GfObjSetup.h"

MM_NAMESPACE(gf)

struct GfObjParamsDriverWeaponInfo
{
	GfAttribute Attribute = GfAttribute_None;
	uint32 TypeId = 0;
	uint16 BladeId = 0;
};

struct GfObjParamsDriver : GfObjParams
{
	GfAssetSetupDriver* AssetSetup = nullptr;
	uint32 WeaponItemId = 0;
	uint32 WeaponTypeId = 0;
	uint32 BladeId = 0;
	float Health = 1.0f;
	bool bHideJiji = false;
	mm::InlineVector<GfObjParamsDriverWeaponInfo, 32> WeaponInfos;

	GfObjParamsDriver()
	{
		Type = GfObjType_Driver;
		Layer = GfObjLayer_Game1;
		bModelCameraClip = true;
		bModelCameraFade = true;
	}
};

class GfObjSetupDriver : public GfObjSetup
{
public:
	MM_RTTI_CHILD(GfObjSetupDriver, GfObjSetup);

	explicit GfObjSetupDriver(const GfObjParamsDriver& InParams);
	virtual ~GfObjSetupDriver() override;

	uint32 FormationIndex = NO_INDEX;
	GfObjParamsDriver Params;
};

MM_NAMESPACE_END()
