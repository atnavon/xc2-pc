#include "GfAssetSetupEnemyWeapon.h"

#include "GfAssetFiles.h"
#include "GfAssetManager.h"
#include "GfObjSetupEnemyWeapon.h"

GfAssetSetupEnemyWeapon::GfAssetSetupEnemyWeapon()
{
}

GfAssetSetupEnemyWeapon::~GfAssetSetupEnemyWeapon()
{
}

const char* GfAssetSetupEnemyWeapon::GetModelFileName(GfAssetType InType)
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

const char* GfAssetSetupEnemyWeapon::GetArchiveFileName(GfAssetType InType)
{
	return GetModelFileName(InType);
}

const char* GfAssetSetupEnemyWeapon::GetMotionFileName(GfAssetType InType)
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

const char* GfAssetSetupEnemyWeapon::GetEffectPointFileName(GfAssetType InType)
{
	return GetModelFileName(InType);
}

const char* GfAssetSetupEnemyWeapon::GetSoundAnimFileName(GfAssetType InType)
{
	const char* Path = Append.GetModelResourceName();

	if (mm::String::IsNullOrEmpty(Path))
	{
		return nullptr;
	}

	return Path;
}

uint32 GfAssetSetupEnemyWeapon::GetModelFileIndex()
{
	return GfAssetFileIndex_Obj_Model;
}

uint32 GfAssetSetupEnemyWeapon::GetArchiveFileIndex()
{
	return GfAssetFileIndex_Obj_Archive;
}

uint32 GfAssetSetupEnemyWeapon::GetMotionFileIndex()
{
	return GfAssetFileIndex_Obj_Motion;
}

uint32 GfAssetSetupEnemyWeapon::GetEffectPointFileIndex()
{
	return GfAssetFileIndex_Obj_EffectPoint;
}

uint32 GfAssetSetupEnemyWeapon::GetSoundAnimFileIndex()
{
	return GfAssetFileIndex_Obj_SoundAnim;
}

const char* GfAssetSetupEnemyWeapon::GetPath()
{
	return "/model/";
}

GfAssetType GfAssetSetupEnemyWeapon::GetAssetType() const
{
	return GfAssetType_Option;
}

void GfAssetSetupEnemyWeapon::Initialize(GfAssetHandle InAssetHandle, const GfObjParamsEnemyWeapon& InParams)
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
