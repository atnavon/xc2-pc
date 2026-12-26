#pragma once

#include "gf.h"

#include "GfObjSetup.h"

#include "mm/InlineString.h"

MM_NAMESPACE(gf)

struct GfObjParamsEventObj : GfObjParams
{
	GfAssetSetupEventObj* AssetSetup = nullptr;

	GfObjParamsEventObj()
	{
		Type = GfObjType_EventObj;
		Layer = GfObjLayer_Event1;
	}
};

class GfObjSetupEventObj : public GfObjSetup
{
public:
	MM_RTTI_CHILD(GfObjSetupEventObj, GfObjSetup);

	explicit GfObjSetupEventObj(const GfObjParamsEventObj& InParams);
	virtual ~GfObjSetupEventObj() override;

	mm::Str128 ModelFileName;
};

MM_NAMESPACE_END()
