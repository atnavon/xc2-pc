#pragma once

#include "gf.h"

#include "GfAssetSetupDriver.h"

MM_NAMESPACE(gf)

class GfAssetSetupDriver_UI : public GfAssetSetupDriver
{
public:
	MM_RTTI_CHILD(GfAssetSetupDriver_UI, GfAssetSetupDriver);

	virtual const char* GetUIMotionFileName(GfAssetType InType) override;
	virtual const char* GetUISoundAnimFileName(GfAssetType InType) override;
	virtual uint32 GetUIMotionFileIndex() override;
	virtual uint32 GetUISoundAnimFileIndex() override;
	virtual GfAssetType GetEventMotionAssetType() const override;
	virtual void Initialize(GfAssetHandle InAssetHandle, const GfObjParamsDriver& InParams) override;
};

MM_NAMESPACE_END()
