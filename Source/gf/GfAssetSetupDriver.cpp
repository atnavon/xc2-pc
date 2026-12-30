#include "GfAssetSetupDriver.h"

#include "GfAssetFiles.h"
#include "GfAssetManager.h"
#include "GfAssetPack.h"
#include "GfDataDriver.h"
#include "GfDataParty.h"
#include "GfDataSound.h"
#include "GfDataWeapon.h"
#include "GfGameUtil.h"
#include "GfObjSetupDriver.h"

GfAssetSetupDriver::GfAssetSetupDriver()
{
}

GfAssetSetupDriver::~GfAssetSetupDriver()
{
}

const char* GfAssetSetupDriver::GetModelFileName(GfAssetType InType)
{
	GfAssetResourceRef* ResourceRef = GetResourceRef(GetModelFileIndex());

	if (ResourceRef)
	{
		return ResourceRef->Path;
	}

	if (ObjParams->ModelResource)
	{
		return ObjParams->ModelResource;
	}

	const char* FileName = GfGameUtil::GetDriverModel(ObjId, GfObjUseIsEvent(ObjParams->Use), ObjParams->Use == GfObjUse_EventCutscene);

	if (mm::String::IsNullOrEmpty(FileName))
	{
		return nullptr;
	}

	return FileName;
}

const char* GfAssetSetupDriver::GetArchiveFileName(GfAssetType InType)
{
	GfAssetResourceRef* ResourceRef = GetResourceRef(GetArchiveFileIndex());

	if (ResourceRef)
	{
		return ResourceRef->Path;
	}

	if (ObjParams->ModelResource)
	{
		return ObjParams->ModelResource;
	}

	const char* FileName = GfGameUtil::GetDriverModel(ObjId, GfObjUseIsEvent(ObjParams->Use), ObjParams->Use == GfObjUse_EventCutscene);

	if (mm::String::IsNullOrEmpty(FileName))
	{
		return nullptr;
	}

	return FileName;
}

const char* GfAssetSetupDriver::GetMotionFileName(GfAssetType InType)
{
	if (InType != GetMotionAssetType())
	{
		return nullptr;
	}

	GfAssetResourceRef* ResourceRef = GetResourceRef(GetMotionFileIndex());

	if (ResourceRef)
	{
		return ResourceRef->Path;
	}

	const char* FileName = GfDataDriver::GetMotionResourceName(ObjId);

	if (mm::String::IsNullOrEmpty(FileName))
	{
		return nullptr;
	}

	return FileName;
}

const char* GfAssetSetupDriver::GetEffectPointFileName(GfAssetType InType)
{
	return GetModelFileName(InType);
}

const char* GfAssetSetupDriver::GetEffectAnimFileName(GfAssetType InType)
{
	return GfDataDriver::GetEffectResourceName(ObjId);
}

const char* GfAssetSetupDriver::GetEffectFileName(GfAssetType InType)
{
	if (InType != GetMotionAssetType())
	{
		return nullptr;
	}

	return GetEffectAnimFileName(InType);
}

const char* GfAssetSetupDriver::GetSoundAnimFileName(GfAssetType InType)
{
	if (InType != GetAssetType())
	{
		return nullptr;
	}

	const char* FileName = GfDataDriver::GetMotionResourceName(ObjId);

	if (mm::String::IsNullOrEmpty(FileName))
	{
		return nullptr;
	}

	return FileName;
}

uint32 GfAssetSetupDriver::GetModelFileIndex()
{
	return GfAssetFileIndex_Pc_Model;
}

uint32 GfAssetSetupDriver::GetArchiveFileIndex()
{
	return GfAssetFileIndex_Pc_Archive;
}

uint32 GfAssetSetupDriver::GetMotionFileIndex()
{
	return GfAssetFileIndex_Pc_Motion;
}

uint32 GfAssetSetupDriver::GetEffectPointFileIndex()
{
	return GfAssetFileIndex_Pc_EffectPoint;
}

uint32 GfAssetSetupDriver::GetEffectAnimFileIndex()
{
	return GfAssetFileIndex_Pc_EffectAnim;
}

uint32 GfAssetSetupDriver::GetEffectFileIndex()
{
	return GfAssetFileIndex_Pc_Effect;
}

