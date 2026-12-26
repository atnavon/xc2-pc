#pragma once

#include "gf.h"

#include "GfAppend.h"
#include "GfObjSetup.h"

MM_NAMESPACE(gf)

struct GfObjParamsExtra : GfObjParams
{
	GfAssetSetupExtra* AssetSetup = nullptr;
	GfAppend Append;
	uint16 MountResourceId = 0;
	mm::Str16 MountBone;

	GfObjParamsExtra()
	{
		Type = GfObjType_Extra;
		Layer = GfObjLayer_Game3;
	}
};

class GfObjSetupExtra : public GfObjSetup
{
public:
	MM_RTTI_CHILD(GfObjSetupExtra, GfObjSetup);

	explicit GfObjSetupExtra(const GfObjParamsExtra& InParams);
	virtual ~GfObjSetupExtra() override;

	uint32 MountIndex = NO_INDEX;
};

MM_NAMESPACE_END()
