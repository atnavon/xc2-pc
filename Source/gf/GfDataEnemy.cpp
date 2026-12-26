#include "GfDataEnemy.h"

#include "GfBdat_BTL_Enhance.h"
#include "GfBdat_CHR_EnArrange.h"
#include "GfBdat_CHR_EnParam.h"
#include "GfBdat_CHR_EnParamTable.h"
#include "GfBdat_MSG_fld_enemyname.h"
#include "GfBdat_RSC_En.h"
#include "GfBdat_RSC_EnGenus.h"
#include "GfDataBlade.h"
#include "GfDataDriver.h"
#include "GfDataFlags.h"
#include "GfDataManager.h"
#include "GfDataObjAcc.h"
#include "GfDataUtil.h"
#include "GfSaveData.h"

#include "bdat/Sheet.h"

#include "ui/Str.h"

void GfDataEnemy::SetupEnemyData(GfEnemyData& InEnemyData, uint32 InArrangeId, uint32 InLevel)
{
	InEnemyData.ArrangeId = InArrangeId;
	InEnemyData.ParamId = CHR_EnArrange_ParamID(InArrangeId);
	InEnemyData.BladeId = CHR_EnArrange_BladeID(InArrangeId);
	InEnemyData.NameId = CHR_EnArrange_Name(InArrangeId);
	InEnemyData.BaseLevel = CHR_EnArrange_Lv(InArrangeId);
	InEnemyData.ExpRev = CHR_EnArrange_ExpRev(InArrangeId);
	InEnemyData.GoldRev = CHR_EnArrange_GoldRev(InArrangeId);
	InEnemyData.DropTableId = CHR_EnArrange_DropTableID(InArrangeId);
	InEnemyData.QuestDropTableId = CHR_EnArrange_DropTableID2(InArrangeId);
	InEnemyData.CrystalDropTableId = CHR_EnArrange_DropTableID3(InArrangeId);
	InEnemyData.PreciousId = CHR_EnArrange_PreciousID(InArrangeId);
	InEnemyData.Scale = CHR_EnArrange_Scale(InArrangeId);
	InEnemyData.Size = (GfCharSize)CHR_EnArrange_ChrSize(InArrangeId);

	mm::Flag::Set(InEnemyData.Flags, GfEnemyDataFlag_Named, CHR_EnArrange_Named(InArrangeId));
	mm::Flag::Set(InEnemyData.Flags, GfEnemyDataFlag_Boss, CHR_EnArrange_mBoss(InArrangeId));
	mm::Flag::Set(InEnemyData.Flags, GfEnemyDataFlag_GenusLink, CHR_EnArrange_LinkType(InArrangeId));

	InEnemyData.LinkRadius = CHR_EnArrange_LinkRadius(InArrangeId);
	InEnemyData.Detects = CHR_EnArrange_Detects(InArrangeId);
	InEnemyData.SearchRange = CHR_EnArrange_SearchRange(InArrangeId);
	InEnemyData.SearchAngle = CHR_EnArrange_SearchAngle(InArrangeId);
	InEnemyData.SearchRadius = CHR_EnArrange_SearchRadius(InArrangeId);
	InEnemyData.BattleArea = CHR_EnArrange_BatArea(InArrangeId);
	InEnemyData.AiGroup = CHR_EnArrange_AiGroup(InArrangeId);
	InEnemyData.AiGroupCount = CHR_EnArrange_AiGroupNum(InArrangeId);
	InEnemyData.BookId = CHR_EnArrange_BookID(InArrangeId);
	InEnemyData.EnhanceIds[0] = CHR_EnArrange_EnhanceID1(InArrangeId);
	InEnemyData.EnhanceIds[1] = CHR_EnArrange_EnhanceID2(InArrangeId);
	InEnemyData.EnhanceIds[2] = CHR_EnArrange_EnhanceID3(InArrangeId);

	InEnemyData.ParamRevId = CHR_EnArrange_ParamRev(InArrangeId);
	InEnemyData.DebuffResistanceRev = CHR_EnArrange_RstDebuffRev(InArrangeId);
	InEnemyData.HealPotTypeRev = CHR_EnArrange_HealPotTypeRev(InArrangeId);
	InEnemyData.SummonId = CHR_EnArrange_SummonID(InArrangeId);
	InEnemyData.BgmId = CHR_EnArrange_BGMID(InArrangeId);
	InEnemyData.EnvSeId = CHR_EnArrange_SeEnvID(InArrangeId);
	InEnemyData.ZoneId = CHR_EnArrange_ZoneID(InArrangeId);
	InEnemyData.BladeAttribute = CHR_EnArrange_BladeAtr(InArrangeId);
	InEnemyData.ExtraPartDispBitmap = CHR_EnArrange_ExtraParts(InArrangeId);

	InEnemyData.ResourceId = CHR_EnParam_ResourceID(InEnemyData.ParamId);
	InEnemyData.WalkSpeed = CHR_EnParam_WalkSpeed(InEnemyData.ParamId);
	InEnemyData.RunSpeed = CHR_EnParam_RunSpeed(InEnemyData.ParamId);
	InEnemyData.BattleSpeed = CHR_EnParam_BtlSpeed(InEnemyData.ParamId);
	InEnemyData.HpDefault = CHR_EnParam_HpDefault(InEnemyData.ParamId);
	InEnemyData.HpLimit = CHR_EnParam_HpLimit(InEnemyData.ParamId);
	InEnemyData.ScoutStarHp = CHR_EnParam_ScoutStartHp(InEnemyData.ParamId);
	InEnemyData.ScoutEndHp = CHR_EnParam_ScoutEndHp(InEnemyData.ParamId);
	InEnemyData.HpMaxRev = CHR_EnParam_HpMaxRev(InEnemyData.ParamId);
	InEnemyData.StrengthRev = CHR_EnParam_StrengthRev(InEnemyData.ParamId);
	InEnemyData.EtherRev = CHR_EnParam_PowEtherRev(InEnemyData.ParamId);
	InEnemyData.DexterityRev = CHR_EnParam_DexRev(InEnemyData.ParamId);
	InEnemyData.AgilityRev = CHR_EnParam_AgilityRev(InEnemyData.ParamId);
	InEnemyData.LuckRev = CHR_EnParam_LuckRev(InEnemyData.ParamId);
	InEnemyData.PhysicalArmor = CHR_EnParam_Parmor(InEnemyData.ParamId);
	InEnemyData.EtherArmor = CHR_EnParam_Earmor(InEnemyData.ParamId);
	InEnemyData.PhysicalResistance = CHR_EnParam_RstPower(InEnemyData.ParamId);
	InEnemyData.EtherResistance = CHR_EnParam_RstEther(InEnemyData.ParamId);
	InEnemyData.Attribute = CHR_EnParam_Atr(InEnemyData.ParamId);
	InEnemyData.CriticalRate = CHR_EnParam_CriticalRate(InEnemyData.ParamId);
	InEnemyData.GuardRate = CHR_EnParam_GuardRate(InEnemyData.ParamId);

	mm::Flag::Set(InEnemyData.Flags, GfEnemyDataFlag_FieldDamage, CHR_EnParam_FldDmgType(InEnemyData.ParamId));

	InEnemyData.HealPotionDropId = CHR_EnParam_HealPotDrop(InEnemyData.ParamId);
	InEnemyData.GenusId = RSC_En_TypeGenus(InEnemyData.ResourceId);
	InEnemyData.ActType = (GfEnemyActType)RSC_En_ActType(InEnemyData.ResourceId);

	mm::Flag::Set(InEnemyData.Flags, GfEnemyDataFlag_NoCameraFade, RSC_En_NoCamera(InEnemyData.ResourceId));
	mm::Flag::Set(InEnemyData.Flags, GfEnemyDataFlag_WeaponDrawDisp, RSC_En_WeaponDrawDisp(InEnemyData.ResourceId));

	for (uint32 i = 0; i < RSC_En_WeaponNum_COUNT; ++i)
	{
		InEnemyData.WeaponItemIds[i] = RSC_En_WeaponNum(InEnemyData.ResourceId, i);
	}

	bool bOpenAutoDoor = false;

	if (InEnemyData.GenusId)
	{
		bOpenAutoDoor = RSC_EnGenus_gimmicktype(InEnemyData.GenusId);
	}

	mm::Flag::Set(InEnemyData.Flags, GfEnemyDataFlag_OpenAutoDoor, bOpenAutoDoor);

	if (uint32 LevelDriverId = CHR_EnArrange_DriverLev(InArrangeId))
	{
		InLevel = GfDataDriver::GetLevel(LevelDriverId);
	}

	if (uint32 LevelRand = CHR_EnArrange_LvRand(InArrangeId))
	{
		InLevel = mm::Math::Min(InLevel + mm::ThreadRand::Int(LevelRand), GF_ENEMY_LEVEL_MAX);
	}

	SetupGameParamForLevel(InEnemyData, InLevel);
}

