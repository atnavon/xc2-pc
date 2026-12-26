#pragma once

#include "gf.h"

#include "GfAssetSetupWeapon.h"

MM_NAMESPACE(gf)

class GfAssetSetupWeapon_EventCutscene : public GfAssetSetupWeapon
{
public:
	MM_RTTI_CHILD(GfAssetSetupWeapon_EventCutscene, GfAssetSetupWeapon);

	virtual const char* GetEventMotionFileName(GfAssetType InType) override;
	virtual uint32 GetEventMotionFileIndex() override;
	virtual const char* GetEventPath() override;
	virtual void Initialize(GfAssetHandle InAssetHandle, const GfObjParamsWeapon& InParams) override;
};

MM_NAMESPACE_END()
