#pragma once

#include "gf.h"

#include "GfAssetSetupEnemy.h"

MM_NAMESPACE(gf)

class GfAssetSetupEnemy_Event : public GfAssetSetupEnemy
{
public:
	MM_RTTI_CHILD(GfAssetSetupEnemy_Event, GfAssetSetupEnemy);

	virtual const char* GetAssetCategoryName() override;
	virtual const char* GetEventMotionFileName(GfAssetType InType) override;
	virtual const char* GetEventSoundAnimFileName(GfAssetType InType) override;
	virtual uint32 GetEventMotionFileIndex() override;
	virtual uint32 GetEventSoundAnimFileIndex() override;
	virtual const char* GetEventPath() override;
	virtual void Initialize(GfAssetHandle InAssetHandle, const GfObjParamsEnemy& InParams) override;
};

MM_NAMESPACE_END()
