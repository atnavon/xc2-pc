#pragma once

#include "gf.h"

#include "GfObjSetup.h"

MM_NAMESPACE(gf)

struct GfObjParamsMob : GfObjParams
{
	GfAssetSetupMob* AssetSetup = nullptr;
	uint16 MountPoint = 0;
	uint16 MountResourceId = 0;
	uint16 MountPoint2 = 0;
	uint16 MountResourceId2 = 0;

	GfObjParamsMob()
	{
		Type = GfObjType_Mob;
		Layer = GfObjLayer_Game1;
		bModelCameraFade = true;
	}
};

class GfObjSetupMob : public GfObjSetup
{
public:
	MM_RTTI_CHILD(GfObjSetupMob, GfObjSetup);

	explicit GfObjSetupMob(const GfObjParamsMob& InParams);
	virtual ~GfObjSetupMob() override;

	mm::Str32 AsmState = "S_idle";
	uint8 MotionSpeed = 100;
};

MM_NAMESPACE_END()
