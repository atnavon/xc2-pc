#include "GfAssetSetupBelonging.h"

#include "GfAssetFiles.h"
#include "GfAssetManager.h"
#include "GfObjSetupBelonging.h"

GfAssetSetupBelonging::GfAssetSetupBelonging()
{
}

GfAssetSetupBelonging::~GfAssetSetupBelonging()
{
}

const char* GfAssetSetupBelonging::GetModelFileName(GfAssetType InType)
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

const char* GfAssetSetupBelonging::GetArchiveFileName(GfAssetType InType)
{
	return GetModelFileName(InType);
}

const char* GfAssetSetupBelonging::GetMotionFileName(GfAssetType InType)
{
	if (GetMotionFileIndex() == NO_INDEX)
	{
		return nullptr;
	}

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

uint32 GfAssetSetupBelonging::GetModelFileIndex()
{
	return GfAssetFileIndex_Obj_Model;
}

uint32 GfAssetSetupBelonging::GetArchiveFileIndex()
{
	return GfAssetFileIndex_Obj_Archive;
}

const char* GfAssetSetupBelonging::GetPath()
{
	return "/model/";
}

GfAssetType GfAssetSetupBelonging::GetAssetType() const
{
	return GfAssetType_Option;
}

void GfAssetSetupBelonging::Initialize(GfAssetHandle InAssetHandle, const GfObjParamsBelonging& InParams)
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
