#pragma once

#include "gf.h"

#include "GfAppend.h"
#include "GfAssetSetup.h"

MM_NAMESPACE(gf)

class GfAssetSetupBelonging : public GfAssetSetup
{
public:
	MM_RTTI_CHILD(GfAssetSetupBelonging, GfAssetSetup);

	GfAssetSetupBelonging();
	virtual ~GfAssetSetupBelonging() override;
	virtual const char* GetModelFileName(GfAssetType InType) override;
	virtual const char* GetArchiveFileName(GfAssetType InType) override;
	virtual const char* GetMotionFileName(GfAssetType InType) override;
	virtual uint32 GetModelFileIndex() override;
	virtual uint32 GetArchiveFileIndex() override;
	virtual const char* GetPath() override;
	virtual GfAssetType GetAssetType() const override;
	void Initialize(GfAssetHandle InAssetHandle, const GfObjParamsBelonging& InParams);

private:
	GfAppend Append;
};

MM_NAMESPACE_END()