void GfDataEnemy::SetupGameParamForLevel(GfEnemyData& InEnemyData, uint32 InLevel)
{
	uint32 HpMax = CHR_EnParamTable_HpMaxBase(InLevel);
	uint32 Strength = CHR_EnParamTable_StrengthBase(InLevel);
	uint32 Ether = CHR_EnParamTable_PowEtherBase(InLevel);
	uint32 Dexterity = CHR_EnParamTable_DexBase(InLevel);
	uint32 Agility = CHR_EnParamTable_AgilityBase(InLevel);
	uint32 Luck = CHR_EnParamTable_LuckBase(InLevel);

	InEnemyData.Level = InLevel;
	InEnemyData.HpMax = mm::Math::Trunc(HpMax * (InEnemyData.HpMaxRev / 1000.0f));
	InEnemyData.Strength = mm::Math::Trunc(Strength * (InEnemyData.StrengthRev / 1000.0f));
	InEnemyData.Ether = mm::Math::Trunc(Ether * (InEnemyData.EtherRev / 1000.0f));
	InEnemyData.Dexterity = mm::Math::Trunc(Dexterity * (InEnemyData.DexterityRev / 1000.0f));
	InEnemyData.Agility = mm::Math::Trunc(Agility * (InEnemyData.AgilityRev / 1000.0f));
	InEnemyData.Luck = mm::Math::Trunc(Luck * (InEnemyData.LuckRev / 1000.0f));
}

