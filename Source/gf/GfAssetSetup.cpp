#include "GfAssetSetup.h"

#include "GfAssetManager.h"
#include "GfAssetPack.h"
#include "GfAssetResource.h"
#include "GfBdat_CHR_Bl.h"
#include "GfBdat_CHR_Dr.h"
#include "GfDataBlade.h"
#include "GfDataDriver.h"
#include "GfDataSound.h"
#include "GfGameUtil.h"
#include "GfObjCommon.h"
#include "GfObjSetup.h"

#include "bdat/Sheet.h"

#include "mm/InlineString.h"

bool GfAssetSetup::IsBaseNoponMotionResource(const char* InResourceName)
{
	return mm::String::Contains(InResourceName, "np423000");
}

bool GfAssetSetup::IsBaseNoponAssetType(GfAssetType InAssetType)
{
	return mm::OneOf(InAssetType, GfAssetType_MapObj, GfAssetType_Temp);
}

GfAssetSetup::GfAssetSetup()
{
}

GfAssetSetup::~GfAssetSetup()
{
	for (GfAssetResourceRef* ResourceRef : ResourceRefs)
	{
		mm::Delete(GfMem_Program, ResourceRef);
	}

	GfAssetManager::LockEnterResources(AssetHandle);
}

const char* GfAssetSetup::GetAssetCategoryName()
{
	return nullptr;
}

const char* GfAssetSetup::GetModelFileName(GfAssetType InType)
{
	return nullptr;
}

const char* GfAssetSetup::GetArchiveFileName(GfAssetType InType)
{
	return nullptr;
}

const char* GfAssetSetup::GetMotionFileName(GfAssetType InType)
{
	return nullptr;
}

const char* GfAssetSetup::GetRetargetMotionFileName(GfAssetType InType)
{
	return nullptr;
}

const char* GfAssetSetup::GetEventMotionFileName(GfAssetType InType)
{
	return nullptr;
}

const char* GfAssetSetup::GetUIMotionFileName(GfAssetType InType)
{
	return nullptr;
}

const char* GfAssetSetup::GetSalvageMotionFileName(GfAssetType InType)
{
	return nullptr;
}

const char* GfAssetSetup::GetEffectPointFileName(GfAssetType InType)
{
	return nullptr;
}

const char* GfAssetSetup::GetEffectAnimFileName(GfAssetType InType)
{
	return nullptr;
}

const char* GfAssetSetup::GetEffectFileName(GfAssetType InType)
{
	return nullptr;
}

const char* GfAssetSetup::GetSoundAnimFileName(GfAssetType InType)
{
	return nullptr;
}

const char* GfAssetSetup::GetEventSoundAnimFileName(GfAssetType InType)
{
	return nullptr;
}

const char* GfAssetSetup::GetUISoundAnimFileName(GfAssetType InType)
{
	return nullptr;
}

const char* GfAssetSetup::GetSalvageSoundAnimFileName(GfAssetType InType)
{
	return nullptr;
}

uint32 GfAssetSetup::GetModelFileIndex()
{
	return NO_INDEX;
}

uint32 GfAssetSetup::GetArchiveFileIndex()
{
	return NO_INDEX;
}

uint32 GfAssetSetup::GetMotionFileIndex()
{
	return NO_INDEX;
}

uint32 GfAssetSetup::GetRetargetMotionFileIndex()
{
	return NO_INDEX;
}

uint32 GfAssetSetup::GetEventMotionFileIndex()
{
	return NO_INDEX;
}

uint32 GfAssetSetup::GetUIMotionFileIndex()
{
	return NO_INDEX;
}

uint32 GfAssetSetup::GetSalvageMotionFileIndex()
{
	return NO_INDEX;
}

uint32 GfAssetSetup::GetEffectPointFileIndex()
{
	return NO_INDEX;
}

uint32 GfAssetSetup::GetEffectAnimFileIndex()
{
	return NO_INDEX;
}

uint32 GfAssetSetup::GetEffectFileIndex()
{
	return NO_INDEX;
}

uint32 GfAssetSetup::GetSoundAnimFileIndex()
{
	return NO_INDEX;
}

uint32 GfAssetSetup::GetEventSoundAnimFileIndex()
{
	return NO_INDEX;
}

uint32 GfAssetSetup::GetUISoundAnimFileIndex()
{
	return NO_INDEX;
}

uint32 GfAssetSetup::GetSalvageSoundAnimFileIndex()
{
	return NO_INDEX;
}

const char* GfAssetSetup::GetPath()
{
	return "";
}

const char* GfAssetSetup::GetEventPath()
{
	return "";
}

const char* GfAssetSetup::GetEffectPath()
{
	return "/effect/";
}

