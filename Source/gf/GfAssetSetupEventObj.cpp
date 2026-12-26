#include "GfAssetSetupEventObj.h"

#include "GfAssetFiles.h"
#include "GfAssetManager.h"
#include "GfObjSetupEventObj.h"

GfAssetSetupEventObj::GfAssetSetupEventObj()
{
}

GfAssetSetupEventObj::~GfAssetSetupEventObj()
{
}

const char* GfAssetSetupEventObj::GetModelFileName(GfAssetType InType)
{
	if (GfAssetResourceRef* ResourceRef = GetResourceRef(GetModelFileIndex()))
	{
		return ResourceRef->Path;
	}

	return nullptr;
}

const char* GfAssetSetupEventObj::GetArchiveFileName(GfAssetType InType)
{
	if (GfAssetResourceRef* ResourceRef = GetResourceRef(GetArchiveFileIndex()))
	{
		return ResourceRef->Path;
	}

	return nullptr;
}

const char* GfAssetSetupEventObj::GetEffectPointFileName(GfAssetType InType)
{
	if (GfAssetResourceRef* ResourceRef = GetResourceRef(GetEffectPointFileIndex()))
	{
		return ResourceRef->Path;
	}

	return nullptr;
}

const char* GfAssetSetupEventObj::GetEffectAnimFileName(GfAssetType InType)
{
	if (GfAssetResourceRef* ResourceRef = GetResourceRef(GetEffectAnimFileIndex()))
	{
		return ResourceRef->Path;
	}

	return nullptr;
}

const char* GfAssetSetupEventObj::GetEffectFileName(GfAssetType InType)
{
	if (GfAssetResourceRef* ResourceRef = GetResourceRef(GetEffectFileIndex()))
	{
		return ResourceRef->Path;
	}

	return nullptr;
}

uint32 GfAssetSetupEventObj::GetModelFileIndex()
{
	return GfAssetFileIndex_Obj_Model;
}

uint32 GfAssetSetupEventObj::GetArchiveFileIndex()
{
	return GfAssetFileIndex_Obj_Archive;
}

uint32 GfAssetSetupEventObj::GetEffectPointFileIndex()
{
	return GfAssetFileIndex_Obj_EffectPoint;
}

uint32 GfAssetSetupEventObj::GetEffectAnimFileIndex()
{
	return GfAssetFileIndex_Obj_EffectAnim;
}

uint32 GfAssetSetupEventObj::GetEffectFileIndex()
{
	return GfAssetFileIndex_Obj_Effect;
}

GfAssetType GfAssetSetupEventObj::GetAssetType() const
{
	return GfAssetType_Temp;
}

void GfAssetSetupEventObj::Initialize(GfAssetHandle& InAssetHandle, const GfObjParamsEventObj& InParams)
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
	FilesInfo.AddAssetPath(GetMotionFileName(FilesInfo.AssetType));
	FilesInfo.AddAssetName("Evt");

	if (not ResourceRefs.IsEmpty())
	{
		FilesInfo.AddAssetName("Out");
	}

	GfAssetPack* CoreAssetPack = GfAssetManager::CreateAssetPack(FilesInfo);

	RequestCoreResource(CoreAssetPack, AssetHandle, FilesInfo.AssetType);
}
