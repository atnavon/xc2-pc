#pragma once

#include "gf.h"

#include "GfAssetSetupMob.h"

MM_NAMESPACE(gf)

class GfAssetSetupMob_Event : public GfAssetSetupMob
{
public:
	MM_RTTI_CHILD(GfAssetSetupMob_Event, GfAssetSetupMob);

	virtual const char* GetAssetCategoryName() override;
	virtual const char* GetEventSoundAnimFileName(GfAssetType InType) override;
	virtual uint32 GetEventSoundAnimFileIndex() override;
	virtual const char* GetEventPath() override;
	virtual void Initialize(GfAssetHandle InAssetHandle, const GfObjParamsMob& InParams) override;
};

MM_NAMESPACE_END()