const char* GfAssetSetup::GetSoundAnimPath()
{
	return "/sound/tag/trigger/";
}

const char* GfAssetSetup::GetSoundPath()
{
	return "/sound/se/";
}

void GfAssetSetup::RequestCoreResource(GfAssetPack* InAssetPack, GfAssetHandle InAssetHandle, GfAssetType InAssetType)
{
	if (not InAssetPack)
	{
		return;
	}

	if (const char* ModelFileName = GetModelFileName(InAssetType))
	{
		if (not SetupResourceRef(InAssetPack, GetModelFileIndex(), ModelFileName))
		{
			GfAssetManager::SetModelResourceName(InAssetHandle, ModelFileName);

			InAssetPack->AddResource(GetModelFileIndex(), "%s%s.wimdo", GetPath(), ModelFileName);
		}
	}

	if (const char* ArchiveFileName = GetArchiveFileName(InAssetType))
	{
		if (not SetupResourceRef(InAssetPack, GetArchiveFileIndex(), ArchiveFileName))
		{
			InAssetPack->AddResource(GetArchiveFileIndex(), "%s%s.arc", GetPath(), ArchiveFileName);
		}
	}

	if (const char* MotionFileName = GetMotionFileName(InAssetType))
	{
		if (not SetupResourceRef(InAssetPack, GetMotionFileIndex(), MotionFileName))
		{
			GfAssetManager::SetMotionResourceName(InAssetHandle, MotionFileName);

			InAssetPack->AddResource(GetMotionFileIndex(), "%s%s.mot", GetPath(), MotionFileName);
		}
	}

	if (const char* EventMotionFileName = GetEventMotionFileName(InAssetType))
	{
		if (not SetupResourceRef(InAssetPack, GetEventMotionFileIndex(), EventMotionFileName))
		{
			InAssetPack->AddResource(GetEventMotionFileIndex(), "%s%s.mot", GetEventPath(), EventMotionFileName);
		}
	}

	if (const char* EffectPointFileName = GetEffectPointFileName(InAssetType))
	{
		if (not SetupResourceRef(InAssetPack, GetEffectPointFileIndex(), EffectPointFileName))
		{
			InAssetPack->AddResource(GetEffectPointFileIndex(), "%s%s.wiefp", GetPath(), EffectPointFileName);
		}
	}

	if (const char* EffectAnimFileName = GetEffectAnimFileName(InAssetType))
	{
		if (not SetupResourceRef(InAssetPack, GetEffectAnimFileIndex(), EffectAnimFileName))
		{
			InAssetPack->AddResource(GetEffectAnimFileIndex(), "%s%s.wieab", GetEffectPath(), EffectAnimFileName);
		}
	}

	if (const char* EffectFileName = GetEffectFileName(InAssetType))
	{
		if (not SetupResourceRef(InAssetPack, GetEffectFileIndex(), EffectFileName))
		{
			InAssetPack->AddResource(GetEffectFileIndex(), "%s%s.wiefb", GetEffectPath(), EffectFileName);
		}
	}

	if (const char* SoundAnimFileName = GetSoundAnimFileName(InAssetType))
	{
		GfAssetFilesInfo FilesInfo;

		FilesInfo.Setup(InAssetHandle, 0);
		FilesInfo.SetAssetType(GfAssetType_NpcArc);
		FilesInfo.SetAssetName(SoundAnimFileName);
		FilesInfo.AddAssetName("Stp");

		GfAssetPack* SoundAnimAssetPack = GfAssetManager::CreateAssetPack(FilesInfo);

		if (not SetupResourceRef(SoundAnimAssetPack, GetSoundAnimFileIndex(), SoundAnimFileName))
		{
			SoundAnimAssetPack->AddResource(GetSoundAnimFileIndex(), "%s%s.stp", GetSoundAnimPath(), SoundAnimFileName);
		}
	}

	if (const char* EventSoundAnimFileName = GetEventSoundAnimFileName(InAssetType))
	{
		GfAssetFilesInfo FilesInfo;

		FilesInfo.Setup(InAssetHandle, 0);
		FilesInfo.SetAssetType(GfAssetType_NpcArc);
		FilesInfo.SetAssetName(EventSoundAnimFileName);
		FilesInfo.AddAssetName("EvtStp");

		GfAssetPack* EventSoundAnimAssetPack = GfAssetManager::CreateAssetPack(FilesInfo);

		if (not SetupResourceRef(EventSoundAnimAssetPack, GetEventSoundAnimFileIndex(), EventSoundAnimFileName))
		{
			EventSoundAnimAssetPack->AddResource(GetEventSoundAnimFileIndex(), "%s%s.stp", GetEventPath(), EventSoundAnimFileName);
		}
	}
}

