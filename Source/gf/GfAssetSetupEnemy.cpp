#include "GfAssetSetupEnemy.h"

#include "GfAssetFiles.h"
#include "GfAssetManager.h"
#include "GfAssetPack.h"
#include "GfBdat_CHR_Bl.h"
#include "GfBdat_CHR_Dr.h"
#include "GfBdat_CHR_EnArrange.h"
#include "GfBdat_RSC_En.h"
#include "GfDataBlade.h"
#include "GfDataDriver.h"
#include "GfDataEnemy.h"
#include "GfDataHana.h"
#include "GfDataWeapon.h"
#include "GfGameUtil.h"
#include "GfObjSetupEnemy.h"

#include "bdat/Sheet.h"

static bool IsEnemyOrNpcResource(const char* InFileName)
{
	return mm::String::Contains(InFileName, "en/") or mm::String::Contains(InFileName, "np/");
}

GfAssetSetupEnemy::GfAssetSetupEnemy()
{
}

GfAssetSetupEnemy::~GfAssetSetupEnemy()
{
}

const char* GfAssetSetupEnemy::GetModelFileName(GfAssetType InType)
{
	GfAssetResourceRef* ResourceRef = GetResourceRef(GetModelFileIndex());

	if (ResourceRef)
	{
		return ResourceRef->Path;
	}

	const char* Path = GfDataEnemy::GetModelResourceName(ObjId);

	if (mm::String::IsNullOrEmpty(Path))
	{
		return nullptr;
	}

	return ReplaceEnemyModel(Path, EnemyParams->Use == GfObjUse_EventCutscene);
}

const char* GfAssetSetupEnemy::GetArchiveFileName(GfAssetType InType)
{
	if (InType != GetArchiveAssetType())
	{
		return nullptr;
	}

	return GetModelFileName(InType);
}

const char* GfAssetSetupEnemy::GetMotionFileName(GfAssetType InType)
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

	const char* Path = GfDataEnemy::GetModelResourceName(ObjId);

	if (mm::String::IsNullOrEmpty(Path))
	{
		return nullptr;
	}

	return Path;
}

const char* GfAssetSetupEnemy::GetRetargetMotionFileName(GfAssetType InType)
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

	const char* Path = GfDataEnemy::GetMotionResourceName(ObjId);

	if (mm::String::IsNullOrEmpty(Path))
	{
		return nullptr;
	}

	return Path;
}

const char* GfAssetSetupEnemy::GetEffectPointFileName(GfAssetType InType)
{
	return GetModelFileName(InType);
}

const char* GfAssetSetupEnemy::GetEffectAnimFileName(GfAssetType InType)
{
	if (InType != GfAssetType_NpcEff)
	{
		return nullptr;
	}

	if (const char* Path = mm::String::NullIfEmpty(RSC_En_Comp_Eff(ObjId)))
	{
		return Path;
	}

	if (const char* Path = mm::String::NullIfEmpty(RSC_En_EffectPack(ObjId)))
	{
		return Path;
	}

	return GetEffectPointFileName(InType);
}

const char* GfAssetSetupEnemy::GetEffectFileName(GfAssetType InType)
{
	return GetEffectAnimFileName(InType);
}

const char* GfAssetSetupEnemy::GetSoundAnimFileName(GfAssetType InType)
{
	if (InType != GetAssetType())
	{
		return nullptr;
	}

	const char* Path = GfDataEnemy::GetMotionResourceName(ObjId);

	if (mm::String::IsNullOrEmpty(Path))
	{
		return nullptr;
	}

	return Path;
}

uint32 GfAssetSetupEnemy::GetModelFileIndex()
{
	return GfAssetFileIndex_Npc_Model;
}

uint32 GfAssetSetupEnemy::GetArchiveFileIndex()
{
	return GfAssetFileIndex_Npc_Archive;
}

