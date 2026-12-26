#pragma once

#include "gf.h"

#include "GfObjSetup.h"

MM_NAMESPACE(gf)

struct GfObjParamsFieldObj : GfObjParams
{
	GfAssetSetupFieldObj* AssetSetup = nullptr;
	uint8 ParamIndex = 0;
	bool bDropItem = false;

	GfObjParamsFieldObj()
	{
		Type = GfObjType_FieldObj;
		Layer = GfObjLayer_Game1;
		bFadeIn = false;
	}
};

class GfObjSetupFieldObj : public GfObjSetup
{
public:
	MM_RTTI_CHILD(GfObjSetupFieldObj, GfObjSetup);

	explicit GfObjSetupFieldObj(const GfObjParamsFieldObj& InParams);
	virtual ~GfObjSetupFieldObj() override;

	uint32 DropItemParamId = 0;
	uint32 DropItemId = 0;
	float Distance = 0.0f;
	float InitWaitTime = 0.0f;
	float ExtraLifeTime = 0.0f;
	GfItemType ItemType = {};
	uint32 ItemId = 0;
	uint32 Gold = 0;
	uint32 EtherCube = 0;
};

MM_NAMESPACE_END()
