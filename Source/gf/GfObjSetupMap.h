#pragma once

#include "gf.h"

#include "GfObjSetup.h"

MM_NAMESPACE(gf)

struct GfObjParamsMap : GfObjParams
{
	GfAssetSetupMap* AssetSetup = nullptr;
	bool bMap = false;

	GfObjParamsMap()
	{
		Type = GfObjType_Map;
	}
};

class GfObjSetupMap : public GfObjSetup
{
public:
	MM_RTTI_CHILD(GfObjSetupMap, GfObjSetup);

	explicit GfObjSetupMap(const GfObjParamsMap& InParams);
	virtual ~GfObjSetupMap() override;

	uint32 MapId = 0;
	uint32 MapJumpId = 0;
	bool bGameMap = false;
};

MM_NAMESPACE_END()
