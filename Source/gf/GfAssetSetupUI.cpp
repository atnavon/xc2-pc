#include "GfAssetSetupUI.h"

#include "GfAssetFiles.h"
#include "GfAssetManager.h"
#include "GfBdat_RSC_MapObjList.h"
#include "GfObjSetupUI.h"

GfAssetSetupUI::GfAssetSetupUI()
{
}

GfAssetSetupUI::~GfAssetSetupUI()
{
}

const char* GfAssetSetupUI::GetAssetCategoryName()
{
	return "Sal";
}

const char* GfAssetSetupUI::GetModelFileName(GfAssetType InType)
{
	GfAssetResourceRef* ResourceRef = GetResourceRef(GetModelFileIndex());

	if (ResourceRef)
	{
		return ResourceRef->Path;
	}

	const char* Path = RSC_MapObjList_Model(ObjId);

	if (mm::String::IsNullOrEmpty(Path))
	{
		return nullptr;
	}

	return Path;
}

const char* GfAssetSetupUI::GetArchiveFileName(GfAssetType InType)
{
	return GetModelFileName(InType);
}

uint32 GfAssetSetupUI::GetModelFileIndex()
{
	return GfAssetFileIndex_Obj_Model;
}

uint32 GfAssetSetupUI::GetArchiveFileIndex()
{
	return GfAssetFileIndex_Obj_Archive;
}

const char* GfAssetSetupUI::GetPath()
{
	return "/model/";
}

GfAssetType GfAssetSetupUI::GetAssetType() const
{
	return GfAssetType_Temp;
}

void GfAssetSetupUI::Initialize(GfAssetHandle InAssetHandle, const GfObjParamsUI& InParams)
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

	GfAssetPack* CoreAssetPack = GfAssetManager::CreateAssetPack(FilesInfo);

	RequestCoreResource(CoreAssetPack, AssetHandle, FilesInfo.AssetType);
}