GfAssetType GfAssetSetup::GetAssetType() const
{
	return GfAssetType_None;
}

void GfAssetSetup::SetupParams(GfAssetHandle InAssetHandle, const GfObjParams& InObjParams)
{
	AssetHandle = InAssetHandle;
	ObjId = InObjParams.Id;
	ObjParams = &InObjParams;
}

void GfAssetSetup::AddResourceRef(uint32 InFileIndex, const char* InPath, void* InData, uint32 InSize)
{
	const char* AccessoryModelName = nullptr;

	if (mm::String::Contains(InPath, ".wimdo"))
	{
		for (uint32 i = GfDriverId_Rex; i <= GfDriverId_Melef; ++i)
		{
			if (GfDataDriver::IsAttachedParty(i) and mm::String::Contains(InPath, CHR_Dr_Model(i)))
			{
				AccessoryModelName = GfGameUtil::GetDriverAccessoryModel(i, true, ObjParams->Use == GfObjUse_EventCutscene);

				if (AccessoryModelName)
				{
					break;
				}
			}
		}

		if (not AccessoryModelName)
		{
			for (uint32 IterBladeId : CHR_Bl)
			{
				if (GfDataBlade::IsAttachedParty(IterBladeId) and mm::String::Contains(InPath, CHR_Bl_Model(IterBladeId)))
				{
					AccessoryModelName = GfGameUtil::GetBladeAccessoryModel(IterBladeId);

					if (AccessoryModelName)
					{
						break;
					}
				}
			}
		}
	}

	GfAssetResourceRef* ResourceRef = GetResourceRef(InFileIndex);

	if (not ResourceRef)
	{
		ResourceRef = mm::New<GfAssetResourceRef>(MM_TAG_ALLOC(GfMem_Program));
		ResourceRef->FileIndex = InFileIndex;

		ResourceRefs.Add(ResourceRef);
	}

	if (AccessoryModelName)
	{
		ResourceRef->Path = mm::Str128::Format("model/%s.wimdo", AccessoryModelName);
	}
	else
	{
		ResourceRef->Path = InPath;
	}

	ResourceRef->Data = InData;
	ResourceRef->Size = InSize;
}

bool GfAssetSetup::SetupResourceRef(GfAssetPack* InAssetPack, uint32 InFileIndex, const char* InPath)
{
	GfAssetResourceRef* ResourceRef = GetResourceRef(InFileIndex);

	if (not ResourceRef)
	{
		return false;
	}

	if (not ResourceRef->Data)
	{
		return false;
	}

	if (not InAssetPack->GetResource(InFileIndex))
	{
		GfAssetResource* Resource = GfAssetResource::CreateRef(InAssetPack->GetAssetName(), InPath, ResourceRef->Data, ResourceRef->Size);

		InAssetPack->GetAssetFiles().AddResource(InFileIndex, InPath);
		InAssetPack->AddResource(InFileIndex, Resource);
	}

	return true;
}

bool GfAssetSetup::CheckValidResource()
{
	const char* ModelFile = GetModelFileName(GetAssetType());

	if (mm::String::IsNullOrEmpty(ModelFile))
	{
		GfAssetManager::DestroyAsset(AssetHandle);

		AssetHandle = GfAssetHandle();

		return false;
	}

	return true;
}

void GfAssetSetup::RequestFootstepSePack(GfAssetHandle InAssetHandle, GfFootstepType InFootstepType, uint32 InFileIndex0, uint32 InFileIndex1)
{
	mm::InlineVector<const char*, 2> PackFileNames;

	if (GfDataSound::GetFootstepSePackFiles(PackFileNames, InFootstepType))
	{
		GfAssetFilesInfo FilesInfo;

		FilesInfo.Setup(InAssetHandle, 0);
		FilesInfo.SetAssetType(GfAssetType_Sound);
		FilesInfo.AddBackupAssetType(GfAssetType_Temp);

		for (uint32 i = 0; i < PackFileNames.GetSize(); ++i)
		{
			FilesInfo.SetAssetName(PackFileNames[i]);

			GfAssetPack* AssetPack = GfAssetManager::CreateAssetPack(FilesInfo);

			AssetPack->AddSoundResource(i == 0 ? InFileIndex0 : InFileIndex1, "%s%s.xsp", GetSoundPath(), PackFileNames[i]);
		}
	}
}

GfAssetResourceRef* GfAssetSetup::GetResourceRef(uint32 InFileIndex)
{
	for (GfAssetResourceRef* ResourceRef : ResourceRefs)
	{
		if (ResourceRef->FileIndex == InFileIndex)
		{
			return ResourceRef;
		}
	}

	return nullptr;
}

GfAssetHandle GfAssetSetup::GetAssetHandle() const
{
	return AssetHandle;
}
