#include "GfAssetSetupEnemy_Blade.h"

#include "GfDataBlade.h"
#include "GfObjSetupEnemy.h"

const char* GfAssetSetupEnemy_Blade::GetModelFileName(GfAssetType InType)
{
	GfAssetResourceRef* ResourceRef = GetResourceRef(GetModelFileIndex());

	if (ResourceRef)
	{
		return ResourceRef->Path;
	}

	return ReplaceEnemyModel(GfDataBlade::GetModelResourceName(EnemyParams->BladeId), EnemyParams->Use == GfObjUse_EventCutscene);
}

const char* GfAssetSetupEnemy_Blade::GetMotionFileName(GfAssetType InType)
{
	if (InType != GetMotionAssetType())
	{
		return nullptr;
	}

	GfAssetResourceRef* ResourceRef = GetResourceRef(GetMotionFileIndex());

	if (ResourceRef)
	{
		return ResourceRef->Path;
	}

	return GfDataBlade::GetMotionResourceName(EnemyParams->BladeId);
}

const char* GfAssetSetupEnemy_Blade::GetRetargetMotionFileName(GfAssetType InType)
{
	return GetMotionFileName(InType);
}
