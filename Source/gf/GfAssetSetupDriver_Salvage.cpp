#include "GfAssetSetupDriver_Salvage.h"

#include "GfAssetCommon.h"
#include "GfAssetFiles.h"
#include "GfAssetManager.h"
#include "GfAssetPack.h"
#include "GfDataDriver.h"
#include "GfGameUtil.h"
#include "GfObjCommon.h"
#include "GfObjSetupDriver.h"

const char* GfAssetSetupDriver_Salvage::GetAssetCategoryName()
{
	return "Sal";
}

const char* GfAssetSetupDriver_Salvage::GetModelFileName(GfAssetType InType)
{
	return GfGameUtil::GetDriverSalvageModel(ObjId);
}

const char* GfAssetSetupDriver_Salvage::GetArchiveFileName(GfAssetType InType)
{
	return GetModelFileName(InType);
}

const char* GfAssetSetupDriver_Salvage::GetSalvageMotionFileName(GfAssetType InType)
{
	if (InType != GfAssetType_WeaponMot)
	{
		return nullptr;
	}

	static mm::Str128 FileName;

	FileName = mm::Str128::Format("%s_%d", GfDataDriver::GetMotionResourceName(ObjId), GF_ASSET_POSTFIX_SALVAGE);

	return FileName;
}

const char* GfAssetSetupDriver_Salvage::GetSalvageSoundAnimFileName(GfAssetType InType)
{
	if (InType != GetAssetType())
	{
		return nullptr;
	}

	static mm::Str128 FileName;

	FileName = mm::Str128::Format("%s_%d", GfDataDriver::GetMotionResourceName(ObjId), GF_ASSET_POSTFIX_SALVAGE);

	return FileName;
}

uint32 GfAssetSetupDriver_Salvage::GetSalvageMotionFileIndex()
{
	return GfAssetFileIndex_Pc_Motion_Salvage;
}

uint32 GfAssetSetupDriver_Salvage::GetSalvageSoundAnimFileIndex()
{
	return GfAssetFileIndex_Pc_SoundAnim_Salvage;
}

void GfAssetSetupDriver_Salvage::Initialize(GfAssetHandle InAssetHandle, const GfObjParamsDriver& InParams)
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

	FilesInfo.SetAssetType(GetMotionAssetType());

	if (const char* MotionFileName = GetMotionFileName(FilesInfo.AssetType))
	{
		FilesInfo.SetAssetName(MotionFileName);

		GfAssetPack* MotionAssetPack = GfAssetManager::CreateAssetPack(FilesInfo);

		if (not SetupResourceRef(MotionAssetPack, GetMotionFileIndex(), MotionFileName))
		{
			GfAssetManager::SetMotionResourceName(AssetHandle, MotionFileName);

			MotionAssetPack->AddResource(GetMotionFileIndex(), "%s%s.mot", GetPath(), MotionFileName);
		}
	}

	FilesInfo.SetAssetType(GetMotionAssetType());

	if (const char* EffectFileName = GetEffectFileName(FilesInfo.AssetType))
	{
		FilesInfo.SetAssetName(EffectFileName);

		GfAssetPack* EffectAssetPack = GfAssetManager::CreateAssetPack(FilesInfo);

		if (not SetupResourceRef(EffectAssetPack, GetEffectFileIndex(), EffectFileName))
		{
			EffectAssetPack->AddResource(GetEffectFileIndex(), "%s%s.wiefb", GetEffectPath(), EffectFileName);
		}
	}

	FilesInfo.SetAssetType(GfAssetType_WeaponMot);

	if (const char* SalvageMotionFileName = GetSalvageMotionFileName(FilesInfo.AssetType))
	{
		FilesInfo.SetAssetName(SalvageMotionFileName);
		FilesInfo.AddAssetName(GetAssetCategoryName());

		GfAssetPack* SalvageMotionAssetPack = GfAssetManager::CreateAssetPack(FilesInfo);

		if (not SetupResourceRef(SalvageMotionAssetPack, GetSalvageMotionFileIndex(), SalvageMotionFileName))
		{
			SalvageMotionAssetPack->AddResource(GetSalvageMotionFileIndex(), "%s%s.mot", GetPath(), SalvageMotionFileName);
		}
	}

	FilesInfo.SetAssetType(GetAssetType());
	FilesInfo.AddBackupAssetType(GfAssetType_Temp);

	if (const char* SalvageSoundAnimFileName = GetSalvageSoundAnimFileName(FilesInfo.AssetType))
	{
		FilesInfo.SetAssetName(SalvageSoundAnimFileName);
		FilesInfo.AddAssetName(GetAssetCategoryName());

		GfAssetPack* SalvageSoundAnimAssetPack = GfAssetManager::CreateAssetPack(FilesInfo);

		if (not SetupResourceRef(SalvageSoundAnimAssetPack, GetSalvageSoundAnimFileIndex(), SalvageSoundAnimFileName))
		{
			SalvageSoundAnimAssetPack->AddResource(GetSalvageSoundAnimFileIndex(), "%s%s.stp", GetSoundAnimPath(), SalvageSoundAnimFileName);
		}
	}

	RequestFootstepSePack(InAssetHandle, GetFootstepType(), GfAssetFileIndex_Pc_Sound_Foot1, GfAssetFileIndex_Pc_Sound_Foot2);
}
