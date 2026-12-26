#pragma once

#include "gf.h"

#include "GfAssetSetupNpc.h"

MM_NAMESPACE(gf)

class GfAssetSetupNpc_Event : public GfAssetSetupNpc
{
public:
	MM_RTTI_CHILD(GfAssetSetupNpc_Event, GfAssetSetupNpc);

	virtual const char* GetAssetCategoryName() override;
	virtual const char* GetMotionFileName(GfAssetType InType) override;
	virtual const char* GetEventMotionFileName(GfAssetType InType) override;
	virtual const char* GetEventSoundAnimFileName(GfAssetType InType) override;
	virtual uint32 GetEventSoundAnimFileIndex() override;
	virtual GfAssetType GetAssetType() const override;
	virtual GfAssetType GetMotionAssetType() const override;
	virtual void Initialize(GfAssetHandle InAssetHandle, const GfObjParamsNpc& InParams) override;
};

MM_NAMESPACE_END()
