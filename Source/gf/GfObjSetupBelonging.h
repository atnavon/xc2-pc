#pragma once

#include "gf.h"

#include "GfAppend.h"
#include "GfObjSetup.h"

MM_NAMESPACE(gf)

struct GfObjParamsBelonging : GfObjParams
{
	GfAssetSetupBelonging* AssetSetup = nullptr;
	GfAppend Append;
	uint16 MountPoint = 0;
	uint16 MountResourceId = 0;
	uint16 MountPoint2 = 0;
	uint16 MountResourceId2 = 0;
	bool bDisp = true;
	bool bSalvage = false;
	uint32 DriverId = 0;

	GfObjParamsBelonging()
	{
		Type = GfObjType_Belonging;
		Layer = GfObjLayer_Game3;
	}
};

class GfObjSetupBelonging : public GfObjSetup
{
public:
	MM_RTTI_CHILD(GfObjSetupBelonging, GfObjSetup);

	explicit GfObjSetupBelonging(const GfObjParamsBelonging& InParams);
	virtual ~GfObjSetupBelonging() override;

	uint32 MountIndex = NO_INDEX;
};

MM_NAMESPACE_END()
