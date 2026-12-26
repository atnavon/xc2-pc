#pragma once

#include "gf.h"

#include "GfAssetSetupDriver.h"

MM_NAMESPACE(gf)

class GfAssetSetupDriver_Salvage : public GfAssetSetupDriver
{
public:
	MM_RTTI_CHILD(GfAssetSetupDriver_Salvage, GfAssetSetupDriver);

	virtual const char* GetAssetCategoryName() override;
	virtual const char* GetModelFileName(GfAssetType InType) override;
	virtual const char* GetArchiveFileName(GfAssetType InType) override;
	virtual const char* GetSalvageMotionFileName(GfAssetType InType) override;
	virtual const char* GetSalvageSoundAnimFileName(GfAssetType InType) override;
	virtual uint32 GetSalvageMotionFileIndex() override;
	virtual uint32 GetSalvageSoundAnimFileIndex() override;
	virtual void Initialize(GfAssetHandle InAssetHandle, const GfObjParamsDriver& InParams) override;
};

MM_NAMESPACE_END()
