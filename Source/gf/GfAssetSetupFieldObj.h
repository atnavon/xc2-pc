#pragma once

#include "gf.h"

#include "GfAssetSetup.h"

MM_NAMESPACE(gf)

class GfAssetSetupFieldObj : public GfAssetSetup
{
public:
	MM_RTTI_CHILD(GfAssetSetupFieldObj, GfAssetSetup);

	GfAssetSetupFieldObj();
	virtual ~GfAssetSetupFieldObj() override;
	virtual const char* GetModelFileName(GfAssetType InType) override;
	virtual const char* GetEffectAnimFileName(GfAssetType InType) override;
	virtual uint32 GetModelFileIndex() override;
	virtual uint32 GetEffectAnimFileIndex() override;
	virtual const char* GetPath() override;
	virtual GfAssetType GetAssetType() const override;
	void Initialize(GfAssetHandle& InAssetHandle, const GfObjParamsFieldObj& InParams);
};

MM_NAMESPACE_END()
