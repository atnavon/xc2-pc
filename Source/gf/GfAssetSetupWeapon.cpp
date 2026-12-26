#include "GfAssetSetupWeapon.h"

#include "GfAssetFiles.h"
#include "GfAssetManager.h"
#include "GfObjSetupWeapon.h"

GfAssetSetupWeapon::GfAssetSetupWeapon()
{
}

GfAssetSetupWeapon::~GfAssetSetupWeapon()
{
}

const char* GfAssetSetupWeapon::GetModelFileName(GfAssetType InType)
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

const char* GfAssetSetupWeapon::GetArchiveFileName(GfAssetType InType)
{
	return GetModelFileName(InType);
}

const char* GfAssetSetupWeapon::GetMotionFileName(GfAssetType InType)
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

const char* GfAssetSetupWeapon::GetEffectPointFileName(GfAssetType InType)
{
	return GetModelFileName(InType);
}

const char* GfAssetSetupWeapon::GetSoundAnimFileName(GfAssetType InType)
{
	const char* Path = Append.GetModelResourceName();

	if (mm::String::IsNullOrEmpty(Path))
	{
		return nullptr;
	}

	return Path;
}

uint32 GfAssetSetupWeapon::GetModelFileIndex()
{
	return GfAssetFileIndex_Weapon_Model;
}

uint32 GfAssetSetupWeapon::GetArchiveFileIndex()
{
	return GfAssetFileIndex_Weapon_Archive;
}

uint32 GfAssetSetupWeapon::GetMotionFileIndex()
{
	return GfAssetFileIndex_Weapon_Motion;
}

uint32 GfAssetSetupWeapon::GetEffectPointFileIndex()
{
	return GfAssetFileIndex_Weapon_EffectPoint;
}

uint32 GfAssetSetupWeapon::GetSoundAnimFileIndex()
{
	return GfAssetFileIndex_Weapon_SoundAnim;
}

const char* GfAssetSetupWeapon::GetPath()
{
	return "/model/";
}

GfAssetType GfAssetSetupWeapon::GetAssetType() const
{
	return GfAssetType_Weapon;
}

void GfAssetSetupWeapon::Initialize(GfAssetHandle InAssetHandle, const GfObjParamsWeapon& InParams)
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

	GfAssetPack* CoreAssetPack = GfAssetManager::CreateAssetPack(FilesInfo);

	RequestCoreResource(CoreAssetPack, AssetHandle, FilesInfo.AssetType);
}
