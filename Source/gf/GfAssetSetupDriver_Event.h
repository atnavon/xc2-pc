#pragma once

#include "gf.h"

#include "GfAssetSetupDriver.h"

MM_NAMESPACE(gf)

class GfAssetSetupDriver_Event : public GfAssetSetupDriver
{
public:
	MM_RTTI_CHILD(GfAssetSetupDriver_Event, GfAssetSetupDriver);

	virtual const char* GetAssetCategoryName() override;
	virtual const char* GetEventMotionFileName(GfAssetType InType) override;
	virtual const char* GetEventSoundAnimFileName(GfAssetType InType) override;
	virtual uint32 GetEventMotionFileIndex() override;
	virtual uint32 GetEventSoundAnimFileIndex() override;
	virtual const char* GetEventPath() override;
};

MM_NAMESPACE_END()