uint32 GfDataEnemy::GetResourceIdByArrangeId(uint32 InArrangeId)
{
	uint32 ParamId = CHR_EnArrange_ParamID(InArrangeId);

	if (not ParamId)
	{
		return 0;
	}

	return CHR_EnParam_ResourceID(ParamId);
}

uint32 GfDataEnemy::GetBladeId(uint32 InArrangeId)
{
	if (not InArrangeId)
	{
		return 0;
	}

	return CHR_EnArrange_BladeID(InArrangeId);
}

uint32 GfDataEnemy::GetEquipBladeId(uint32 InArrangeId)
{
	uint32 BladeArrangeId = CHR_EnArrange_EnemyBladeID(InArrangeId);

	if (not CHR_EnArrange->IsValidRowId(BladeArrangeId))
	{
		return 0;
	}

	return CHR_EnArrange_BladeID(BladeArrangeId);
}

uint32 GfDataEnemy::GetWeaponTypeId(uint32 InArrangeId)
{
	if (not InArrangeId)
	{
		return 0;
	}

	uint32 BladeId = GetEquipBladeId(InArrangeId);

	return GfDataBlade::GetWeaponTypeId(BladeId);
}

bool GfDataEnemy::GetEnhance(mm::InlineVector<uint16, 64>& OutEnhanceIds, uint32 InArrangeId)
{
	for (uint32 i = 0; i < CHR_EnArrange_EnhanceID_COUNT; ++i)
	{
		if (uint32 EnhanceId = CHR_EnArrange_EnhanceID(InArrangeId, i))
		{
			OutEnhanceIds.Add(EnhanceId);
		}
	}

	if (uint32 BladeId = GetEquipBladeId(InArrangeId))
	{
		GfDataBlade::GetEnhance(OutEnhanceIds, BladeId, true);
	}

	return not OutEnhanceIds.IsEmpty();
}

float GfDataEnemy::GetEnhanceValue(uint32 InArrangeId, float InBaseValue, uint32 InMulEffectId, uint32 InAddEffectId)
{
	mm::InlineVector<uint16, 64> EnhanceIds;

	GetEnhance(EnhanceIds, InArrangeId);

	float Value = InBaseValue;

	for (uint16 EnhanceId : EnhanceIds)
	{
		if (BTL_Enhance_EnhanceEffect(EnhanceId) == InAddEffectId)
		{
			Value += BTL_Enhance_Param1(EnhanceId);
		}
	}

	float ValueRev = 0.0f;

	for (uint16 EnhanceId : EnhanceIds)
	{
		if (BTL_Enhance_EnhanceEffect(EnhanceId) == InMulEffectId)
		{
			ValueRev += BTL_Enhance_Param1(EnhanceId) / 100.f;
		}
	}

	return Value + (Value * ValueRev);
}

bool GfDataEnemy::GetWeaponResourceName(mm::Str128& OutName, uint32 InArrangeId, uint32 InWeaponTypeId)
{
	GfDataObjAcc EnemyDataAcc(GfObjType_Enemy, InArrangeId);

	if (EnemyDataAcc.IsValid())
	{
		OutName = mm::Str128::Format("%s_%02d", EnemyDataAcc.GetModelResourceName(), InWeaponTypeId);

		return true;
	}

	return false;
}

const char* GfDataEnemy::GetModelResourceName(uint32 InResourceId)
{
	return mm::String::NullIfEmpty(RSC_En_Model(InResourceId));
}

const char* GfDataEnemy::GetMotionResourceName(uint32 InResourceId)
{
	return mm::String::NullIfEmpty(RSC_En_Motion(InResourceId));
}

const char* GfDataEnemy::GetAddMotionResourceName(uint32 InResourceId)
{
	return mm::String::NullIfEmpty(RSC_En_RefMotion(InResourceId));
}

