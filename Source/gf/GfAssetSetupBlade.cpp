#include "GfAssetSetupBlade.h"

#include "GfAssetFiles.h"
#include "GfAssetManager.h"
#include "GfAssetPack.h"
#include "GfDataBlade.h"
#include "GfDataDriver.h"
#include "GfDataParty.h"
#include "GfDataWeapon.h"
#include "GfGameUtil.h"
#include "GfObjSetupBlade.h"

GfAssetSetupBlade::GfAssetSetupBlade()
{
}

GfAssetSetupBlade::~GfAssetSetupBlade()
{
}

const char* GfAssetSetupBlade::GetModelFileName(GfAssetType InType)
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

	const char* Path = GfGameUtil::GetBladeModel(ObjId, false);

	if (mm::String::IsNullOrEmpty(Path))
	{
		return nullptr;
	}

	return Path;
}

const char* GfAssetSetupBlade::GetArchiveFileName(GfAssetType InType)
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

	const char* FileName = GfGameUtil::GetBladeModel(ObjId, false);

	if (mm::String::IsNullOrEmpty(FileName))
	{
		return nullptr;
	}

	return FileName;
}

const char* GfAssetSetupBlade::GetRetargetMotionFileName(GfAssetType InType)
{
	if (InType != GetAssetTypeMot())
	{
		return nullptr;
	}

	GfAssetResourceRef* ResourceRef = GetResourceRef(GetMotionFileIndex());

	if (ResourceRef)
	{
		return ResourceRef->Path;
	}

	const char* FileName = GfGameUtil::GetBladeMotion(ObjId, false);

	if (mm::String::IsNullOrEmpty(FileName))
	{
		return nullptr;
	}

	return FileName;
}

const char* GfAssetSetupBlade::GetEffectPointFileName(GfAssetType InType)
{
	return GetModelFileName(InType);
}

const char* GfAssetSetupBlade::GetEffectAnimFileName(GfAssetType InType)
{
	return GfDataBlade::GetEffectResourceName(ObjId);
}

const char* GfAssetSetupBlade::GetEffectFileName(GfAssetType InType)
{
	if (not mm::OneOf(InType, GfAssetType_Temp, GetAssetTypeEfb()))
	{
		return nullptr;
	}

	return GetEffectAnimFileName(InType);
}

const char* GfAssetSetupBlade::GetSoundAnimFileName(GfAssetType InType)
{
	if (InType != GetAssetType())
	{
		return nullptr;
	}

	const char* FileName = GfGameUtil::GetBladeMotion(ObjId, false);

	if (mm::String::IsNullOrEmpty(FileName))
	{
		return nullptr;
	}

	return FileName;
}

uint32 GfAssetSetupBlade::GetModelFileIndex()
{
	return GfAssetFileIndex_Pc_Model;
}

uint32 GfAssetSetupBlade::GetArchiveFileIndex()
{
	return GfAssetFileIndex_Pc_Archive;
}

uint32 GfAssetSetupBlade::GetMotionFileIndex()
{
	return GfAssetFileIndex_Pc_Motion;
}

uint32 GfAssetSetupBlade::GetRetargetMotionFileIndex()
{
	return GfAssetFileIndex_Pc_Motion_Retarget;
}

uint32 GfAssetSetupBlade::GetEffectPointFileIndex()
{
	return GfAssetFileIndex_Pc_EffectPoint;
}

uint32 GfAssetSetupBlade::GetEffectAnimFileIndex()
{
	return GfAssetFileIndex_Pc_EffectAnim;
}

uint32 GfAssetSetupBlade::GetEffectFileIndex()
{
	return GfAssetFileIndex_Pc_Effect;
}

uint32 GfAssetSetupBlade::GetSoundAnimFileIndex()
{
	return GfAssetFileIndex_Pc_SoundAnim;
}

const char* GfAssetSetupBlade::GetPath()
{
	return "/model/";
}

GfAssetType GfAssetSetupBlade::GetAssetType() const
{
	return GfAssetType_Blade;
}

GfAssetType GfAssetSetupBlade::GetAssetTypeMot() const
{
	return GfAssetType_BladeMot;
}

GfAssetType GfAssetSetupBlade::GetAssetTypeEventMot() const
{
	return GfAssetType_Temp;
}

GfAssetType GfAssetSetupBlade::GetAssetTypeEfb() const
{
	return GfAssetType_WeaponEff;
}

