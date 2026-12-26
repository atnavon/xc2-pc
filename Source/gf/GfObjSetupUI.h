#pragma once

#include "gf.h"

#include "GfObjSetup.h"

MM_NAMESPACE(gf)

struct GfObjParamsUI : GfObjParams
{
	GfAssetSetupUI* AssetSetup = nullptr;
	const char* Name = nullptr;
	bool bBigObj = false;

	GfObjParamsUI()
	{
		Type = GfObjType_UI;
		Layer = GfObjLayer_UI1;
	}
};

class GfObjSetupUI : public GfObjSetup
{
public:
	MM_RTTI_CHILD(GfObjSetupUI, GfObjSetup);

	explicit GfObjSetupUI(const GfObjParamsUI& InParams);
	virtual ~GfObjSetupUI() override;
};

MM_NAMESPACE_END()