uint32 GfAssetSetupDriver::GetSoundAnimFileIndex()
{
	return GfAssetFileIndex_Pc_SoundAnim;
}

const char* GfAssetSetupDriver::GetPath()
{
	return "/model/";
}

GfAssetType GfAssetSetupDriver::GetAssetType() const
{
	return GfAssetType_Driver;
}

GfAssetType GfAssetSetupDriver::GetMotionAssetType() const
{
	return GfAssetType_DriverMot;
}

GfAssetType GfAssetSetupDriver::GetEventMotionAssetType() const
{
	return GfAssetType_Temp;
}

void GfAssetSetupDriver::Initialize(GfAssetHandle InAssetHandle, const GfObjParamsDriver& InParams)
{
	SetupParams(InAssetHandle, InParams);

	if (not CheckValidResource())
	{
		return;
	}

	GfAssetFilesInfo FilesInfo;

	FilesInfo.Setup(AssetHandle, ObjParams->Priority);
	FilesInfo.SetAssetType(GetAssetType());

	if (GfObjUseIsEvent(ObjParams->Use))
	{
		FilesInfo.AddBackupAssetType(GfAssetType_Temp);
	}

	FilesInfo.SetAssetName(GetModelFileName(FilesInfo.AssetType));

	GfAssetPack* CoreAssetPack = GfAssetManager::CreateAssetPack(FilesInfo);

	RequestCoreResource(CoreAssetPack, AssetHandle, FilesInfo.AssetType);

	FilesInfo.SetAssetType(GetMotionAssetType());

	if (GfObjUseIsEvent(ObjParams->Use) or GfObjUseIsUI(ObjParams->Use))
	{
		FilesInfo.AddBackupAssetType(GfAssetType_Temp);
	}

	FilesInfo.AddBackupAssetType(GfAssetType_NpcMot);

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

	if (GfGameUtil::IsNeedRetargetDriver(InParams.Id, GfObjUseIsEvent(InParams.Use), InParams.Use == GfObjUse_EventCutscene))
	{
		const char* RetargetMotionFileName = GfGameUtil::GetDriverModel(InParams.Id, GfObjUseIsEvent(InParams.Use), InParams.Use == GfObjUse_EventCutscene);

		FilesInfo.SetAssetName(RetargetMotionFileName);
		FilesInfo.AddAssetName(GfObjUseIsEvent(InParams.Use) ? "EDR" : "DR");

		GfAssetPack* RetargetAssetPack = GfAssetManager::CreateAssetPack(FilesInfo);

		if (not SetupResourceRef(RetargetAssetPack, GfAssetFileIndex_Pc_Motion_Retarget, RetargetMotionFileName))
		{
			GfAssetManager::SetMotionResourceName(AssetHandle, RetargetMotionFileName);

			RetargetAssetPack->AddResource(GfAssetFileIndex_Pc_Motion_Retarget, "%s%s.mot", GfObjUseIsEvent(InParams.Use) ? GetEventPath() : GetPath(), RetargetMotionFileName);
			RetargetAssetPack->AddResource(GfAssetFileIndex_Pc_Archive_Retarget, "%s%s.arc", GetPath(), GfDataDriver::GetModelResourceName(InParams.Id));
		}
	}

	FilesInfo.SetAssetType(GetEventMotionAssetType());
	FilesInfo.AddBackupAssetType(GfAssetType_NpcMot);

	if (const char* EventMotionFileName = GetEventMotionFileName(FilesInfo.AssetType))
	{
		FilesInfo.SetAssetName(EventMotionFileName);
		FilesInfo.AddAssetName(GetAssetCategoryName());

		GfAssetPack* EventMotionAssetPack = GfAssetManager::CreateAssetPack(FilesInfo);

		if (not SetupResourceRef(EventMotionAssetPack, GetEventMotionFileIndex(), EventMotionFileName))
		{
			EventMotionAssetPack->AddResource(GetEventMotionFileIndex(), "%s%s.mot", GetEventPath(), EventMotionFileName);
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

		if (uint32 AsmWeaponTypeId = GfDataWeapon::GetAsmWeaponTypeId(WeaponInfo.TypeId))
		{
			uint32 EffectWeaponTypeId = GfDataWeapon::GetEffectWeaponTypeId(WeaponInfo.TypeId);
			mm::Str128 WeaponResourceName;

			if (GfDataDriver::GetWeaponResourceName(WeaponResourceName, ObjId, AsmWeaponTypeId))
			{
				FilesInfo.SetAssetType(GfAssetType_WeaponMot);
				FilesInfo.SetAssetName(WeaponResourceName);
				FilesInfo.AddAssetName(mm::Str32::Format("_bl%04d", WeaponInfo.BladeId));

				GfAssetPack* WeaponAssetPack = GfAssetManager::CreateAssetPack(FilesInfo);

				mm::Str128 WeaponEffectResourceName;

				GfDataDriver::GetWeaponResourceName(WeaponEffectResourceName, ObjId, EffectWeaponTypeId);

				if (not SetupResourceRef(WeaponAssetPack, GfDataDriver::GetWeaponMotionFileIndex(AsmWeaponTypeId), WeaponResourceName))
				{
					WeaponAssetPack->AddResource(GfDataDriver::GetWeaponMotionFileIndex(AsmWeaponTypeId), "%s%s.mot", GetPath(), WeaponResourceName);
					WeaponAssetPack->AddResource(GfDataDriver::GetWeaponWeaponTrailFileIndex(AsmWeaponTypeId), "%s%s.wiswt", GetPath(), WeaponResourceName);
					WeaponAssetPack->AddResource(GfDataDriver::GetWeaponEffectAnimFileIndex(AsmWeaponTypeId), "%s%s.wieab", GetEffectPath(), WeaponEffectResourceName);
				}

				FilesInfo.SetAssetType(GfAssetType_WeaponEff);

				if (GfObjUseIsEvent(InParams.Use))
				{
					FilesInfo.AddBackupAssetType(GfAssetType_NpcEff);
				}

				FilesInfo.SetAssetName(WeaponEffectResourceName);
				FilesInfo.AddAssetName(mm::Str32::Format("_bl%04d", WeaponInfo.BladeId));

				if (GfDataDriver::IsNeedAttributeResource(ObjId, WeaponInfo.BladeId))
				{
					FilesInfo.AddAssetName(mm::Str32::Format("_%s", GfGameUtil::GetAttributeName(WeaponInfo.Attribute)));
				}

				GfAssetPack* WeaponEffectAssetPack = GfAssetManager::CreateAssetPack(FilesInfo);
				uint32 WeaponEffectFileIndex = GfDataDriver::GetWeaponEffectFileIndex(AsmWeaponTypeId);

				if (GfDataDriver::IsNeedAttributeResource(ObjId, WeaponInfo.BladeId))
				{
					WeaponEffectAssetPack->AddResource(WeaponEffectFileIndex, "%s%s_%s.wiefb", GetEffectPath(), WeaponEffectResourceName, GfGameUtil::GetAttributeName(WeaponInfo.Attribute));
				}
				else
				{
					WeaponEffectAssetPack->AddResource(WeaponEffectFileIndex, "%s%s.wiefb", GetEffectPath(), WeaponEffectResourceName);
				}

				mm::InlineVector<uint32, 2> DeathblowIndices;

				if (ObjId == GfDriverId_Rex and WeaponInfo.BladeId == GfBladeId_Hikari)
				{
					DeathblowIndices.Add(1);
				}
				else if (ObjId == GfDriverId_Rex and WeaponInfo.BladeId == GfBladeId_Pneuma)
				{
					DeathblowIndices.Add(2);
				}
				else if (ObjId == GfDriverId_Rex and AsmWeaponTypeId == GfWeaponTypeId_TwinRings)
				{
					DeathblowIndices.Add(1);
				}
				else if (ObjId == GfDriverId_Nia and WeaponInfo.BladeId != GfBladeId_Byakko and AsmWeaponTypeId == GfWeaponTypeId_TwinRings)
				{
					DeathblowIndices.Add(1);
				}
				else
				{
					DeathblowIndices.Add(0);
				}

				if (ObjId == GfDriverId_Rex and WeaponInfo.BladeId == GfBladeId_Homura and GfDataParty::IsExistBlade(GfBladeId_Nia))
				{
					DeathblowIndices.Add(3);
				}
				else if (ObjId == GfDriverId_Rex and WeaponInfo.BladeId == GfBladeId_Nia and GfDataParty::IsExistBlade(GfBladeId_Homura))
				{
					DeathblowIndices.Add(1);
				}

				for (uint32 j = 0; j < DeathblowIndices.GetSize(); ++j)
				{
					mm::Str128 DeathblowEffectAnimFileName = mm::Str128::Format("%s_deathblow_%02d", WeaponEffectResourceName, DeathblowIndices[j]);

					FilesInfo.SetAssetType(GfAssetType_NpcArc);
					FilesInfo.SetAssetName(DeathblowEffectAnimFileName);

					GfAssetPack* DeathblowEffectAnimAssetPack = GfAssetManager::CreateAssetPack(FilesInfo);

					DeathblowEffectAnimAssetPack->AddResource(GfDataDriver::GetDeathBlowEffectAnimFileIndex(j, DeathblowIndices[j]), "%s%s.wieab", GetEffectPath(), DeathblowEffectAnimFileName);

					FilesInfo.SetAssetType(GfAssetType_WeaponEff);

					if (GfObjUseIsEvent(InParams.Use))
					{
						FilesInfo.AddBackupAssetType(GfAssetType_NpcEff);
					}

					mm::Str128 DeathblowEffectFileName = mm::Str128::Format("%s_deathblow_%02d", WeaponEffectResourceName, DeathblowIndices[j]);

					if (GfDataDriver::IsNeedDeathblowAttributeResource(ObjId, WeaponInfo.BladeId))
					{
						DeathblowEffectFileName.AppendFormat("_%s", GfGameUtil::GetAttributeName(WeaponInfo.Attribute));
					}

					FilesInfo.SetAssetName(DeathblowEffectFileName);

					GfAssetPack* DeathblowEffectAssetPack = GfAssetManager::CreateAssetPack(FilesInfo);

					DeathblowEffectAssetPack->AddResource(GfDataDriver::GetDeathBlowEffectFileIndex(j, DeathblowIndices[j]), "%s%s.wiefb", GetEffectPath(), DeathblowEffectFileName);
				}

				if (WeaponInfo.TypeId == GfWeaponTypeId_Monado)
				{
					mm::Str128 MonadoEffectFileName = mm::Str128::Format("%s_monado", WeaponEffectResourceName);

					FilesInfo.SetAssetType(GfAssetType_NpcArc);
					FilesInfo.SetAssetName(MonadoEffectFileName);

					GfAssetPack* MonadoEffectAnimAssetPack = GfAssetManager::CreateAssetPack(FilesInfo);

					MonadoEffectAnimAssetPack->AddResource(GfDataDriver::GetDeathBlowEffectAnimFileIndex(2, 0), "%s%s.wieab", GetEffectPath(), MonadoEffectFileName);

					FilesInfo.SetAssetType(GfAssetType_WeaponEff);

					if (GfObjUseIsEvent(InParams.Use))
					{
						FilesInfo.AddBackupAssetType(GfAssetType_NpcEff);
					}

					GfAssetPack* MonadoEffectAssetPack = GfAssetManager::CreateAssetPack(FilesInfo);

					MonadoEffectAssetPack->AddResource(GfDataDriver::GetDeathBlowEffectFileIndex(2, 0), "%s%s.wiefb", GetEffectPath(), MonadoEffectFileName);
				}
			}

			if (const char* PackFileName = GfDataSound::GetWeaponSePackFile(AsmWeaponTypeId))
			{
				FilesInfo.SetAssetType(GfAssetType_Sound);
				FilesInfo.AddBackupAssetType(GfAssetType_Temp);
				FilesInfo.SetAssetName(PackFileName);

				GfAssetPack* AssetPack = GfAssetManager::CreateAssetPack(FilesInfo);

				AssetPack->AddSoundResource(GfAssetFileIndex_Pc_Sound_Weapon_START + AsmWeaponTypeId - 1, "%s%s.xsp", GetSoundPath(), PackFileName);
			}
		}
	}

	RequestFootstepSePack(InAssetHandle, GetFootstepType(), GfAssetFileIndex_Pc_Sound_Foot1, GfAssetFileIndex_Pc_Sound_Foot2);
}

GfFootstepType GfAssetSetupDriver::GetFootstepType() const
{
	return GfDataDriver::GetFootstepType(ObjId);
}
