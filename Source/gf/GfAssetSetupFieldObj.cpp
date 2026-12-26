#include "GfAssetSetupFieldObj.h"

#include "GfAssetFiles.h"
#include "GfAssetManager.h"
#include "GfBdat_RSC_dropitemList.h"
#include "GfObjSetupFieldObj.h"

GfAssetSetupFieldObj::GfAssetSetupFieldObj()
{
}

GfAssetSetupFieldObj::~GfAssetSetupFieldObj()
{
}

const char* GfAssetSetupFieldObj::GetModelFileName(GfAssetType InType)
{
	if (GfAssetResourceRef* ResourceRef = GetResourceRef(GetModelFileIndex()))
	{
		return ResourceRef->Path;
	}

	const char* FileName = RSC_dropitemList_mdo(ObjId);

	if (mm::String::IsNullOrEmpty(FileName))
	{
		return nullptr;
	}

	return FileName;
}

const char* GfAssetSetupFieldObj::GetEffectAnimFileName(GfAssetType InType)
{
	return GetModelFileName(InType);
}

uint32 GfAssetSetupFieldObj::GetModelFileIndex()
{
	return GfAssetFileIndex_Gmk_Model;
}

uint32 GfAssetSetupFieldObj::GetEffectAnimFileIndex()
{
	return GfAssetFileIndex_Gmk_EffectAnim;
}

const char* GfAssetSetupFieldObj::GetPath()
{
	return "/model/oj/";
}

GfAssetType GfAssetSetupFieldObj::GetAssetType() const
{
	return GfAssetType_FieldObj;
}

void GfAssetSetupFieldObj::Initialize(GfAssetHandle& InAssetHandle, const GfObjParamsFieldObj& InParams)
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

	GfAssetPack* CoreAssetPack = GfAssetManager::CreateAssetPack(FilesInfo);

	RequestCoreResource(CoreAssetPack, AssetHandle, FilesInfo.AssetType);
}
