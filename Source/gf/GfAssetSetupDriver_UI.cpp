#include "GfAssetSetupDriver_UI.h"

#include "GfAssetCommon.h"
#include "GfAssetFiles.h"
#include "GfAssetManager.h"
#include "GfAssetPack.h"
#include "GfDataDriver.h"
#include "GfDataWeapon.h"
#include "GfGameUtil.h"
#include "GfObjSetupDriver.h"

const char* GfAssetSetupDriver_UI::GetUIMotionFileName(GfAssetType InType)
{
	if (InType != GfAssetType_Temp)
	{
		return nullptr;
	}

	static mm::Str128 FileName;

	FileName = mm::Str128::Format("%s_%d", GfDataDriver::GetMotionResourceName(ObjId), GF_ASSET_POSTFIX_UI);

	return FileName;
}

const char* GfAssetSetupDriver_UI::GetUISoundAnimFileName(GfAssetType InType)
{
	if (InType != GetAssetType())
	{
		return nullptr;
	}

	static mm::Str128 FileName;

	FileName = mm::Str128::Format("%s_%d", GfDataDriver::GetMotionResourceName(ObjId), GF_ASSET_POSTFIX_UI);

	return FileName;
}

uint32 GfAssetSetupDriver_UI::GetUIMotionFileIndex()
{
	return GfAssetFileIndex_Pc_Motion_UI;
}

uint32 GfAssetSetupDriver_UI::GetUISoundAnimFileIndex()
{
	return GfAssetFileIndex_Pc_SoundAnim_UI;
}

GfAssetType GfAssetSetupDriver_UI::GetEventMotionAssetType() const
{
	return GfAssetType_Temp;
}

void GfAssetSetupDriver_UI::Initialize(GfAssetHandle InAssetHandle, const GfObjParamsDriver& InParams)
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

	FilesInfo.SetAssetType(GfAssetType_Temp);

	if (const char* UIMotionFileName = GetUIMotionFileName(FilesInfo.AssetType))
	{
		FilesInfo.SetAssetName(UIMotionFileName);

		GfAssetPack* UIMotionAssetPack = GfAssetManager::CreateAssetPack(FilesInfo);

		if (not SetupResourceRef(UIMotionAssetPack, GetUIMotionFileIndex(), UIMotionFileName))
		{
			UIMotionAssetPack->AddResource(GetUIMotionFileIndex(), "%s%s.mot", GetPath(), UIMotionFileName);
		}
	}

	const char* ModelFileName = GetModelFileName(GetAssetType());

	if (GfGameUtil::IsNeedRetargetDriverResource(ModelFileName))
	{
		mm::Str128 RetargetMotionFileName = mm::Str128::Format("%s_%d", ModelFileName, GF_ASSET_POSTFIX_UI);

		FilesInfo.SetAssetName(RetargetMotionFileName);
		FilesInfo.AddAssetName("DR");

		GfAssetPack* RetargetAssetPack = GfAssetManager::CreateAssetPack(FilesInfo);

		if (not SetupResourceRef(RetargetAssetPack, GfAssetFileIndex_Pc_Motion_Retarget, RetargetMotionFileName))
		{
			GfAssetManager::SetMotionResourceName(AssetHandle, RetargetMotionFileName);

			RetargetAssetPack->AddResource(GfAssetFileIndex_Pc_Motion_Retarget, "%s%s.mot", GetPath(), RetargetMotionFileName);
			RetargetAssetPack->AddResource(GfAssetFileIndex_Pc_Archive_Retarget, "%s%s.arc", GetPath(), GfDataDriver::GetModelResourceName(InParams.Id));
		}
	}

	FilesInfo.SetAssetType(GetAssetType());

	if (const char* UISoundAnimFileName = GetUISoundAnimFileName(FilesInfo.AssetType))
	{
		FilesInfo.SetAssetName(UISoundAnimFileName);
		FilesInfo.AddAssetName(GetAssetCategoryName());

		GfAssetPack* UISoundAnimAssetPack = GfAssetManager::CreateAssetPack(FilesInfo);

		if (not SetupResourceRef(UISoundAnimAssetPack, GetUISoundAnimFileIndex(), UISoundAnimFileName))
		{
			UISoundAnimAssetPack->AddResource(GetUISoundAnimFileIndex(), "%s%s.stp", GetSoundAnimPath(), UISoundAnimFileName);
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

	for (uint32 i = 0; i < InParams.WeaponInfos.GetSize(); ++i)
	{
		const GfObjParamsDriverWeaponInfo& WeaponInfo = InParams.WeaponInfos[i];

		FilesInfo.Setup(AssetHandle, ObjParams->Priority);
		FilesInfo.SetAssetType(GfAssetType_Temp);

		if (uint32 AsmWeaponTypeId = GfDataWeapon::GetAsmWeaponTypeId(WeaponInfo.TypeId))
		{
			mm::Str128 WeaponResourceName;

			if (GfDataDriver::GetWeaponResourceName(WeaponResourceName, ObjId, AsmWeaponTypeId))
			{
				FilesInfo.SetAssetName(WeaponResourceName);
				FilesInfo.AddAssetName(mm::Str32::Format("_bl%04d", WeaponInfo.BladeId));

				GfAssetPack* WeaponAssetPack = GfAssetManager::CreateAssetPack(FilesInfo);

				if (not SetupResourceRef(WeaponAssetPack, GfDataDriver::GetWeaponMotionFileIndex(AsmWeaponTypeId), WeaponResourceName))
				{
					WeaponAssetPack->AddResource(GfDataDriver::GetWeaponMotionFileIndex(AsmWeaponTypeId), "%s%s.mot", GetPath(), WeaponResourceName);
					WeaponAssetPack->AddResource(GfDataDriver::GetWeaponEffectAnimFileIndex(AsmWeaponTypeId), "%s%s.wieab", GetEffectPath(), WeaponResourceName);
				}
			}
		}
	}

	RequestFootstepSePack(InAssetHandle, GetFootstepType(), GfAssetFileIndex_Pc_Sound_Foot1, GfAssetFileIndex_Pc_Sound_Foot2);
}