void GfAssetSetupBlade::Initialize(GfAssetHandle InAssetHandle, const GfObjParamsBlade& InParams)
{
	SetupParams(InAssetHandle, InParams);

	bUseHood = InParams.bUseHood;

	if (not CheckValidResource())
	{
		return;
	}

	GfAssetFilesInfo FilesInfo;

	FilesInfo.Setup(AssetHandle, ObjParams->Priority);
	FilesInfo.SetAssetType(GetAssetType());

	if (GfObjUseIsEvent(ObjParams->Use) or GfObjUseIsUI(ObjParams->Use))
	{
		FilesInfo.AddBackupAssetType(GfAssetType_Temp);
	}

	FilesInfo.SetAssetName(GetModelFileName(FilesInfo.AssetType));
	FilesInfo.AddAssetPath(GetRetargetMotionFileName(FilesInfo.AssetType));

	GfAssetPack* CoreAssetPack = GfAssetManager::CreateAssetPack(FilesInfo);

	RequestCoreResource(CoreAssetPack, AssetHandle, FilesInfo.AssetType);

	FilesInfo.SetAssetType(GetAssetTypeMot());

	if (GfObjUseIsEvent(ObjParams->Use) or GfObjUseIsUI(ObjParams->Use))
	{
		FilesInfo.AddBackupAssetType(GfAssetType_Temp);
	}

	if (const char* MotionFileName = GetRetargetMotionFileName(FilesInfo.AssetType))
	{
		FilesInfo.SetAssetName(MotionFileName);

		GfAssetPack* MotionAssetPack = GfAssetManager::CreateAssetPack(FilesInfo);

		if (not SetupResourceRef(MotionAssetPack, GetRetargetMotionFileIndex(), MotionFileName))
		{
			GfAssetManager::SetMotionResourceName(AssetHandle, MotionFileName);

			MotionAssetPack->AddResource(GetRetargetMotionFileIndex(), "%s%s.mot", GetPath(), MotionFileName);

			if (const char* AddMotionFileName = GfDataBlade::GetAddMotionResourceName(ObjId))
			{
				if (not mm::String::IsEmpty(AddMotionFileName) and not mm::String::Equals(AddMotionFileName, MotionFileName))
				{
					MotionAssetPack->AddResource(GetMotionFileIndex(), "%s%s.mot", GetPath(), AddMotionFileName);
				}
			}
		}
	}

	FilesInfo.SetAssetType(GetAssetTypeEventMot());
	FilesInfo.AddBackupAssetType(GfAssetType_NpcMot);

	if (const char* EventMotionFileName = GetEventMotionFileName(FilesInfo.AssetType))
	{
		FilesInfo.SetAssetName(EventMotionFileName);
		FilesInfo.AddAssetName("Evt");

		GfAssetPack* EventMotionAssetPack = GfAssetManager::CreateAssetPack(FilesInfo);

		if (not SetupResourceRef(EventMotionAssetPack, GetEventMotionFileIndex(), EventMotionFileName))
		{
			EventMotionAssetPack->AddResource(GetEventMotionFileIndex(), "%s%s.mot", GetEventPath(), EventMotionFileName);

			if (const char* EventAddMotionFileName = GfDataBlade::GetAddMotionResourceName(ObjId))
			{
				if (not mm::String::IsEmpty(EventAddMotionFileName) and not mm::String::Equals(EventAddMotionFileName, EventMotionFileName))
				{
					EventMotionAssetPack->AddResource(GfAssetFileIndex_Pc_Motion_Add_Event, "%s%s.mot", GetEventPath(), EventAddMotionFileName);
				}
			}
		}
	}

	FilesInfo.SetAssetType(GetAssetTypeMot());

	if (GfObjUseIsEvent(ObjParams->Use) or GfObjUseIsUI(ObjParams->Use))
	{
		FilesInfo.AddBackupAssetType(GfAssetType_Temp);
	}

	if (const char* UIMotionFileName = GetUIMotionFileName(FilesInfo.AssetType))
	{
		FilesInfo.SetAssetName(UIMotionFileName);
		FilesInfo.AddAssetName(GetAssetCategoryName());

		GfAssetPack* UIMotionAssetPack = GfAssetManager::CreateAssetPack(FilesInfo);

		if (not SetupResourceRef(UIMotionAssetPack, GetUIMotionFileIndex(), UIMotionFileName))
		{
			UIMotionAssetPack->AddResource(GetUIMotionFileIndex(), "%s%s.mot", GetEventPath(), UIMotionFileName);
		}
	}

	FilesInfo.SetAssetType(GetAssetTypeEfb());

	if (GfObjUseIsEvent(ObjParams->Use) or GfObjUseIsUI(ObjParams->Use))
	{
		FilesInfo.AddBackupAssetType(GfAssetType_NpcEff);
	}

	if (const char* EffectFileName = GetEffectFileName(FilesInfo.AssetType))
	{
		FilesInfo.SetAssetName(EffectFileName);

		GfAssetPack* EffectAssetPack = GfAssetManager::CreateAssetPack(FilesInfo);

		if (not SetupResourceRef(EffectAssetPack, GetEffectFileIndex(), EffectFileName))
		{
			EffectAssetPack->AddResource(GetEffectFileIndex(), "%s%s.wiefb", GetEffectPath(), EffectFileName);
		}
	}

	uint32 AsmWeaponTypId = GfDataWeapon::GetAsmWeaponTypeId(GfDataBlade::GetWeaponTypeId(ObjId));

	FilesInfo.SetAssetType(GfAssetType_NpcArc);

	if (const char* EffectAnimFileName = GetEffectAnimFileName(GetAssetTypeEfb()))
	{
		mm::Str128 WeaponEffectAnimFileName = mm::Str128::Format("%s_%02d", EffectAnimFileName, AsmWeaponTypId);

		FilesInfo.SetAssetName(WeaponEffectAnimFileName);

		GfAssetPack* WeaponEffectAnimAssetPack = GfAssetManager::CreateAssetPack(FilesInfo);

		WeaponEffectAnimAssetPack->AddResource(GfDataDriver::GetWeaponEffectAnimFileIndex(0), "%s%s.wieab", GetEffectPath(), WeaponEffectAnimFileName);
	}

	if (GfDataBlade::IsNeedAttributeResource(ObjId))
	{
		FilesInfo.SetAssetType(GetAssetTypeEfb());

		if (GfObjUseIsEvent(ObjParams->Use) or GfObjUseIsUI(ObjParams->Use))
		{
			FilesInfo.AddBackupAssetType(GfAssetType_NpcEff);
		}

		if (const char* EffectFileName = GetEffectFileName(GetAssetTypeEfb()))
		{
			mm::Str128 WeaponEffectFileName = mm::Str128::Format("%s_%02d", EffectFileName, AsmWeaponTypId);

			WeaponEffectFileName.AppendFormat("_%s", GfGameUtil::GetAttributeName(GfDataBlade::GetAttribute(ObjId)));

			FilesInfo.SetAssetName(WeaponEffectFileName);

			GfAssetPack* WeaponEffectAssetPack = GfAssetManager::CreateAssetPack(FilesInfo);

			WeaponEffectAssetPack->AddResource(GfDataDriver::GetWeaponEffectFileIndex(0), "%s%s.wiefb", GetEffectPath(), WeaponEffectFileName);
		}
	}

	mm::InlineVector<uint32, 3> DeathblowIndices;
	uint32 DriverId = GfDataBlade::GetDriverId(ObjId);
	uint32 PartyIndex = GfDataParty::GetDriverPartyIndex(DriverId);

	if ((DriverId == GfDriverId_Rex and ObjId == GfBladeId_Byakko)
		or (DriverId == GfDriverId_Sieg and ObjId == GfBladeId_Saika)
		or (DriverId == GfDriverId_Melef and ObjId == GfBladeId_Kagutsuchi))
	{
		DeathblowIndices.Add(1);
	}
	else if (mm::OneOf(ObjId, GfBladeId_Suzaku, GfBladeId_Kamui, GfBladeId_Ragou, GfBladeId_Ootsuchi))
	{
		DeathblowIndices.Add(1);
	}
	else if ((DriverId == GfDriverId_Rex and ObjId == GfBladeId_Nia and GfDataParty::IsExistBlade(PartyIndex, GfBladeId_Homura))
		or (DriverId == GfDriverId_Rex and ObjId == GfBladeId_Homura and GfDataParty::IsExistBlade(PartyIndex, GfBladeId_Nia)))
	{
		DeathblowIndices.Add(0);
		DeathblowIndices.Add(1);
		DeathblowIndices.Add(2);
	}
	else
	{
		DeathblowIndices.Add(0);
	}

	for (uint32 i = 0; i < DeathblowIndices.GetSize(); ++i)
	{
		if (const char* EffectAnimFileName = GetEffectAnimFileName(GetAssetTypeEfb()))
		{
			FilesInfo.SetAssetType(GfAssetType_NpcArc);

			if (GfObjUseIsEvent(ObjParams->Use) or GfObjUseIsUI(ObjParams->Use))
			{
				FilesInfo.AddBackupAssetType(GfAssetType_NpcEff);
			}

			mm::Str128 DeathblowEffectAnimFileName = mm::Str128::Format("%s_%02d_deathblow_%02d", EffectAnimFileName, AsmWeaponTypId, DeathblowIndices[i]);

			FilesInfo.SetAssetName(DeathblowEffectAnimFileName);

			GfAssetPack* DeathblowEffectAnimAssetPack = GfAssetManager::CreateAssetPack(FilesInfo);

			DeathblowEffectAnimAssetPack->AddResource(GfDataDriver::GetDeathBlowEffectAnimFileIndex(i, NO_INDEX), "%s%s.wieab", GetEffectPath(), DeathblowEffectAnimFileName);
		}

		if (const char* EffectFileName = GetEffectFileName(GetAssetTypeEfb()))
		{
			FilesInfo.SetAssetType(GetAssetTypeEfb());

			if (GfObjUseIsEvent(ObjParams->Use) or GfObjUseIsUI(ObjParams->Use))
			{
				FilesInfo.AddBackupAssetType(GfAssetType_NpcEff);
			}

			mm::Str128 DeathblowEffectFileName = mm::Str128::Format("%s_%02d_deathblow", EffectFileName, AsmWeaponTypId);

			if (GfDataBlade::IsNeedAttributeResource(ObjId))
			{
				DeathblowEffectFileName.AppendFormat("_%s", GfGameUtil::GetAttributeName(GfDataBlade::GetAttribute(ObjId)));
			}

			DeathblowEffectFileName.AppendFormat("_%02d", DeathblowIndices[i]);

			FilesInfo.SetAssetName(DeathblowEffectFileName);

			GfAssetPack* DeathblowEffectAssetPack = GfAssetManager::CreateAssetPack(FilesInfo);

			DeathblowEffectAssetPack->AddResource(GfDataDriver::GetDeathBlowEffectFileIndex(i, NO_INDEX), "%s%s.wiefb", GetEffectPath(), DeathblowEffectFileName);
		}
	}

	FilesInfo.SetAssetType(GfAssetType_WeaponEff);

	if (const char* WeaponTrailBaseFileName = GetWeaponTrailFileName(GetAssetTypeMot()))
	{
		mm::Str128 WeaponTrailFileName = mm::Str128::Format("%s_%02d", WeaponTrailBaseFileName, AsmWeaponTypId);

		FilesInfo.SetAssetName(WeaponTrailFileName);

		GfAssetPack* WeaponTrailAssetPack = GfAssetManager::CreateAssetPack(FilesInfo);

		WeaponTrailAssetPack->AddResource(GetWeaponTrailFileIndex(), "%s%s.wiswt", GetPath(), WeaponTrailFileName);
	}

	FilesInfo.SetAssetType(GfAssetType_Sound);
	FilesInfo.AddBackupAssetType(GfAssetType_Temp);

	if (const char* SoundFileName = GetSoundFileName())
	{
		FilesInfo.SetAssetName(SoundFileName);

		GfAssetPack* SoundAssetPack = GfAssetManager::CreateAssetPack(FilesInfo);

		SoundAssetPack->AddSoundResource(GfAssetFileIndex_Pc_Sound, "%s%s.xsp", GetSoundPath(), SoundFileName);
	}

	RequestFootstepSePack(InAssetHandle, GetFootstepType(), GfAssetFileIndex_Pc_Sound_Foot1, GfAssetFileIndex_Pc_Sound_Foot2);
}

const char* GfAssetSetupBlade::GetWeaponTrailFileName(GfAssetType InType)
{
	return GetRetargetMotionFileName(InType);
}

uint32 GfAssetSetupBlade::GetWeaponTrailFileIndex()
{
	return GfAssetFileIndex_Pc_Weapon_Trail_START;
}

const char* GfAssetSetupBlade::GetSoundFileName() const
{
	const char* FileName = GfDataBlade::GetSoundResourceName(ObjId);

	if (mm::String::IsNullOrEmpty(FileName))
	{
		return nullptr;
	}

	return FileName;
}

GfFootstepType GfAssetSetupBlade::GetFootstepType() const
{
	return GfDataBlade::GetFootstepType(ObjId);
}
