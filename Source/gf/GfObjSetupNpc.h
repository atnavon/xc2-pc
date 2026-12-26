#pragma once

#include "gf.h"

#include "GfObjSetup.h"

MM_NAMESPACE(gf)

struct GfObjParamsNpc : GfObjParams
{
	GfAssetSetupNpc* AssetSetup = nullptr;
	const char* Name = nullptr;
	uint16 MountPoint = 0;
	uint16 MountResourceId = 0;
	uint16 MountPoint2 = 0;
	uint16 MountResourceId2 = 0;

	GfObjParamsNpc()
	{
		Type = GfObjType_Npc;
		Layer = GfObjLayer_Game1;
		bModelCameraFade = true;
	}
};

class GfObjSetupNpc : public GfObjSetup
{
public:
	MM_RTTI_CHILD(GfObjSetupNpc, GfObjSetup);

	explicit GfObjSetupNpc(const GfObjParamsNpc& InParams);
	virtual ~GfObjSetupNpc() override;

	mm::Str32 AsmState = "S_idle";
	const char* Name = nullptr;
};

MM_NAMESPACE_END()