uint32 GfAssetSetupEnemy::GetMotionFileIndex()
{
	return GfAssetFileIndex_Npc_Motion;
}

uint32 GfAssetSetupEnemy::GetRetargetMotionFileIndex()
{
	return GfAssetFileIndex_Npc_Motion_Retarget;
}

uint32 GfAssetSetupEnemy::GetEffectPointFileIndex()
{
	return GfAssetFileIndex_Npc_EffectPoint;
}

uint32 GfAssetSetupEnemy::GetEffectAnimFileIndex()
{
	return GfAssetFileIndex_Npc_EffectAnim;
}

uint32 GfAssetSetupEnemy::GetEffectFileIndex()
{
	return GfAssetFileIndex_Npc_Effect;
}

uint32 GfAssetSetupEnemy::GetSoundAnimFileIndex()
{
	return GfAssetFileIndex_Npc_SoundAnim;
}

const char* GfAssetSetupEnemy::GetPath()
{
	return "/model/";
}

GfAssetType GfAssetSetupEnemy::GetAssetType() const
{
	return GfAssetType_Npc;
}

void GfAssetSetupEnemy::Initialize(GfAssetHandle InAssetHandle, const GfObjParamsEnemy& InParams)
{
	SetupParams(InAssetHandle, InParams);

	EnemyParams = &InParams;

	if (not CheckValidResource())
	{
		return;
	}

	GfAssetFilesInfo FilesInfo;

	FilesInfo.Setup(AssetHandle, ObjParams->Priority);

	FilesInfo.SetAssetType(GetAssetType());
	FilesInfo.AddBackupAssetType(GfAssetType_Temp);
	FilesInfo.SetAssetName(GetModelFileName(FilesInfo.AssetType));

	GfAssetPack* CoreAssetPack = GfAssetManager::CreateAssetPack(FilesInfo);

	RequestCoreResource(CoreAssetPack, AssetHandle, FilesInfo.AssetType);

	FilesInfo.SetAssetType(GetArchiveAssetType());
	FilesInfo.AddBackupAssetType(GfAssetType_Temp);

	if (const char* ArchiveFileName = GetArchiveFileName(FilesInfo.AssetType))
	{
		FilesInfo.SetAssetName(ArchiveFileName);
		FilesInfo.AddAssetName("En");

		GfAssetPack* ArchiveAssetPack = GfAssetManager::CreateAssetPack(FilesInfo);

		if (not SetupResourceRef(ArchiveAssetPack, GetArchiveFileIndex(), ArchiveFileName))
		{
			ArchiveAssetPack->AddResource(GetArchiveFileIndex(), "%s%s.arc", GetPath(), ArchiveFileName);
		}
	}

	if (not GfGameUtil::IsNeedRetargetDriverResource(GetModelFileName(GetAssetType())))
	{
		FilesInfo.SetAssetType(GetMotionAssetType());
		FilesInfo.AddBackupAssetType(GfAssetType_Temp);

		if (const char* MotionFileName = GetRetargetMotionFileName(FilesInfo.AssetType))
		{
			FilesInfo.SetAssetName(MotionFileName);

			GfAssetPack* MotionAssetPack = GfAssetManager::CreateAssetPack(FilesInfo);

			if (not SetupResourceRef(MotionAssetPack, GetRetargetMotionFileIndex(), MotionFileName))
			{
				GfAssetManager::SetMotionResourceName(AssetHandle, MotionFileName);

				MotionAssetPack->AddResource(GetRetargetMotionFileIndex(), "%s%s.mot", GetPath(), MotionFileName);

				if (const char* AddMotionFileName = GfDataEnemy::GetAddMotionResourceName(ObjId))
				{
					MotionAssetPack->AddResource(GetMotionFileIndex(), "%s%s.mot", GetPath(), AddMotionFileName);
				}
			}
		}
	}
	else
	{
		FilesInfo.SetAssetType(GetMotionAssetType());
		FilesInfo.AddBackupAssetType(GfAssetType_Temp);

		const char* MotionFileName = GetModelFileName(GetAssetType());

		FilesInfo.SetAssetName(MotionFileName);

		GfAssetPack* MotionAssetPack = GfAssetManager::CreateAssetPack(FilesInfo);

		if (not SetupResourceRef(MotionAssetPack, GetRetargetMotionFileIndex(), MotionFileName))
		{
			GfAssetManager::SetMotionResourceName(AssetHandle, MotionFileName);

			MotionAssetPack->AddResource(GetRetargetMotionFileIndex(), "%s%s.mot", GetPath(), MotionFileName);
		}

		FilesInfo.SetAssetName(MotionFileName);
		FilesInfo.AddAssetName("DR");

		GfAssetPack* DriverMotionAssetPack = GfAssetManager::CreateAssetPack(FilesInfo);
		uint32 DriverMotionFileIndex = GetMotionFileIndex();

		DriverMotionAssetPack->AddResource(DriverMotionFileIndex, "%s%s.mot", GetPath(), GfDataDriver::GetModelResourceName(GfGameUtil::GetNeedRetargetDriverId(GetModelFileName(GetAssetType()))));
	}

	FilesInfo.SetAssetType(GfAssetType_Temp);
	FilesInfo.AddBackupAssetType(GfAssetType_NpcMot);

	if (const char* EventMotionFileName = GetEventMotionFileName(FilesInfo.AssetType))
	{
		FilesInfo.SetAssetName(EventMotionFileName);
		FilesInfo.AddAssetName("Evt");

		GfAssetPack* EventMotionAssetPack = GfAssetManager::CreateAssetPack(FilesInfo);

		if (not SetupResourceRef(EventMotionAssetPack, GetEventMotionFileIndex(), EventMotionFileName))
		{
			EventMotionAssetPack->AddResource(GetEventMotionFileIndex(), "%s%s.mot", GetEventPath(), EventMotionFileName);
		}
	}

	uint32 BladeId = InParams.BladeId;
	uint32 AsmWeaponTypeId = GfDataWeapon::GetAsmWeaponTypeId(GfDataBlade::GetWeaponTypeId(BladeId));
	GfAttribute Attribute = GetAttribute(InParams.ArrangeId, BladeId);

	FilesInfo.SetAssetType(GfAssetType_NpcEff);
	FilesInfo.AddBackupAssetType(GfAssetType_NpcMot);

	if (const char* EffectFileName = GetEffectFileName(FilesInfo.AssetType))
	{
		FilesInfo.SetAssetName(EffectFileName);

		GfAssetPack* EffectAssetPack = GfAssetManager::CreateAssetPack(FilesInfo);

		if (not SetupResourceRef(EffectAssetPack, GetEffectFileIndex(), EffectFileName))
		{
			EffectAssetPack->AddResource(GetEffectFileIndex(), "%s%s.wiefb", GetEffectPath(), EffectFileName);
			EffectAssetPack->AddResource(GetEffectAnimFileIndex(), "%s%s.wieab", GetEffectPath(), EffectFileName);
		}
	}

	if (const char* RetargetMotionFileName = GetRetargetMotionFileName(GetMotionAssetType()))
	{
		mm::Str128 WeaponTrailFileName;

		if (AsmWeaponTypeId and (not IsEnemyOrNpcResource(RetargetMotionFileName) or GfObjUseIsEnemyBlade(InParams.Use)))
		{
			WeaponTrailFileName = mm::Str128::Format("%s_%02d", RetargetMotionFileName, AsmWeaponTypeId);
		}
		else
		{
			WeaponTrailFileName = RetargetMotionFileName;
		}

		FilesInfo.SetAssetName(WeaponTrailFileName);
		FilesInfo.AddAssetName("Swt");

		GfAssetPack* WeaponTrailAssetPack = GfAssetManager::CreateAssetPack(FilesInfo);

		WeaponTrailAssetPack->AddResource(GfAssetFileIndex_Npc_WeaponTrail, "%s%s.wiswt", GetPath(), WeaponTrailFileName);
	}

	if (AsmWeaponTypeId)
	{
		mm::Str128 WeaponResourceName;

		if (GfDataEnemy::GetWeaponResourceName(WeaponResourceName, InParams.ArrangeId, AsmWeaponTypeId))
		{
			FilesInfo.SetAssetType(GfAssetType_WeaponMot);
			FilesInfo.AddBackupAssetType(GfAssetType_NpcMot);
			FilesInfo.SetAssetName(WeaponResourceName);

			GfAssetPack* WeaponAssetPack = GfAssetManager::CreateAssetPack(FilesInfo);

			if (not SetupResourceRef(WeaponAssetPack, GfAssetFileIndex_Npc_WeaponMotion, WeaponResourceName))
			{
				WeaponAssetPack->AddResource(GfAssetFileIndex_Npc_WeaponMotion, "%s%s.mot", GetPath(), WeaponResourceName);
			}

			FilesInfo.SetAssetType(GfAssetType_NpcEff);
			FilesInfo.AddBackupAssetType(GfAssetType_NpcMot);
			FilesInfo.SetAssetName(WeaponResourceName);
			FilesInfo.AddAssetName("en");

			GfAssetPack* WeaponEffectAssetPack = GfAssetManager::CreateAssetPack(FilesInfo);

			WeaponEffectAssetPack->AddResource(GfAssetFileIndex_Npc_WeaponEffect, "%s%s.wiefb", GetEffectPath(), WeaponResourceName);
			WeaponEffectAssetPack->AddResource(GfAssetFileIndex_Npc_WeaponEffectAnim, "%s%s.wieab", GetEffectPath(), WeaponResourceName);

			if (Attribute != GfAttribute_None and (not GfObjUseIsEnemyBlade(InParams.Use) or GfDataBlade::IsNeedAttributeResource(BladeId)))
			{
				FilesInfo.AddAssetName(mm::Str32::Format("_%s", GfGameUtil::GetAttributeName(Attribute)));

				GfAssetPack* WeaponEffectAttributeAssetPack = GfAssetManager::CreateAssetPack(FilesInfo);

				WeaponEffectAttributeAssetPack->AddResource(GfAssetFileIndex_Npc_WeaponEffect, "%s%s_%s.wiefb", GetEffectPath(), WeaponResourceName, GfGameUtil::GetAttributeName(Attribute));
			}

			if (GfObjUseIsEnemyBlade(InParams.Use))
			{
				FilesInfo.AddAssetName("Db");

				GfAssetPack* DeathblowAssetPack = GfAssetManager::CreateAssetPack(FilesInfo);

				DeathblowAssetPack->AddResource(GfDataDriver::GetDeathBlowEffectAnimFileIndex(0, 0), "%s%s_deathblow_00.wieab", GetEffectPath(), WeaponResourceName);

				if (Attribute)
				{
					DeathblowAssetPack->AddResource(GfDataDriver::GetDeathBlowEffectFileIndex(0, 0), "%s%s_deathblow_00_%s.wiefb", GetEffectPath(), WeaponResourceName, GfGameUtil::GetAttributeName(Attribute));
				}
				else
				{
					DeathblowAssetPack->AddResource(GfDataDriver::GetDeathBlowEffectFileIndex(0, 0), "%s%s_deathblow_00.wiefb", GetEffectPath(), WeaponResourceName);
				}
			}
		}
	}

	if (const char* SoundFileName = GetSoundFileName())
	{
		FilesInfo.SetAssetType(GfAssetType_Sound);
		FilesInfo.AddBackupAssetType(GfAssetType_Temp);
		FilesInfo.SetAssetName(SoundFileName);

		GfAssetPack* SoundAssetPack = GfAssetManager::CreateAssetPack(FilesInfo);

		if (not SetupResourceRef(SoundAssetPack, GfAssetFileIndex_Npc_Sound, SoundFileName))
		{
			SoundAssetPack->AddSoundResource(GfAssetFileIndex_Npc_Sound, "%s%s.xsp", GetSoundPath(), SoundFileName);

			if (mm::String::Contains(SoundFileName, "dlc_se_btl_bl_"))
			{
				FilesInfo.SetAssetName(SoundFileName);
				FilesInfo.AddAssetName("WPN");

				GfAssetPack* DriverSoundAssetPack = GfAssetManager::CreateAssetPack(FilesInfo);

				DriverSoundAssetPack->AddSoundResource(GfAssetFileIndex_Npc_Sound, "%sdlc_se_btl_dr_w%s.xsp", GetSoundPath(), SoundFileName + mm::String::Length("dlc_se_btl_bl_"));
			}
		}
	}

	RequestFootstepSePack(AssetHandle, GetFootstepType(), GfAssetFileIndex_Npc_Sound_Foot1, GfAssetFileIndex_Npc_Sound_Foot2);
}

