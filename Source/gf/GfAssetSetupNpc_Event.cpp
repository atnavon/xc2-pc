#include "GfAssetSetupNpc_Event.h"

#include "GfAssetFiles.h"
#include "GfAssetManager.h"
#include "GfAssetPack.h"
#include "GfDataNpc.h"
#include "GfDataObjAcc.h"
#include "GfObjSetupNpc.h"

const char* GfAssetSetupNpc_Event::GetAssetCategoryName()
{
	return "Evt";
}

const char* GfAssetSetupNpc_Event::GetMotionFileName(GfAssetType InType)
{
	if (InType != GfAssetType_None)
	{
		return nullptr;
	}

	GfAssetResourceRef* ResourceRef = GetResourceRef(GetMotionFileIndex());

	if (ResourceRef)
	{
		return ResourceRef->Path;
	}

	const char* Path = GfDataNpc::GetMotionResourceName(ObjId);

	if (mm::String::IsNullOrEmpty(Path))
	{
		return nullptr;
	}

	return Path;
}

const char* GfAssetSetupNpc_Event::GetEventMotionFileName(GfAssetType InType)
{
	if (InType != GfAssetType_None)
	{
		return nullptr;
	}

	GfAssetResourceRef* ResourceRef = GetResourceRef(GetEventMotionFileIndex());

	if (ResourceRef)
	{
		return ResourceRef->Path;
	}

	const char* Path = GfDataNpc::GetMotionResourceName(ObjId);

	if (mm::String::IsNullOrEmpty(Path))
	{
		return nullptr;
	}

	return Path;
}

const char* GfAssetSetupNpc_Event::GetEventSoundAnimFileName(GfAssetType InType)
{
	if (InType != GetAssetType())
	{
		return nullptr;
	}

	const char* Path = GfDataNpc::GetMotionResourceName(ObjId);

	if (mm::String::IsNullOrEmpty(Path))
	{
		return nullptr;
	}

	return Path;
}

uint32 GfAssetSetupNpc_Event::GetEventSoundAnimFileIndex()
{
	return GfAssetFileIndex_Npc_SoundAnim_Event;
}

GfAssetType GfAssetSetupNpc_Event::GetAssetType() const
{
	return GfAssetType_Npc;
}

GfAssetType GfAssetSetupNpc_Event::GetMotionAssetType() const
{
	return GfAssetType_Temp;
}

