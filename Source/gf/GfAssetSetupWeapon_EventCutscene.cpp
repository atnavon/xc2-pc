#include "GfAssetSetupWeapon_EventCutscene.h"

#include "GfAssetFiles.h"
#include "GfAssetManager.h"
#include "GfAssetPack.h"
#include "GfObjSetup.h"

const char* GfAssetSetupWeapon_EventCutscene::GetEventMotionFileName(GfAssetType InType)
{
	if (InType != GfAssetType_Temp)
	{
		return nullptr;
	}

	return GfAssetSetupWeapon::GetMotionFileName(InType);
}

uint32 GfAssetSetupWeapon_EventCutscene::GetEventMotionFileIndex()
{
	return GfAssetFileIndex_Weapon_MotionEvent;
}

const char* GfAssetSetupWeapon_EventCutscene::GetEventPath()
{
	return "/event/mot/";
}

void GfAssetSetupWeapon_EventCutscene::Initialize(GfAssetHandle InAssetHandle, const GfObjParamsWeapon& InParams)
{
	GfAssetSetupWeapon::Initialize(InAssetHandle, InParams);

	if (not CheckValidResource())
	{
		return;
	}

	GfAssetFilesInfo FilesInfo;

	FilesInfo.Setup(AssetHandle, ObjParams->Priority);
	FilesInfo.SetAssetType(GfAssetType_Temp);

	if (const char* EventMotionFileName = GetEventMotionFileName(FilesInfo.AssetType))
	{
		FilesInfo.SetAssetName(EventMotionFileName);
		FilesInfo.AddAssetName("Evt");

		GfAssetPack* EventMotionAssetPack = GfAssetManager::CreateAssetPack(FilesInfo);

		if (not SetupResourceRef(EventMotionAssetPack, GetEventMotionFileIndex(), EventMotionFileName))
		{
			EventMotionAssetPack->AddResource(GetEventMotionFileIndex(), "%s%s.mot", GetEventPath(), EventMotionFileName);
		}
	}
}
