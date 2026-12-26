#include "GfAssetSetupMob.h"

#include "GfAssetFiles.h"
#include "GfAssetManager.h"
#include "GfAssetPack.h"
#include "GfBdat_RSC_MobList.h"
#include "GfDataMob.h"
#include "GfObjSetupMob.h"

GfAssetSetupMob::GfAssetSetupMob()
{
}

GfAssetSetupMob::~GfAssetSetupMob()
{
}

const char* GfAssetSetupMob::GetModelFileName(GfAssetType InType)
{
	GfAssetResourceRef* ResourceRef = GetResourceRef(GetModelFileIndex());

	if (ResourceRef)
	{
		return ResourceRef->Path;
	}

	const char* Path = GfDataMob::GetModelResourceName(ObjId);

	if (mm::String::IsNullOrEmpty(Path))
	{
		return nullptr;
	}

	return Path;
}

const char* GfAssetSetupMob::GetArchiveFileName(GfAssetType InType)
{
	return GetModelFileName(InType);
}

const char* GfAssetSetupMob::GetMotionFileName(GfAssetType InType)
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

	const char* Path = GfDataMob::GetMotionResourceName(ObjId);

	if (mm::String::IsNullOrEmpty(Path))
	{
		return nullptr;
	}

	return Path;
}

const char* GfAssetSetupMob::GetRetargetMotionFileName(GfAssetType InType)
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

	const char* Path = GfDataMob::GetMotionResourceName(ObjId);

	if (mm::String::IsNullOrEmpty(Path))
	{
		return nullptr;
	}

	return Path;
}

const char* GfAssetSetupMob::GetEffectPointFileName(GfAssetType InType)
{
	return GetModelFileName(InType);
}

const char* GfAssetSetupMob::GetEffectAnimFileName(GfAssetType InType)
{
	if (InType == GetAssetType())
	{
		return GfDataMob::GetEffectResourceName(ObjId);
	}
	else
	{
		return nullptr;
	}
}

const char* GfAssetSetupMob::GetEffectFileName(GfAssetType InType)
{
	return GetEffectAnimFileName(InType);
}

const char* GfAssetSetupMob::GetSoundAnimFileName(GfAssetType InType)
{
	return nullptr;
}

uint32 GfAssetSetupMob::GetModelFileIndex()
{
	return GfAssetFileIndex_Npc_Model;
}

uint32 GfAssetSetupMob::GetArchiveFileIndex()
{
	return GfAssetFileIndex_Npc_Archive;
}

uint32 GfAssetSetupMob::GetMotionFileIndex()
{
	return GfAssetFileIndex_Npc_Motion;
}

uint32 GfAssetSetupMob::GetRetargetMotionFileIndex()
{
	return GfAssetFileIndex_Npc_Motion_Retarget;
}

uint32 GfAssetSetupMob::GetEffectPointFileIndex()
{
	return GfAssetFileIndex_Npc_EffectPoint;
}

uint32 GfAssetSetupMob::GetEffectAnimFileIndex()
{
	return GfAssetFileIndex_Npc_EffectAnim;
}

uint32 GfAssetSetupMob::GetEffectFileIndex()
{
	return GfAssetFileIndex_Npc_Effect;
}

uint32 GfAssetSetupMob::GetSoundAnimFileIndex()
{
	return GfAssetFileIndex_Npc_SoundAnim;
}

const char* GfAssetSetupMob::GetPath()
{
	return "/model/";
}

GfAssetType GfAssetSetupMob::GetAssetType() const
{
	return GfAssetType_MapObj;
}

void GfAssetSetupMob::Initialize(GfAssetHandle InAssetHandle, const GfObjParamsMob& InParams)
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

	FilesInfo.SetAssetType(GfAssetType_None);

	if (const char* MotionFileName = GetRetargetMotionFileName(FilesInfo.AssetType))
	{
		if (IsBaseNoponMotionResource(MotionFileName))
		{
			FilesInfo.SetAssetType(GfAssetType_Temp);
		}
		else
		{
			FilesInfo.SetAssetType(GfAssetType_MapObj);
		}

		FilesInfo.SetAssetName(MotionFileName);

		if (IsBaseNoponAssetType(FilesInfo.AssetType))
		{
			FilesInfo.AddAssetName("Mot");
		}

		GfAssetPack* MotionAssetPack = GfAssetManager::CreateAssetPack(FilesInfo);

		if (not SetupResourceRef(MotionAssetPack, GetRetargetMotionFileIndex(), MotionFileName))
		{
			GfAssetManager::SetMotionResourceName(AssetHandle, MotionFileName);

			MotionAssetPack->AddResource(GetRetargetMotionFileIndex(), "%s%s.mot", GetPath(), MotionFileName);
		}

		if (const char* AddMotionFileName = GfDataMob::GetAddMotionResourceName(ObjId))
		{
			if (not mm::String::Equals(AddMotionFileName, MotionFileName))
			{
				if (IsBaseNoponMotionResource(AddMotionFileName))
				{
					FilesInfo.SetAssetType(GfAssetType_Temp);
				}
				else
				{
					FilesInfo.SetAssetType(GfAssetType_MapObj);
				}

				FilesInfo.SetAssetName(AddMotionFileName);

				if (IsBaseNoponAssetType(FilesInfo.AssetType))
				{
					FilesInfo.AddAssetName("Mot");
				}

				GfAssetPack* AddMotionAssetPack = GfAssetManager::CreateAssetPack(FilesInfo);

				AddMotionAssetPack->AddResource(GetMotionFileIndex(), "%s%s.mot", GetPath(), AddMotionFileName);
			}
		}
	}

	RequestFootstepSePack(AssetHandle, GetFootstepType(), GfAssetFileIndex_Npc_Sound_Foot1, GfAssetFileIndex_Npc_Sound_Foot2);
}

GfFootstepType GfAssetSetupMob::GetFootstepType() const
{
	return GfDataMob::GetFootstepType(ObjId);
}