void GfAssetSetupNpc_Event::Initialize(GfAssetHandle InAssetHandle, const GfObjParamsNpc& InParams)
{
	SetupParams(InAssetHandle, InParams);

	if (not CheckValidResource())
	{
		return;
	}

	GfAssetFilesInfo FilesInfo;

	FilesInfo.Setup(AssetHandle, ObjParams->Priority);
	FilesInfo.SetAssetType(GetAssetType());
	FilesInfo.AddBackupAssetType(GfAssetType_Temp);
	FilesInfo.AddBackupAssetType(GfAssetType_NpcMot);
	FilesInfo.SetAssetName(GetModelFileName(FilesInfo.AssetType));
	FilesInfo.AddAssetName("Mdl");

	GfAssetPack* CoreAssetPack = GfAssetManager::CreateAssetPack(FilesInfo);

	RequestCoreResource(CoreAssetPack, AssetHandle, FilesInfo.AssetType);

	FilesInfo.SetAssetType(GetArchiveAssetType());
	FilesInfo.AddBackupAssetType(GfAssetType_Temp);
	FilesInfo.AddBackupAssetType(GfAssetType_NpcMot);

	if (const char* ArchiveFileName = GetArchiveFileName(FilesInfo.AssetType))
	{
		FilesInfo.SetAssetName(ArchiveFileName);
		FilesInfo.AddAssetName("EV");

		GfAssetPack* ArchiveAssetPack = GfAssetManager::CreateAssetPack(FilesInfo);

		if (not SetupResourceRef(ArchiveAssetPack, GetArchiveFileIndex(), ArchiveFileName))
		{
			ArchiveAssetPack->AddResource(GetArchiveFileIndex(), "%s%s.arc", GetPath(), ArchiveFileName);
		}
	}

	FilesInfo.SetAssetType(GetMotionAssetType());
	FilesInfo.AddBackupAssetType(GfAssetType_NpcMot);

	if (const char* MotionFileName = GetRetargetMotionFileName(FilesInfo.AssetType))
	{
		FilesInfo.SetAssetName(MotionFileName);
		FilesInfo.AddAssetName("Mot");

		GfAssetPack* MotionAssetPack = GfAssetManager::CreateAssetPack(FilesInfo);

		if (not SetupResourceRef(MotionAssetPack, GetRetargetMotionFileIndex(), MotionFileName))
		{
			GfAssetManager::SetMotionResourceName(AssetHandle, MotionFileName);

			MotionAssetPack->AddResource(GetRetargetMotionFileIndex(), "%s%s.mot", GfDataNpc::IsEventRetarget(ObjId) ? GetEventPath() : GetPath(), MotionFileName);
		}

		if (const char* AddMotionFileName = GfDataNpc::GetAddMotionResourceName(ObjId))
		{
			if (not mm::String::Equals(AddMotionFileName, MotionFileName))
			{
				FilesInfo.SetAssetName(AddMotionFileName);
				FilesInfo.AddAssetName("Mot");

				GfAssetPack* AddMotionAssetPack = GfAssetManager::CreateAssetPack(FilesInfo);

				AddMotionAssetPack->AddResource(GetMotionFileIndex(), "%s%s.mot", GetPath(), AddMotionFileName);
			}
		}
	}

	FilesInfo.SetAssetType(GfAssetType_Temp);
	FilesInfo.AddBackupAssetType(GfAssetType_NpcMot);

	if (const char* EventMotionFileName = GetEventMotionFileName(GfAssetType_None))
	{
		FilesInfo.SetAssetName(EventMotionFileName);
		FilesInfo.AddAssetName("Evt");

		GfAssetPack* EventMotionAssetPack = GfAssetManager::CreateAssetPack(FilesInfo);

		if (not SetupResourceRef(EventMotionAssetPack, GetEventMotionFileIndex(), EventMotionFileName))
		{
			EventMotionAssetPack->AddResource(GetEventMotionFileIndex(), "%s%s.mot", GetEventPath(), EventMotionFileName);

			if (const char* EventAddMotionFileName = GfDataNpc::GetAddMotionResourceName(ObjId))
			{
				FilesInfo.SetAssetName(EventAddMotionFileName);
				FilesInfo.AddAssetName("Evt");

				GfAssetPack* EventAddMotionAssetPack = GfAssetManager::CreateAssetPack(FilesInfo);

				EventAddMotionAssetPack->AddResource(GfAssetFileIndex_Npc_Motion_Add, "%s%s.mot", GetEventPath(), EventAddMotionFileName);
			}
		}
	}

	FilesInfo.SetAssetType(GfAssetType_NpcEff);

	if (const char* EffectAnimFileName = GetEffectAnimFileName(FilesInfo.AssetType))
	{
		FilesInfo.SetAssetName(EffectAnimFileName);
		FilesInfo.AddAssetName("Eff");

		GfAssetPack* EffectAssetPack = GfAssetManager::CreateAssetPack(FilesInfo);

		if (not SetupResourceRef(EffectAssetPack, GetEffectAnimFileIndex(), EffectAnimFileName))
		{
			EffectAssetPack->AddResource(GetEffectAnimFileIndex(), "%s%s.wieab", GetEffectPath(), EffectAnimFileName);
		}

		if (const char* EffectFileName = GetEffectFileName(FilesInfo.AssetType))
		{
			if (not SetupResourceRef(EffectAssetPack, GetEffectFileIndex(), EffectAnimFileName))
			{
				EffectAssetPack->AddResource(GetEffectFileIndex(), "%s%s.wiefb", GetEffectPath(), EffectFileName);
			}
		}
	}

	RequestFootstepSePack(AssetHandle, GetFootstepType(), GfAssetFileIndex_Npc_Sound_Foot1, GfAssetFileIndex_Npc_Sound_Foot2);
}