const char* GfDataEnemy::GetSoundResourceName(uint32 InResourceId)
{
	return RSC_En_SePack(InResourceId);
}

const char* GfDataEnemy::GetVoice(uint32 InResourceId)
{
	return RSC_En_Voice(InResourceId);
}

const char* GfDataEnemy::GetLoopEffect(uint32 InResourceId)
{
	if (not InResourceId)
	{
		return nullptr;
	}

	return mm::String::NullIfEmpty(RSC_En_LoopEffect(InResourceId));
}

ui::Str GfDataEnemy::GetName(uint32 InArrangeId)
{
	return ui::Str(fld_enemyname, CHR_EnArrange_Name(InArrangeId));
}

GfRace GfDataEnemy::GetRace(uint32 InResourceId)
{
	return (GfRace)RSC_En_Race(InResourceId);
}

GfFootstepType GfDataEnemy::GetFootstepType(uint32 InResourceId)
{
	return (GfFootstepType)RSC_En_FootStep(InResourceId);
}

uint32 GfDataEnemy::GetDefeatCount(uint32 InArrangeId)
{
	if (InArrangeId < 1500)
	{
		return GfDataFlags::Get(GfFlag16_DefeatedNamedCount, InArrangeId);
	}
	else
	{
		return GfDataManager::GetGameData().NamedEnemyDefeatCount[InArrangeId - 1500];
	}
}

bool GfDataEnemy::IncreaseDefeatCount(uint32 InArrangeId)
{
	if (not InArrangeId)
	{
		return false;
	}

	uint32 Count = GetDefeatCount(InArrangeId);

	if (Count >= UINT16_MAX)
	{
		return false;
	}

	if (InArrangeId < 1500)
	{
		GfDataFlags::Set(GfFlag16_DefeatedNamedCount, InArrangeId, Count + 1);
	}
	else
	{
		GfDataManager::GetGameData().NamedEnemyDefeatCount[InArrangeId - 1500] = Count + 1;
	}

	return true;
}

uint32 GfDataEnemy::GetBookDefeatCount(const GfGameData& InGameData, uint32 InArrangeId)
{
	if (not InArrangeId)
	{
		return 0;
	}

	uint32 BookId = CHR_EnArrange_BookID(InArrangeId);

	if (not BookId)
	{
		return 0;
	}

	return GfDataFlags::Get(InGameData.Flags, GfFlag32_EnemyBookDefeatCount, BookId);
}

bool GfDataEnemy::IsExtraPart(uint32 InResourceId, uint32 InIndex)
{
	return InIndex >= 4 or RSC_En_ExtraParts(InResourceId, InIndex) != 0;
}

bool GfDataEnemy::IsHideExtraPart(uint32 InResourceId, uint32 InIndex)
{
	return RSC_En_ExtraParts(InResourceId, InIndex) == 2;
}

bool GfDataEnemy::IsBoss(uint32 InArrangeId)
{
	return CHR_EnArrange_mBoss(InArrangeId);
}

bool GfDataEnemy::IsNamed(uint32 InArrangeId)
{
	return CHR_EnArrange_Named(InArrangeId);
}

void GfDataEnemy::SetupNamedDefeatCount()
{
	uint32 Count = 0;

	for (uint32 IterArrangeId : CHR_EnArrange)
	{
		if (IsNamed(IterArrangeId) and GetDefeatCount(IterArrangeId) > 0)
		{
			Count++;

			if (Count >= UINT8_MAX)
			{
				break;
			}
		}
	}

	GfDataFlags::Set(GfFlag8_NamedDefeatCount, Count);
}

void GfDataEnemy::IncreaseNamedDefeatCount()
{
	uint32 Count = GfDataFlags::Get(GfFlag8_NamedDefeatCount);

	if (Count < UINT8_MAX)
	{
		GfDataFlags::Set(GfFlag8_NamedDefeatCount, Count + 1);
	}
}

uint32 GfDataEnemy::GetSavedHp(uint32 InArrangeId)
{
	uint32 HpOverType = CHR_EnArrange_HpOver(InArrangeId);

	if (not mm::Math::IsWithin(HpOverType, 4, 6))
	{
		return 0;
	}

	return GfDataManager::GetGameData().EnemySavedHp[HpOverType - 4];
}

void GfDataEnemy::SetSavedHp(uint32 InArrangeId, uint32 InHp)
{
	uint32 HpOverType = CHR_EnArrange_HpOver(InArrangeId);

	if (not mm::Math::IsWithin(HpOverType, 1, 3))
	{
		return;
	}

	GfDataManager::GetGameData().EnemySavedHp[HpOverType - 1] = InHp;
}
