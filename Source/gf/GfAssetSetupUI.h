#pragma once

#include "gf.h"

#include "GfAssetSetup.h"

MM_NAMESPACE(gf)

class GfAssetSetupUI : public GfAssetSetup
{
public:
	MM_RTTI_CHILD(GfAssetSetupUI, GfAssetSetup);

	GfAssetSetupUI();
	virtual ~GfAssetSetupUI() override;
	virtual const char* GetAssetCategoryName() override;
	virtual const char* GetModelFileName(GfAssetType InType) override;
	virtual const char* GetArchiveFileName(GfAssetType InType) override;
	virtual uint32 GetModelFileIndex() override;
	virtual uint32 GetArchiveFileIndex() override;
	virtual const char* GetPath() override;
	virtual GfAssetType GetAssetType() const override;
	virtual void Initialize(GfAssetHandle InAssetHandle, const GfObjParamsUI& InParams);
};

MM_NAMESPACE_END()
