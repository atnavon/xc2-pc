#include "GfAssetSetupMob_Event.h"

#include "GfAssetFiles.h"
#include "GfAssetManager.h"
#include "GfAssetPack.h"
#include "GfDataMob.h"
#include "GfObjSetupMob.h"

const char* GfAssetSetupMob_Event::GetAssetCategoryName()
{
	return "Evt";
}

const char* GfAssetSetupMob_Event::GetEventSoundAnimFileName(GfAssetType InType)
{
	if (InType != GetAssetType())
	{
		return nullptr;
	}

	const char* Path = GfDataMob::GetMotionResourceName(ObjId);

	if (mm::String::IsNullOrEmpty(Path))
	{
		return nullptr;
	}

	return Path;
}

uint32 GfAssetSetupMob_Event::GetEventSoundAnimFileIndex()
{
	return GfAssetSetupMob::GetEventSoundAnimFileIndex();
}

const char* GfAssetSetupMob_Event::GetEventPath()
{
	return "/event/";
}

void GfAssetSetupMob_Event::Initialize(GfAssetHandle InAssetHandle, const GfObjParamsMob& InParams)
{
	SetupParams(InAssetHandle, InParams);

	if (not CheckValidResource())
	{
		return;
	}

	GfAssetFilesInfo FilesInfo;

	FilesInfo.Setup(AssetHandle, ObjParams->Priority);
	FilesInfo.SetAssetType(GetAssetType());
	FilesInfo.SetAssetName(GetModelFileName(FilesInfo.AssetType));
	FilesInfo.AddAssetName("Mdl");

	GfAssetPack* CoreAssetPack = GfAssetManager::CreateAssetPack(FilesInfo);

	RequestCoreResource(CoreAssetPack, AssetHandle, FilesInfo.AssetType);

	if (const char* RetargetMotionFileName = GetModelFileName(GfAssetType_None))
	{
		FilesInfo.SetAssetType(GfAssetType_Temp);
		FilesInfo.SetAssetName(RetargetMotionFileName);
		FilesInfo.AddAssetName("Mot");

		GfAssetPack* RetargetMotionAssetPack = GfAssetManager::CreateAssetPack(FilesInfo);

		if (not SetupResourceRef(RetargetMotionAssetPack, GetRetargetMotionFileIndex(), RetargetMotionFileName))
		{
			GfAssetManager::SetMotionResourceName(AssetHandle, RetargetMotionFileName);

			RetargetMotionAssetPack->AddResource(GetRetargetMotionFileIndex(), "%s%s.mot", GetEventPath(), RetargetMotionFileName);
		}
	}

	if (const char* MotionFileName = GetModelFileName(GfAssetType_None))
	{
		FilesInfo.SetAssetType(GfAssetType_Temp);
		FilesInfo.SetAssetName(MotionFileName);
		FilesInfo.AddAssetName("Mot");

		GfAssetPack* MotionAssetPack = GfAssetManager::CreateAssetPack(FilesInfo);

		if (not SetupResourceRef(MotionAssetPack, GetMotionFileIndex(), MotionFileName))
		{
			MotionAssetPack->AddResource(GetMotionFileIndex(), "%s%s.mot", GetPath(), MotionFileName);
		}
	}

	if (not mm::String::Equals(GetModelFileName(GfAssetType_None), GetMotionFileName(GfAssetType_None)))
	{
		const char* AddMotionFileName = GetMotionFileName(GfAssetType_None);

		FilesInfo.SetAssetType(GfAssetType_Temp);
		FilesInfo.SetAssetName(AddMotionFileName);
		FilesInfo.AddAssetName("Mot");

		GfAssetPack* AddMotionAssetPack = GfAssetManager::CreateAssetPack(FilesInfo);

		if (not SetupResourceRef(AddMotionAssetPack, GfAssetFileIndex_Npc_Motion_Add, AddMotionFileName))
		{
			AddMotionAssetPack->AddResource(GfAssetFileIndex_Npc_Motion_Add, "%s%s.mot", GetPath(), AddMotionFileName);
		}
	}

	RequestFootstepSePack(AssetHandle, GetFootstepType(), GfAssetFileIndex_Npc_Sound_Foot1, GfAssetFileIndex_Npc_Sound_Foot2);
}
