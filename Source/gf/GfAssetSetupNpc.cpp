#include "GfAssetSetupNpc.h"

#include "GfAssetFiles.h"
#include "GfAssetManager.h"
#include "GfAssetPack.h"
#include "GfDataBlade.h"
#include "GfDataDriver.h"
#include "GfDataNpc.h"
#include "GfGameUtil.h"
#include "GfObjSetup.h"
#include "GfObjSetupNpc.h"

GfAssetSetupNpc::GfAssetSetupNpc()
{
}

GfAssetSetupNpc::~GfAssetSetupNpc()
{
}

const char* GfAssetSetupNpc::GetModelFileName(GfAssetType InType)
{
	GfAssetResourceRef* ResourceRef = GetResourceRef(GetModelFileIndex());

	if (ResourceRef)
	{
		return ResourceRef->Path;
	}

	const char* Path = nullptr;

	if (GfDataNpc::IsValidId(ObjId))
	{
		Path = GfDataNpc::GetModelResourceName(ObjId);
	}
	else if (GfDataDriver::IsValidId(ObjId))
	{
		Path = GfGameUtil::GetDriverModel(ObjId, false, ObjParams->Use == GfObjUse_EventCutscene);
	}
	else if (GfDataBlade::IsValidId(ObjId))
	{
		Path = GfGameUtil::GetBladeModel(ObjId, false);
	}

	if (mm::String::IsNullOrEmpty(Path))
	{
		return nullptr;
	}

	return Path;
}

const char* GfAssetSetupNpc::GetArchiveFileName(GfAssetType InType)
{
	if (InType != GetArchiveAssetType())
	{
		return nullptr;
	}

	return GetModelFileName(InType);
}

const char* GfAssetSetupNpc::GetMotionFileName(GfAssetType InType)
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

	const char* Path = GfDataNpc::GetMotionResourceName(ObjId);

	if (mm::String::IsNullOrEmpty(Path))
	{
		return nullptr;
	}

	return Path;
}

const char* GfAssetSetupNpc::GetRetargetMotionFileName(GfAssetType InType)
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

	const char* Path = GfDataNpc::GetMotionResourceName(ObjId);

	if (mm::String::IsNullOrEmpty(Path))
	{
		return nullptr;
	}

	return Path;
}

