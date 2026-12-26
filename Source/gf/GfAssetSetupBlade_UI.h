#pragma once

#include "gf.h"

#include "GfAssetSetupBlade.h"

MM_NAMESPACE(gf)

class GfAssetSetupBlade_UI : public GfAssetSetupBlade
{
public:
	MM_RTTI_CHILD(GfAssetSetupBlade_UI, GfAssetSetupBlade);

	virtual const char* GetUIMotionFileName(GfAssetType InType) override;
	virtual const char* GetUISoundAnimFileName(GfAssetType InType) override;
	virtual uint32 GetUIMotionFileIndex() override;
	virtual uint32 GetUISoundAnimFileIndex() override;
	virtual GfAssetType GetAssetType() const override;
	virtual GfAssetType GetAssetTypeMot() const override;
	virtual GfAssetType GetAssetTypeEventMot() const override;
	virtual GfAssetType GetAssetTypeEfb() const override;
};

MM_NAMESPACE_END()
