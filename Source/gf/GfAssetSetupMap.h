#pragma once

#include "gf.h"

#include "GfAssetSetup.h"

MM_NAMESPACE(gf)

class GfAssetSetupMap : public GfAssetSetup
{
public:
	MM_RTTI_CHILD(GfAssetSetupMap, GfAssetSetup);

	GfAssetSetupMap();
	virtual ~GfAssetSetupMap() override;
	virtual const char* GetModelFileName(GfAssetType InType) override;
	virtual const char* GetEffectFileName(GfAssetType InType) override;
	virtual uint32 GetModelFileIndex() override;
	virtual uint32 GetEffectFileIndex() override;
	virtual const char* GetPath() override;
	virtual GfAssetType GetAssetType() const override;
	virtual void RequestCoreResource(GfAssetPack* InAssetPack, GfAssetHandle InAssetHandle, GfAssetType InType) override;
	virtual const char* GetColiFileName(GfAssetType InType);
	virtual uint32 GetColiFileIndex();
	virtual const char* GetNaviFileName(GfAssetType InType);
	virtual uint32 GetNaviFileIndex();
	void Initialize(GfAssetHandle InAssetHandle, const GfObjParamsMap& InParams);

private:
	bool bMap = false;
	mm::Str128 EffectFileName;
};

MM_NAMESPACE_END()
