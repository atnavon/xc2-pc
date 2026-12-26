#pragma once

#include "gf.h"

#include "GfAssetSetupEnemy.h"

MM_NAMESPACE(gf)

class GfAssetSetupEnemy_Blade : public GfAssetSetupEnemy
{
public:
	MM_RTTI_CHILD(GfAssetSetupEnemy_Blade, GfAssetSetupEnemy);

	virtual const char* GetModelFileName(GfAssetType InType) override;
	virtual const char* GetMotionFileName(GfAssetType InType) override;
	virtual const char* GetRetargetMotionFileName(GfAssetType InType) override;
};

MM_NAMESPACE_END()