uint32 GfAssetSetupEnemy::GetAddMotionFileIndex()
{
	return GfAssetFileIndex_Npc_Motion_Add;
}

GfAssetType GfAssetSetupEnemy::GetMotionAssetType() const
{
	return GfAssetType_NpcMot;
}

GfAssetType GfAssetSetupEnemy::GetArchiveAssetType() const
{
	return GfAssetType_NpcArc;
}

GfAttribute GfAssetSetupEnemy::GetAttribute(uint32 InArrangeId, uint32 InBladeId)
{
	if (GfAttribute Attribute = (GfAttribute)CHR_EnArrange_BladeAtr(InArrangeId))
	{
		return Attribute;
	}

	if (mm::String::StartsWith(GetModelFileName(GetAssetType()), "bl/bl2") or CHR_EnArrange_DriverLev(InArrangeId))
	{
		if (GfAttribute Attribute = GfDataBlade::GetAttribute(InBladeId))
		{
			return Attribute;
		}
	}

	if (GfDataHana::IsValid(InBladeId))
	{
		if (GfAttribute Attribute = GfDataBlade::GetAttribute(InBladeId))
		{
			return Attribute;
		}

		switch (InBladeId)
		{
			case GfBladeId_HanaJS:
				return GfAttribute_Volt;
			case GfBladeId_HanaJK:
				return GfAttribute_Fire;
			case GfBladeId_HanaJD:
				return GfAttribute_Volt;
		}
	}

	return GfAttribute_None;
}

const char* GfAssetSetupEnemy::GetSoundFileName() const
{
	const char* FileName = GfDataEnemy::GetSoundResourceName(ObjId);

	if (mm::String::IsNullOrEmpty(FileName))
	{
		return nullptr;
	}

	return FileName;
}

GfFootstepType GfAssetSetupEnemy::GetFootstepType() const
{
	return GfDataEnemy::GetFootstepType(ObjId);
}

const char* GfAssetSetupEnemy::ReplaceEnemyModel(const char* InModelFileName, bool bInEventCutscene)
{
	for (uint32 i = GfDriverId_Rex; i <= GfDriverId_Melef; ++i)
	{
		if (GfDataDriver::IsAttachedParty(i) and mm::String::Equals(InModelFileName, CHR_Dr_Model(i)))
		{
			return GfGameUtil::GetDriverModel(i, false, bInEventCutscene);
		}
	}

	for (uint32 IterBladeId : CHR_Bl)
	{
		if (GfDataBlade::IsAttachedParty(IterBladeId) and mm::String::Equals(InModelFileName, CHR_Bl_Model(IterBladeId)))
		{
			return GfGameUtil::GetBladeModel(IterBladeId, false);
		}
	}

	return InModelFileName;
}