const char* GfAssetSetupNpc::GetEventMotionFileName(GfAssetType InType)
{
	if (InType != GfAssetType_None)
	{
		return nullptr;
	}

	if (not GfDataNpc::IsNeedEventResource(ObjId))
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

const char* GfAssetSetupNpc::GetEffectPointFileName(GfAssetType InType)
{
	return GetModelFileName(InType);
}

const char* GfAssetSetupNpc::GetEffectAnimFileName(GfAssetType InType)
{
	if (InType == GfAssetType_NpcEff)
	{
		return GfDataNpc::GetEffectResourceName(ObjId);
	}
	else
	{
		return nullptr;
	}
}

const char* GfAssetSetupNpc::GetEffectFileName(GfAssetType InType)
{
	return GetEffectAnimFileName(InType);
}

const char* GfAssetSetupNpc::GetSoundAnimFileName(GfAssetType InType)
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

uint32 GfAssetSetupNpc::GetModelFileIndex()
{
	return GfAssetFileIndex_Npc_Model;
}

uint32 GfAssetSetupNpc::GetArchiveFileIndex()
{
	return GfAssetFileIndex_Npc_Archive;
}

uint32 GfAssetSetupNpc::GetMotionFileIndex()
{
	return GfAssetFileIndex_Npc_Motion;
}

uint32 GfAssetSetupNpc::GetRetargetMotionFileIndex()
{
	return GfAssetFileIndex_Npc_Motion_Retarget;
}

uint32 GfAssetSetupNpc::GetEventMotionFileIndex()
{
	return GfAssetFileIndex_Npc_Motion_Event;
}

uint32 GfAssetSetupNpc::GetEffectPointFileIndex()
{
	return GfAssetFileIndex_Npc_EffectPoint;
}

uint32 GfAssetSetupNpc::GetEffectAnimFileIndex()
{
	return GfAssetFileIndex_Npc_EffectAnim;
}

uint32 GfAssetSetupNpc::GetEffectFileIndex()
{
	return GfAssetFileIndex_Npc_Effect;
}

uint32 GfAssetSetupNpc::GetSoundAnimFileIndex()
{
	return GfAssetFileIndex_Npc_SoundAnim;
}

const char* GfAssetSetupNpc::GetPath()
{
	return "/model/";
}

const char* GfAssetSetupNpc::GetEventPath()
{
	return "/event/mot/";
}

GfAssetType GfAssetSetupNpc::GetAssetType() const
{
	return GfAssetType_Npc;
}

GfAssetType GfAssetSetupNpc::GetMotionAssetType() const
{
	return GfAssetType_NpcMot;
}

GfAssetType GfAssetSetupNpc::GetArchiveAssetType() const
{
	return GfAssetType_NpcArc;
}

void GfAssetSetupNpc::Initialize(GfAssetHandle InAssetHandle, const GfObjParamsNpc& InParams)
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
	FilesInfo.SetAssetName(GetModelFileName(FilesInfo.AssetType));

	GfAssetPack* CoreAssetPack = GfAssetManager::CreateAssetPack(FilesInfo);

	RequestCoreResource(CoreAssetPack, AssetHandle, FilesInfo.AssetType);

	FilesInfo.SetAssetType(GetArchiveAssetType());
	FilesInfo.AddBackupAssetType(GfAssetType_Temp);

	if (const char* ArchiveFileName = GetArchiveFileName(FilesInfo.AssetType))
	{
		FilesInfo.SetAssetName(ArchiveFileName);
		FilesInfo.AddAssetName("NP");

		GfAssetPack* ArchiveAssetPack = GfAssetManager::CreateAssetPack(FilesInfo);

		if (not SetupResourceRef(ArchiveAssetPack, GetArchiveFileIndex(), ArchiveFileName))
		{
			ArchiveAssetPack->AddResource(GetArchiveFileIndex(), "%s%s.arc", GetPath(), ArchiveFileName);
		}
	}

	if (not GfGameUtil::IsNeedRetargetDriverResource(GetModelFileName(GetAssetType())))
	{
		FilesInfo.SetAssetType(GetMotionAssetType());
		FilesInfo.AddBackupAssetType(GfAssetType_Temp);

		if (const char* MotionFileName = GetRetargetMotionFileName(FilesInfo.AssetType))
		{
			if (IsBaseNoponMotionResource(MotionFileName))
			{
				FilesInfo.SetAssetType(GfAssetType_Temp);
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

			FilesInfo.SetAssetType(GetMotionAssetType());
			FilesInfo.AddBackupAssetType(GfAssetType_Temp);

			if (const char* AddMotionFileName = GfDataNpc::GetAddMotionResourceName(ObjId))
			{
				if (not mm::String::Equals(AddMotionFileName, MotionFileName))
				{
					if (IsBaseNoponMotionResource(AddMotionFileName))
					{
						FilesInfo.SetAssetType(GfAssetType_Temp);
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
	}
	else
	{
		FilesInfo.SetAssetType(GetMotionAssetType());
		FilesInfo.AddBackupAssetType(GfAssetType_Temp);

		const char* MotionFileName = GetModelFileName(GetAssetType());

		FilesInfo.SetAssetName(MotionFileName);

		GfAssetPack* MotionAssetPack = GfAssetManager::CreateAssetPack(FilesInfo);

		if (not SetupResourceRef(MotionAssetPack, GetRetargetMotionFileIndex(), MotionFileName))
		{
			GfAssetManager::SetMotionResourceName(AssetHandle, MotionFileName);

			MotionAssetPack->AddResource(GetRetargetMotionFileIndex(), "%s%s.mot", GetPath(), MotionFileName);
		}

		FilesInfo.SetAssetName(MotionFileName);
		FilesInfo.AddAssetName("DR");

		GfAssetPack* DriverMotionAssetPack = GfAssetManager::CreateAssetPack(FilesInfo);

		DriverMotionAssetPack->AddResource(GetMotionFileIndex(), "%s%s.mot", GetPath(), GfDataDriver::GetModelResourceName(GfGameUtil::GetNeedRetargetDriverId(GetModelFileName(GetAssetType()))));
	}

	if (mm::String::Contains(GetModelFileName(FilesInfo.AssetType), "np/np002001"))
	{
		FilesInfo.SetAssetType(GfAssetType_Temp);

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
					EventMotionAssetPack->AddResource(GfAssetFileIndex_Npc_Motion_Add, "%s%s.mot", GetEventPath(), EventAddMotionFileName);
				}
			}
		}
	}

	FilesInfo.SetAssetType(GfAssetType_NpcEff);

	if (const char* EffectAnimFileName = GetEffectAnimFileName(FilesInfo.AssetType))
	{
		FilesInfo.SetAssetName(EffectAnimFileName);

		GfAssetPack* EffectAnimAssetPack = GfAssetManager::CreateAssetPack(FilesInfo);

		if (not SetupResourceRef(EffectAnimAssetPack, GetEffectAnimFileIndex(), EffectAnimFileName))
		{
			EffectAnimAssetPack->AddResource(GetEffectAnimFileIndex(), "%s%s.wieab", GetEffectPath(), EffectAnimFileName);
		}

		if (const char* EffectFileName = GetEffectFileName(FilesInfo.AssetType))
		{
			FilesInfo.SetAssetName(EffectFileName);

			GfAssetPack* EffectAssetPack = GfAssetManager::CreateAssetPack(FilesInfo);

			if (not SetupResourceRef(EffectAssetPack, GetEffectFileIndex(), EffectFileName))
			{
				EffectAssetPack->AddResource(GetEffectFileIndex(), "%s%s.wiefb", GetEffectPath(), EffectFileName);
			}
		}
	}

	RequestFootstepSePack(AssetHandle, GetFootstepType(), GfAssetFileIndex_Npc_Sound_Foot1, GfAssetFileIndex_Npc_Sound_Foot2);
}

GfFootstepType GfAssetSetupNpc::GetFootstepType() const
{
	return GfDataNpc::GetFootstepType(ObjId);
}
