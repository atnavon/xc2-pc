#include "GfAssetSetupGimmick.h"

#include "GfAssetFiles.h"
#include "GfAssetManager.h"
#include "GfAssetPack.h"
#include "GfBdat_RSC_GmkObjList_All.h"
#include "GfObjSetupGimmick.h"

GfAssetSetupGimmick::GfAssetSetupGimmick()
{
}

GfAssetSetupGimmick::~GfAssetSetupGimmick()
{
}

const char* GfAssetSetupGimmick::GetModelFileName(GfAssetType InType)
{
	GfAssetResourceRef* ResourceRef = GetResourceRef(GetModelFileIndex());

	if (ResourceRef)
	{
		return ResourceRef->Path;
	}

	const char* Path = RSC_GmkObjList_All_Model(ObjId, ObjSheet);

	if (mm::String::IsNullOrEmpty(Path))
	{
		return nullptr;
	}

	return Path;
}

const char* GfAssetSetupGimmick::GetArchiveFileName(GfAssetType InType)
{
	return GetModelFileName(InType);
}

const char* GfAssetSetupGimmick::GetMotionFileName(GfAssetType InType)
{
	if (InType != GfAssetType_Option)
	{
		return nullptr;
	}

	GfAssetResourceRef* ResourceRef = GetResourceRef(GetMotionFileIndex());

	if (ResourceRef)
	{
		return ResourceRef->Path;
	}

	const char* Path = RSC_GmkObjList_All_Motion(ObjId, ObjSheet);

	if (mm::String::IsNullOrEmpty(Path))
	{
		return nullptr;
	}

	return Path;
}

const char* GfAssetSetupGimmick::GetEffectPointFileName(GfAssetType InType)
{
	return GetModelFileName(InType);
}

const char* GfAssetSetupGimmick::GetEffectAnimFileName(GfAssetType InType)
{
	GfAssetResourceRef* ResourceRef = GetResourceRef(GetEffectAnimFileIndex());

	if (ResourceRef)
	{
		return ResourceRef->Path;
	}

	const char* Path = RSC_GmkObjList_All_Comp_Eff(ObjId, ObjSheet);

	if (mm::String::IsNullOrEmpty(Path))
	{
		Path = RSC_GmkObjList_All_Model(ObjId, ObjSheet);

		if (mm::String::IsNullOrEmpty(Path))
		{
			return nullptr;
		}
	}

	return Path;
}

const char* GfAssetSetupGimmick::GetEffectFileName(GfAssetType InType)
{
	if (InType != GfAssetType_Option)
	{
		return nullptr;
	}

	return GetEffectAnimFileName(InType);
}

const char* GfAssetSetupGimmick::GetSoundAnimFileName(GfAssetType InType)
{
	if (InType != GetAssetType())
	{
		return nullptr;
	}

	const char* Path = RSC_GmkObjList_All_Motion(ObjId, ObjSheet);

	if (mm::String::IsNullOrEmpty(Path))
	{
		return nullptr;
	}

	return Path;
}

uint32 GfAssetSetupGimmick::GetModelFileIndex()
{
	return GfAssetFileIndex_Gmk_Model;
}

uint32 GfAssetSetupGimmick::GetArchiveFileIndex()
{
	return GfAssetFileIndex_Gmk_Archive;
}

uint32 GfAssetSetupGimmick::GetMotionFileIndex()
{
	return GfAssetFileIndex_Gmk_Motion;
}

uint32 GfAssetSetupGimmick::GetEffectPointFileIndex()
{
	return GfAssetFileIndex_Gmk_EffectPoint;
}

uint32 GfAssetSetupGimmick::GetEffectAnimFileIndex()
{
	return GfAssetFileIndex_Gmk_EffectAnim;
}

uint32 GfAssetSetupGimmick::GetEffectFileIndex()
{
	return GfAssetFileIndex_Gmk_Effect;
}

uint32 GfAssetSetupGimmick::GetSoundAnimFileIndex()
{
	return GfAssetFileIndex_Gmk_SoundAnim;
}

const char* GfAssetSetupGimmick::GetPath()
{
	return "/model/";
}

GfAssetType GfAssetSetupGimmick::GetAssetType() const
{
	return GfAssetType_MapObj;
}

void GfAssetSetupGimmick::Initialize(GfAssetHandle InAssetHandle, const GfObjParamsGimmick& InParams)
{
	SetupParams(InAssetHandle, InParams);

	ObjSheet = InParams.Sheet;

	if (not CheckValidResource())
	{
		return;
	}

	GfAssetFilesInfo FilesInfo;

	FilesInfo.Setup(AssetHandle, ObjParams->Priority);
	FilesInfo.SetAssetType(GetAssetType());
	FilesInfo.SetAssetName(GetModelFileName(FilesInfo.AssetType));

	GfAssetPack* CoreAssetPack = GfAssetManager::CreateAssetPack(FilesInfo);

	RequestCoreResource(CoreAssetPack, AssetHandle, FilesInfo.AssetType);

	FilesInfo.SetAssetType(GfAssetType_Option);

	if (const char* MotionFileName = GetMotionFileName(FilesInfo.AssetType))
	{
		FilesInfo.SetAssetName(MotionFileName);
		FilesInfo.AddAssetPath(GetEffectFileName(FilesInfo.AssetType));

		GfAssetPack* MotionAssetPack = GfAssetManager::CreateAssetPack(FilesInfo);

		if (not SetupResourceRef(MotionAssetPack, GetMotionFileIndex(), MotionFileName))
		{
			GfAssetManager::SetMotionResourceName(AssetHandle, MotionFileName);

			MotionAssetPack->AddResource(GetMotionFileIndex(), "%s%s.mot", GetPath(), MotionFileName);
		}

		if (const char* EffectFileName = GetEffectFileName(FilesInfo.AssetType))
		{
			MotionAssetPack->AddResource(GetEffectFileIndex(), "%s%s.wiefb", GetEffectPath(), EffectFileName);
		}
	}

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
