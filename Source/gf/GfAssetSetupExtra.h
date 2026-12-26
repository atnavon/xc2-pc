#pragma once

#include "gf.h"

#include "GfAppend.h"
#include "GfAssetSetup.h"

MM_NAMESPACE(gf)

class GfAssetSetupExtra : public GfAssetSetup
{
public:
	MM_RTTI_CHILD(GfAssetSetupExtra, GfAssetSetup);

	GfAssetSetupExtra();
	virtual ~GfAssetSetupExtra() override;
	virtual const char* GetModelFileName(GfAssetType InType) override;
	virtual const char* GetArchiveFileName(GfAssetType InType) override;
	virtual const char* GetMotionFileName(GfAssetType InType) override;
	virtual const char* GetSoundAnimFileName(GfAssetType InType) override;
	virtual uint32 GetModelFileIndex() override;
	virtual uint32 GetArchiveFileIndex() override;
	virtual uint32 GetMotionFileIndex() override;
	virtual uint32 GetSoundAnimFileIndex() override;
	virtual const char* GetPath() override;
	virtual GfAssetType GetAssetType() const override;
	virtual void Initialize(GfAssetHandle InAssetHandle, const GfObjParamsExtra& InParams);

private:
	GfAppend Append;
};

MM_NAMESPACE_END()
