#pragma once

#include "gf.h"

#include "GfAssetSetupBlade.h"

MM_NAMESPACE(gf)

class GfAssetSetupBlade_Event : public GfAssetSetupBlade
{
public:
	MM_RTTI_CHILD(GfAssetSetupBlade_Event, GfAssetSetupBlade);

	virtual const char* GetAssetCategoryName() override;
	virtual const char* GetModelFileName(GfAssetType InType) override;
	virtual const char* GetArchiveFileName(GfAssetType InType) override;
	virtual const char* GetRetargetMotionFileName(GfAssetType InType) override;
	virtual const char* GetEventMotionFileName(GfAssetType InType) override;
	virtual const char* GetEventSoundAnimFileName(GfAssetType InType) override;
	virtual uint32 GetEventMotionFileIndex() override;
	virtual uint32 GetEventSoundAnimFileIndex() override;
	virtual const char* GetEventPath() override;
};

MM_NAMESPACE_END()
