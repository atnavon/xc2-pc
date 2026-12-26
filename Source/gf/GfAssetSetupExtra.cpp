#include "GfAssetSetupExtra.h"

#include "GfAssetFiles.h"
#include "GfAssetManager.h"
#include "GfObjSetupExtra.h"

GfAssetSetupExtra::GfAssetSetupExtra()
{
}

GfAssetSetupExtra::~GfAssetSetupExtra()
{
}

const char* GfAssetSetupExtra::GetModelFileName(GfAssetType InType)
{
	GfAssetResourceRef* ResourceRef = GetResourceRef(GetModelFileIndex());

	if (ResourceRef)
	{
		return ResourceRef->Path;
	}

	const char* Path = Append.GetModelResourceName();

	if (mm::String::IsNullOrEmpty(Path))
	{
		return nullptr;
	}

	return Path;
}

const char* GfAssetSetupExtra::GetArchiveFileName(GfAssetType InType)
{
	return GetModelFileName(InType);
}

const char* GfAssetSetupExtra::GetMotionFileName(GfAssetType InType)
{
	GfAssetResourceRef* ResourceRef = GetResourceRef(GetMotionFileIndex());

	if (ResourceRef)
	{
		return ResourceRef->Path;
	}

	const char* Path = Append.GetMotionResourceName();

	if (mm::String::IsNullOrEmpty(Path))
	{
		return nullptr;
	}

	return Path;
}

const char* GfAssetSetupExtra::GetSoundAnimFileName(GfAssetType InType)
{
	const char* Path = Append.GetModelResourceName();

	if (mm::String::IsNullOrEmpty(Path))
	{
		return nullptr;
	}

	return Path;
}

uint32 GfAssetSetupExtra::GetModelFileIndex()
{
	return GfAssetFileIndex_Obj_Model;
}

uint32 GfAssetSetupExtra::GetArchiveFileIndex()
{
	return GfAssetFileIndex_Obj_Archive;
}

uint32 GfAssetSetupExtra::GetMotionFileIndex()
{
	return GfAssetFileIndex_Obj_Motion;
}

uint32 GfAssetSetupExtra::GetSoundAnimFileIndex()
{
	return GfAssetFileIndex_Obj_SoundAnim;
}

const char* GfAssetSetupExtra::GetPath()
{
	return "/model/";
}

GfAssetType GfAssetSetupExtra::GetAssetType() const
{
	return GfAssetType_Option;
}

void GfAssetSetupExtra::Initialize(GfAssetHandle InAssetHandle, const GfObjParamsExtra& InParams)
{
	SetupParams(InAssetHandle, InParams);

	Append = InParams.Append;

	if (not CheckValidResource())
	{
		return;
	}

	GfAssetFilesInfo FilesInfo;

	FilesInfo.Setup(AssetHandle, ObjParams->Priority);
	FilesInfo.SetAssetType(GetAssetType());

	FilesInfo.SetAssetName(GetModelFileName(FilesInfo.AssetType));
	FilesInfo.AddAssetPath(GetMotionFileName(FilesInfo.AssetType));

	GfAssetPack* CoreAssetPack = GfAssetManager::CreateAssetPack(FilesInfo);

	RequestCoreResource(CoreAssetPack, AssetHandle, FilesInfo.AssetType);
}
