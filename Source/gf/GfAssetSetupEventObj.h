#pragma once

#include "gf.h"

#include "GfAssetSetup.h"

MM_NAMESPACE(gf)

class GfAssetSetupEventObj : public GfAssetSetup
{
public:
	MM_RTTI_CHILD(GfAssetSetupEventObj, GfAssetSetup);

	GfAssetSetupEventObj();
	virtual ~GfAssetSetupEventObj() override;
	virtual const char* GetModelFileName(GfAssetType InType) override;
	virtual const char* GetArchiveFileName(GfAssetType InType) override;
	virtual const char* GetEffectPointFileName(GfAssetType InType) override;
	virtual const char* GetEffectAnimFileName(GfAssetType InType) override;
	virtual const char* GetEffectFileName(GfAssetType InType) override;
	virtual uint32 GetModelFileIndex() override;
	virtual uint32 GetArchiveFileIndex() override;
	virtual uint32 GetEffectPointFileIndex() override;
	virtual uint32 GetEffectAnimFileIndex() override;
	virtual uint32 GetEffectFileIndex() override;
	virtual GfAssetType GetAssetType() const override;
	void Initialize(GfAssetHandle& InAssetHandle, const GfObjParamsEventObj& InParams);
};

MM_NAMESPACE_END()
