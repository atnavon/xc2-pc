#include "GfDataDriver.h"

#include "GfAssetCommon.h"
#include "GfBdat_BLD_Idea.h"
#include "GfBdat_BTL_Arts_Dr.h"
#include "GfBdat_BTL_Class.h"
#include "GfBdat_BTL_Enhance.h"
#include "GfBdat_BTL_EnhanceEff.h"
#include "GfBdat_BTL_Grow.h"
#include "GfBdat_BTL_SystemBalance.h"
#include "GfBdat_CHR_Dr.h"
#include "GfBdat_CHR_DriverParam.h"
#include "GfBdat_FLD_VoiceTable.h"
#include "GfBdat_ITM_Outfit.h"
#include "GfBdat_ITM_PcEquip.h"
#include "GfBdat_MSG_chr_dr_ms.h"
#include "GfDataBlade.h"
#include "GfDataDriverArts.h"
#include "GfDataDriverSkill.h"
#include "GfDataFlags.h"
#include "GfDataHana.h"
#include "GfDataItem.h"
#include "GfDataManager.h"
#include "GfDataObjAcc.h"
#include "GfDataParty.h"
#include "GfDataUtil.h"
#include "GfEventManager.h"
#include "GfFlags.h"
#include "GfGameManager.h"
#include "GfGameParty.h"
#include "GfGameUtil.h"
#include "GfManager.h"
#include "GfMomoManager.h"
#include "GfObjCommon.h"
#include "GfSaveData.h"

#include "bdat/Sheet.h"

#include "ui/Str.h"

GfDriverData& GfDataDriver::GetDriverData(uint32 InDriverId)
{
	return GfDataManager::GetGameData().Drivers[GetDriverIndex(InDriverId)];
}

GfDriverData& GfDataDriver::GetDriverData(GfGameData& InGameData, uint32 InDriverId)
{
	return InGameData.Drivers[GetDriverIndex(InDriverId)];
}

const GfDriverData& GfDataDriver::GetDriverData(const GfGameData& InGameData, uint32 InDriverId)
{
	return InGameData.Drivers[GetDriverIndex(InDriverId)];
}

GfDriverExData& GfDataDriver::GetDriverExData(uint32 InDriverId)
{
	return GfDataManager::GetGameData().DriversEx[GetDriverIndex(InDriverId)];
}

GfDriverExData& GfDataDriver::GetDriverExData(GfGameData& InGameData, uint32 InDriverId)
{
	return InGameData.DriversEx[GetDriverIndex(InDriverId)];
}

const GfDriverExData& GfDataDriver::GetDriverExData(const GfGameData& InGameData, uint32 InDriverId)
{
	return InGameData.DriversEx[GetDriverIndex(InDriverId)];
}

GfDriverIdeagramData& GfDataDriver::GetIdeagramData(uint32 InDriverId)
{
	return GetDriverData(InDriverId).Ideagram;
}

GfDriverWeaponData& GfDataDriver::GetWeaponData(uint32 InDriverId, uint32 InWeaponTypeId)
{
	if (InWeaponTypeId < 28)
	{
		return GetDriverData(InDriverId).Weapons[InWeaponTypeId];
	}
	else
	{
		return GetDriverExData(InDriverId).Weapons[InWeaponTypeId - 28];
	}
}

GfDriverPouchData& GfDataDriver::GetPouchData(uint32 InDriverId, uint32 InIndex)
{
	return GetDriverData(InDriverId).Pouch[InIndex];
}

void GfDataDriver::SetupDriverData(GfDriverData& InDriverData, uint32 InDriverId)
{
	if (not CHR_Dr->IsValidRowId(InDriverId))
	{
		return;
	}

	InDriverData.Id = InDriverId;
	InDriverData.Level = CHR_Dr_DefLv(InDriverId);
	InDriverData.Exp = 0;
	InDriverData.BattleExp = 0;
	InDriverData.CriticalRate = 5;
	InDriverData.GuardRate = 0;

	for (uint32 i = 0; i < 2; ++i)
	{
		InDriverData.Accessories[i] = GfDriverAccessoryData();
	}

	InDriverData.Ideagram.Ideas[GfIdea_Bravery].Level = CHR_Dr_DefIdeaBlue(InDriverId);
	InDriverData.Ideagram.Ideas[GfIdea_Truth].Level = CHR_Dr_DefIdeaRed(InDriverId);
	InDriverData.Ideagram.Ideas[GfIdea_Compassion].Level = CHR_Dr_DefIdeaWhite(InDriverId);
	InDriverData.Ideagram.Ideas[GfIdea_Justice].Level = CHR_Dr_DefIdeaBlack(InDriverId);

	for (GfDriverIdeaData& IdeaData : InDriverData.Ideagram.Ideas)
	{
		if (IdeaData.Level <= GF_DRIVER_IDEA_LEVEL_MAX)
		{
			IdeaData.Point = BLD_Idea_NeedPoint(IdeaData.Level);
		}
		else
		{
			IdeaData.Point = 0;
		}
	}

	for (uint32 i = 0; i < GF_DRIVER_SKILL_ROUND_MAX; ++i)
	{
		for (uint32 j = 0; j < GF_DRIVER_SKILL_LINE_MAX; ++j)
		{
			InDriverData.Skills[i][j] = GfDriverSkillData();
			InDriverData.Skills[i][j].Index = j;
		}
	}
}

void GfDataDriver::SetupDriverBaseParamByLevel(GfDriverData& InDriverData)
{
	uint32 DriverId = InDriverData.Id;
	uint32 Level = InDriverData.Level - 1;

	InDriverData.BaseHpMax = CHR_Dr_HpMaxLv1(DriverId) + (CHR_Dr_HpMaxLv99(DriverId) - CHR_Dr_HpMaxLv1(DriverId)) * Level / 98;
	InDriverData.BaseStrength = CHR_Dr_StrengthLv1(DriverId) + (CHR_Dr_StrengthLv99(DriverId) - CHR_Dr_StrengthLv1(DriverId)) * Level / 98;
	InDriverData.BaseEther = CHR_Dr_PowEtherLv1(DriverId) + (CHR_Dr_PowEtherLv99(DriverId) - CHR_Dr_PowEtherLv1(DriverId)) * Level / 98;
	InDriverData.BaseDexterity = CHR_Dr_DexLv1(DriverId) + (CHR_Dr_DexLv99(DriverId) - CHR_Dr_DexLv1(DriverId)) * Level / 98;
	InDriverData.BaseAgility = CHR_Dr_AgilityLv1(DriverId) + (CHR_Dr_AgilityLv99(DriverId) - CHR_Dr_AgilityLv1(DriverId)) * Level / 98;
	InDriverData.BaseLuck = CHR_Dr_LuckLv1(DriverId) + (CHR_Dr_LuckLv99(DriverId) - CHR_Dr_LuckLv1(DriverId)) * Level / 98;
}

void GfDataDriver::InitializeSaveData(GfGameData& InGameData)
{
	for (uint32 i = 0; i < GF_DRIVER_MAX; ++i)
	{
		uint32 DriverId = GetDriverId(i);

		if (not DriverId)
		{
			continue;
		}

		GfDriverData DriverData;

		DriverData.Pouch[0].bOpen = true;

		GfDriverExData DriverExData;

		SetupDriverData(DriverData, DriverId);
		GetDriverData(InGameData, DriverId) = DriverData;
		GetDriverExData(InGameData, DriverId) = DriverExData;
	}
}

bool GfDataDriver::IsValidId(uint32 InDriverId)
{
	return mm::Math::IsWithin(InDriverId, 1, 16);
}

uint32 GfDataDriver::GetDriverIndex(uint32 InDriverId)
{
	if (IsValidId(InDriverId))
	{
		return InDriverId - 1;
	}
	else
	{
		MM_UNREACHABLE();
	}

	return 0;
}

uint32 GfDataDriver::GetDriverId(uint32 InIndex)
{
	if (InIndex < 16)
	{
		return InIndex + 1;
	}
	else
	{
		MM_UNREACHABLE();
	}

	return 0;
}

uint32 GfDataDriver::GetDefaultBladeId(uint32 InDriverId, uint32 InBladeSlot)
{
	return CHR_Dr_DefBlade(InDriverId, InBladeSlot);
}

uint32 GfDataDriver::GetDefaultWeaponTypeId(uint32 InDriverId)
{
	return GetDefaultWeaponTypeId(GetDriverData(InDriverId));
}

uint32 GfDataDriver::GetDefaultWeaponTypeId(const GfDriverData& InDriverData)
{
	if (InDriverData.ActiveBladeSlot != NO_INDEX)
	{
		if (uint32 BladeId = InDriverData.BladeIds[InDriverData.ActiveBladeSlot])
		{
			if (uint32 WeaponTypeId = GfDataBlade::GetWeaponTypeId(BladeId))
			{
				return WeaponTypeId;
			}
		}
	}

	for (uint32 i = 0; i < GF_WEAPON_TYPE_MAX; ++i)
	{
		uint32 WeaponTypeId = GfWeaponTypeId_START + i;

		if (IsEnableEquipWeapon(InDriverData, WeaponTypeId) and GfDataBlade::GetBladeByWeaponType(WeaponTypeId, InDriverData.Id))
		{
			return WeaponTypeId;
		}
	}

	return 0;
}

bool GfDataDriver::GetEquipWeaponTypeIds(GfWeaponTypeIdList& OutWeaponTypeIds, uint32 InDriverId)
{
	return GetEquipWeaponTypeIds(OutWeaponTypeIds, GetDriverData(InDriverId));
}

bool GfDataDriver::GetEquipWeaponTypeIds(GfWeaponTypeIdList& OutWeaponTypeIds, const GfDriverData& InDriverData)
{
	for (uint32 i = 0; i < GF_WEAPON_TYPE_MAX; ++i)
	{
		uint32 WeaponTypeId = GfWeaponTypeId_START + i;

		if (IsEnableEquipWeapon(InDriverData, WeaponTypeId))
		{
			OutWeaponTypeIds.Add(WeaponTypeId);
		}
	}

	return not OutWeaponTypeIds.IsEmpty();
}

void GfDataDriver::SetAccessoryItemId(uint32 InDriverId, uint32 InSlot, uint32 InItemId)
{
	SetAccessoryItemId(GetDriverData(InDriverId), InSlot, InItemId);
}

void GfDataDriver::SetAccessoryItemId(GfDriverData& InDriverData, uint32 InSlot, uint32 InItemId)
{
	if (InSlot < mm::CountOf(InDriverData.Accessories))
	{
		InDriverData.Accessories[InSlot].ItemId = InItemId;
	}
	else
	{
		InDriverData.AccessoryExItemId = InItemId;
	}
}

void GfDataDriver::SetAccessoryItemHandle(uint32 InDriverId, uint32 InSlot, GfItemHandle InItemHandle)
{
	SetAccessoryItemHandle(GetDriverData(InDriverId), InSlot, InItemHandle);
}

void GfDataDriver::SetAccessoryItemHandle(GfDriverData& InDriverData, uint32 InSlot, GfItemHandle InItemHandle)
{
	if (InSlot < mm::CountOf(InDriverData.Accessories))
	{
		InDriverData.Accessories[InSlot].ItemHandle = InItemHandle;
	}
	else
	{
		InDriverData.AccessoryExItemHandle = InItemHandle;
	}
}

uint32 GfDataDriver::GetAccessoryItemId(uint32 InDriverId, uint32 InSlot)
{
	return GetAccessoryItemId(GetDriverData(InDriverId), InSlot);
}

uint32 GfDataDriver::GetAccessoryItemId(const GfDriverData& InDriverData, uint32 InSlot)
{
	if (InSlot < mm::CountOf(InDriverData.Accessories))
	{
		return InDriverData.Accessories[InSlot].ItemId;
	}
	else
	{
		return InDriverData.AccessoryExItemId;
	}
}

GfItemHandle GfDataDriver::GetAccessoryItemHandle(uint32 InDriverId, uint32 InSlot)
{
	return GetAccessoryItemHandle(GetDriverData(InDriverId), InSlot);
}

GfItemHandle GfDataDriver::GetAccessoryItemHandle(const GfDriverData& InDriverData, uint32 InSlot)
{
	if (InSlot < mm::CountOf(InDriverData.Accessories))
	{
		return InDriverData.Accessories[InSlot].ItemHandle;
	}
	else
	{
		return InDriverData.AccessoryExItemHandle;
	}
}

void GfDataDriver::SetOutfitItemId(uint32 InDriverId, uint32 InItemId)
{
	GetDriverData(InDriverId).OutfitItemId = InItemId;
}

uint32 GfDataDriver::GetOutfitItemId(uint32 InDriverId)
{
	uint32 ItemId = GetDriverData(InDriverId).OutfitItemId;

	return ITM_Outfit->IsValidRowId(ItemId) ? ItemId : 0;
}

bool GfDataDriver::GetAccessoryEnhance(mm::InlineVector<uint16, 64>& OutEnhanceIds, uint32 InDriverId)
{
	return GetAccessoryEnhance(OutEnhanceIds, GetDriverData(InDriverId));
}

bool GfDataDriver::GetAccessoryEnhance(mm::InlineVector<uint16, 64>& OutEnhanceIds, const GfDriverData& InDriverData)
{
	for (uint32 i = 0; i < GF_DRIVER_ACCESSORY_MAX; ++i)
	{
		if (uint32 AccessoryItemId = GfDataDriver::GetAccessoryItemId(InDriverData, i))
		{
			if (uint32 EnhanceId = ITM_PcEquip_Enhance1(AccessoryItemId))
			{
				OutEnhanceIds.Add(EnhanceId);
			}
		}
	}

	return not OutEnhanceIds.IsEmpty();
}

bool GfDataDriver::GetSkillEnhance(mm::InlineVector<uint16, 64>& OutEnhanceIds, uint32 InDriverId)
{
	return GetSkillEnhance(OutEnhanceIds, GetDriverData(InDriverId));
}

bool GfDataDriver::GetSkillEnhance(mm::InlineVector<uint16, 64>& OutEnhanceIds, const GfDriverData& InDriverData)
{
	for (uint32 i = 0; i < GF_DRIVER_SKILL_LINE_MAX; ++i)
	{
		for (uint32 j = 0; j < GF_DRIVER_SKILL_LEVEL_MAX; ++j)
		{
			for (uint32 k = 0; k < GF_DRIVER_SKILL_ROUND_MAX; ++k)
			{
				if (uint32 SkillId = GetKizunaRingSkillId(InDriverData, i, j + 1, k))
				{
					if (uint32 EnhanceId = GfDataDriverSkill::GetEnhance(SkillId))
					{
						OutEnhanceIds.Add(EnhanceId);
					}
				}
			}
		}
	}

	return not OutEnhanceIds.IsEmpty();
}

bool GfDataDriver::GetEnhance(mm::InlineVector<uint16, 64>& OutEnhanceIds, uint32 InDriverId)
{
	return GetEnhance(OutEnhanceIds, GetDriverData(InDriverId));
}

static void FilterEnhanceCondition(mm::InlineVector<uint16, 64>& OutEnhanceIds, bool bInActiveBlade)
{
	if (bInActiveBlade)
	{
		return;
	}

	for (auto Iter = OutEnhanceIds.Iter(); Iter; ++Iter)
	{
		uint32 EnhanceId = *Iter;
		uint32 EffectId = BTL_Enhance_EnhanceEffect(EnhanceId);

		if (BTL_EnhanceEff_Condition(EffectId))
		{
			Iter.RemoveCurrent();
		}
	}
}

bool GfDataDriver::GetEnhance(mm::InlineVector<uint16, 64>& OutEnhanceIds, const GfDriverData& InDriverData)
{
	GetAccessoryEnhance(OutEnhanceIds, InDriverData);

	uint32 BladeSlotCount = GetBladeSlotCount(InDriverData);

	for (uint32 i = 0; i < BladeSlotCount; ++i)
	{
		if (uint32 BladeId = GfMomoManager::GetCurrentBladeId(InDriverData.BladeIds[i]))
		{
			if (uint32 OtherBladeId = GfMomoManager::GetOtherBladeId(BladeId))
			{
				mm::InlineVector<uint16, 64> OtherOrbEnhanceIds;

				GfDataBlade::GetOrbEnhance(OtherOrbEnhanceIds, OtherBladeId);

				FilterEnhanceCondition(OtherOrbEnhanceIds, false);

				for (uint16 EnhanceId : OtherOrbEnhanceIds)
				{
					OutEnhanceIds.Add(EnhanceId);
				}
			}

			mm::InlineVector<uint16, 64> OrbEnhanceIds;

			GfDataBlade::GetOrbEnhance(OrbEnhanceIds, BladeId);

			FilterEnhanceCondition(OrbEnhanceIds, i == InDriverData.ActiveBladeSlot);

			for (uint16 EnhanceId : OrbEnhanceIds)
			{
				OutEnhanceIds.Add(EnhanceId);
			}
		}
	}

	for (uint32 i = 0; i < BladeSlotCount; ++i)
	{
		if (uint32 BladeId = GfMomoManager::GetCurrentBladeId(InDriverData.BladeIds[i]))
		{
			if (uint32 OtherBladeId = GfMomoManager::GetOtherBladeId(BladeId))
			{
				mm::InlineVector<uint16, 64> OtherWeaponEnhanceIds;

				GfDataBlade::GetWeaponEnhance(OtherWeaponEnhanceIds, OtherBladeId);

				FilterEnhanceCondition(OtherWeaponEnhanceIds, false);

				for (uint16 EnhanceId : OtherWeaponEnhanceIds)
				{
					OutEnhanceIds.Add(EnhanceId);
				}
			}

			mm::InlineVector<uint16, 64> WeaponEnhanceIds;

			GfDataBlade::GetWeaponEnhance(WeaponEnhanceIds, BladeId);

			FilterEnhanceCondition(WeaponEnhanceIds, i == InDriverData.ActiveBladeSlot);

			for (uint16 EnhanceId : WeaponEnhanceIds)
			{
				OutEnhanceIds.Add(EnhanceId);
			}
		}
	}

	for (uint32 i = 0; i < BladeSlotCount; ++i)
	{
		if (uint32 BladeId = GfMomoManager::GetCurrentBladeId(InDriverData.BladeIds[i]))
		{
			if (uint32 OtherBladeId = GfMomoManager::GetOtherBladeId(BladeId))
			{
				mm::InlineVector<uint16, 64> OtherSkillEnhanceIds;

				GfDataBlade::GetSkillEnhance(OtherSkillEnhanceIds, OtherBladeId);

				FilterEnhanceCondition(OtherSkillEnhanceIds, false);

				for (uint16 EnhanceId : OtherSkillEnhanceIds)
				{
					OutEnhanceIds.Add(EnhanceId);
				}
			}

			mm::InlineVector<uint16, 64> SkillEnhanceIds;

			GfDataBlade::GetSkillEnhance(SkillEnhanceIds, BladeId);

			FilterEnhanceCondition(SkillEnhanceIds, i == InDriverData.ActiveBladeSlot);

			for (uint16 EnhanceId : SkillEnhanceIds)
			{
				OutEnhanceIds.Add(EnhanceId);
			}
		}
	}

	GetSkillEnhance(OutEnhanceIds, InDriverData);

	return not OutEnhanceIds.IsEmpty();
}

uint32 GfDataDriver::GetEnhanceValue(uint32 InBaseValue, const GfDriverData& InDriverData, uint32 InMulEffectId, uint32 InAddEffectId)
{
	mm::InlineVector<uint16, 64> EnhanceIds;

	GetEnhance(EnhanceIds, InDriverData);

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

	return mm::Math::Trunc(Value + (Value * ValueRev));
}

float GfDataDriver::IntegrateAccessoryEffect(uint32 InDriverId, uint32 InEffectId)
{
	if (not InDriverId)
	{
		return 0.0f;
	}

	float Value = 0.0f;
	mm::InlineVector<uint16, 64> EnhanceIds;

	if (GetAccessoryEnhance(EnhanceIds, InDriverId))
	{
		for (uint16 EnhanceId : EnhanceIds)
		{
			if (BTL_Enhance_EnhanceEffect(EnhanceId) == InEffectId)
			{
				Value += BTL_Enhance_Param1(EnhanceId);
			}
		}
	}

	return Value / 100.0f;
}

float GfDataDriver::IntegrateOrbEffect(uint32 InDriverId, uint32 InBladeSlot, uint32 InEffectId)
{
	if (not InDriverId)
	{
		return 0.0f;
	}

	uint32 BladeId = GetBladeId(InDriverId, InBladeSlot);

	if (not BladeId)
	{
		return 0.0f;
	}

	float Value = 0.0f;
	mm::InlineVector<uint16, 64> EnhanceIds;

	if (not GfDataBlade::GetOrbEnhance(EnhanceIds, BladeId))
	{
		return 0.0f;
	}

	for (uint16 EnhanceId : EnhanceIds)
	{
		if (BTL_Enhance_EnhanceEffect(EnhanceId) == InEffectId)
		{
			Value += BTL_Enhance_Param1(EnhanceId);
		}
	}

	return Value / 100.0f;
}

uint32 GfDataDriver::GetBladeSlot(uint32 InDriverId, uint32 InBladeId)
{
	return GetBladeSlot(GetDriverData(InDriverId), InBladeId);
}

uint32 GfDataDriver::GetBladeSlot(const GfDriverData& InDriverData, uint32 InBladeId)
{
	uint32 BladeSlotCount = GetBladeSlotCount(InDriverData);

	for (uint32 i = 0; i < BladeSlotCount; ++i)
	{
		if (InDriverData.BladeIds[i] == InBladeId)
		{
			return i;
		}
	}

	return NO_INDEX;
}

uint32 GfDataDriver::GetActiveBladeSlot(uint32 InDriverId)
{
	if (not InDriverId)
	{
		return NO_INDEX;
	}

	return GetActiveBladeSlot(GetDriverData(InDriverId));
}

uint32 GfDataDriver::GetActiveBladeSlot(const GfDriverData& InDriverData)
{
	return InDriverData.ActiveBladeSlot;
}

bool GfDataDriver::IsEmptyBladeSlot(uint32 InDriverId, uint32 InBladeId, uint32 InBladeSlot)
{
	if (not InDriverId)
	{
		return false;
	}

	InBladeSlot = GetRuleBladeSlot(InDriverId, InBladeId, InBladeSlot);

	if (InBladeSlot == NO_INDEX)
	{
		for (uint32 i = 0; i < GF_DRIVER_BLADE_SLOT_MAX; ++i)
		{
			if (not GetBladeId(InDriverId, i))
			{
				return true;
			}
		}

		return false;
	}
	else
	{
		return not GetBladeId(InDriverId, InBladeSlot);
	}
}

bool GfDataDriver::SetActiveBladeSlot(uint32 InDriverId, uint32 InBladeSlot, bool bInActive)
{
	if (not InDriverId)
	{
		return false;
	}

	return SetActiveBladeSlot(GetDriverData(InDriverId), InBladeSlot, bInActive);
}

bool GfDataDriver::SetActiveBladeSlot(GfDriverData& InDriverData, uint32 InBladeSlot, bool bInActive)
{
	if (InBladeSlot == NO_INDEX)
	{
		return false;
	}

	if (bInActive)
	{
		if (InDriverData.Id != GfDataBlade::GetDriverId(InDriverData.BladeIds[InBladeSlot]))
		{
			InDriverData.BladeIds[InBladeSlot] = 0;

			return false;
		}

		InDriverData.ActiveBladeSlot = InBladeSlot;
	}
	else
	{
		if (InDriverData.ActiveBladeSlot == InBladeSlot)
		{
			InDriverData.ActiveBladeSlot = NO_INDEX;
		}
	}

	return true;
}

static void FixupActiveSlotHomuraHikari(GfDriverData& InDriverData)
{
	uint32 ActiveBladeId = GfDataDriver::GetBladeId(InDriverData, NO_INDEX);

	if (ActiveBladeId == GfBladeId_Homura)
	{
		if (GfDataBlade::IsHikariCurrent())
		{
			uint32 BladeSlotCount = GfDataDriver::GetBladeSlotCount(InDriverData);

			for (uint32 i = 0; i < BladeSlotCount; ++i)
			{
				if (InDriverData.BladeIds[i] == GfBladeId_Hikari)
				{
					InDriverData.ActiveBladeSlot = i;

					return;
				}
			}

			GfDataBlade::SetHikariCurrent(false);
		}
	}
	else if (ActiveBladeId == GfBladeId_Hikari)
	{
		if (not GfDataBlade::IsHikariCurrent())
		{
			uint32 BladeSlotCount = GfDataDriver::GetBladeSlotCount(InDriverData);

			for (uint32 i = 0; i < BladeSlotCount; ++i)
			{
				if (InDriverData.BladeIds[i] == GfBladeId_Homura)
				{
					InDriverData.ActiveBladeSlot = i;

					return;
				}
			}

			GfDataBlade::SetHikariCurrent(true);
		}
	}
}

bool GfDataDriver::SetBlade(uint32 InDriverId, uint32 InBladeId, uint32 InBladeSlot)
{
	if (not IsActivateUnuse(InDriverId) and GfDataBlade::IsActivateUnuse(InBladeId))
	{
		return false;
	}

	GfActivateType PrevActivateType = GfDataBlade::GetActivateType(InBladeId);
	GfDriverData& DriverData = GetDriverData(InDriverId);

	InBladeSlot = GetRuleBladeSlot(InDriverId, InBladeId, InBladeSlot);

	int32 CurBladeSlot = GetBladeSlot(DriverData, InBladeId);

	if (CurBladeSlot != NO_INDEX)
	{
		InBladeSlot = CurBladeSlot;
	}

	if (InBladeSlot == NO_INDEX)
	{
		for (uint32 i = 0; i < GF_DRIVER_BLADE_SLOT_MAX; ++i)
		{
			if (not DriverData.BladeIds[i])
			{
				InBladeSlot = i;

				break;
			}
		}
	}

	MM_ASSERT(InBladeSlot != NO_INDEX);

	bool bChanged = DriverData.BladeIds[InBladeSlot] != InBladeId;

	if (bChanged)
	{
		DriverData.BladeIds[InBladeSlot] = InBladeId;

		GfDataBlade::SetDriverId(InBladeId, InDriverId);

		if (GfDataBlade::IsFreeEngage(InBladeId))
		{
			GfDataBlade::SetCreatorDriverId(InBladeId, 0);
		}

		if (DriverData.ActiveBladeSlot == NO_INDEX)
		{
			DriverData.ActiveBladeSlot = InBladeSlot;

			FixupActiveSlotHomuraHikari(DriverData);
		}
	}

	ReleaseWeapon(InDriverId, InBladeId);

	if (bChanged)
	{
		GfEventManager::CallBladeActivate(InBladeId, PrevActivateType, GfActivateType_Party);
	}

	return bChanged;
}

bool GfDataDriver::UnsetBlade(uint32 InBladeId)
{
	uint32 DriverId = GfDataBlade::GetDriverId(InBladeId);

	if (not DriverId)
	{
		return false;
	}

	GfActivateType PrevActivateType = GfDataBlade::GetActivateType(InBladeId);
	GfDriverData& DriverData = GetDriverData(DriverId);
	uint32 BladeSlot = GetBladeSlot(DriverData, InBladeId);

	if (BladeSlot == NO_INDEX)
	{
		return true;
	}

	DriverData.BladeIds[BladeSlot] = 0;

	GfDataBlade::SetDriverId(InBladeId, 0);

	if (DriverId == GfDriverId_Rex)
	{
		GfDataBlade::SetEnableEngageRex(InBladeId, false);
	}

	if (GfDataBlade::IsFreeEngage(InBladeId))
	{
		GfDataBlade::SetCreatorDriverId(InBladeId, 0);
	}

	if (BladeSlot == DriverData.ActiveBladeSlot)
	{
		uint32 BladeSlotCount = GetBladeSlotCount(DriverData);
		bool bActiveSlotChanged = false;
		bool bAnyRemoved = false;

		if (InBladeId == GfBladeId_Homura)
		{
			for (uint32 i = 0; i < BladeSlotCount; ++i)
			{
				if (DriverData.BladeIds[i] == GfBladeId_Hikari)
				{
					DriverData.ActiveBladeSlot = GF_DRIVER_BLADE_SLOT_HIKARI;

					bActiveSlotChanged = true;

					break;
				}
			}
		}
		else if (InBladeId == GfBladeId_Hikari)
		{
			for (uint32 i = 0; i < BladeSlotCount; ++i)
			{
				if (DriverData.BladeIds[i] == GfBladeId_Homura)
				{
					DriverData.ActiveBladeSlot = i;

					bActiveSlotChanged = true;

					break;
				}
			}
		}

		if (not bActiveSlotChanged)
		{
			for (uint32 i = 0; i < BladeSlotCount; ++i)
			{
				if (DriverData.BladeIds[i])
				{
					if (SetActiveBladeSlot(DriverData, i, true))
					{
						bActiveSlotChanged = true;

						break;
					}
					else
					{
						bAnyRemoved = true;
					}
				}
			}
		}

		if (bActiveSlotChanged)
		{
			FixupActiveSlotHomuraHikari(DriverData);
		}
		else if (not bAnyRemoved)
		{
			DriverData.ActiveBladeSlot = NO_INDEX;
		}
	}

	GfActivateType NewActivateType = GfDataBlade::GetActivateType(InBladeId);

	GfEventManager::CallBladeActivate(InBladeId, PrevActivateType, NewActivateType);

	return true;
}

bool GfDataDriver::LeaveOneCommonBlade(uint32 InDriverId)
{
	for (uint32 i = GF_DRIVER_BLADE_SLOT_MAX; i--; )
	{
		uint32 BladeId = GetBladeId(InDriverId, i);

		if (not BladeId)
		{
			return true;
		}

		if (GfDataBlade::IsCommonBlade(BladeId))
		{
			UnsetBlade(BladeId);

			return true;
		}
	}

	return false;
}

bool GfDataDriver::LeaveOneRareBlade(uint32 InDriverId)
{
	for (uint32 i = GF_DRIVER_BLADE_SLOT_MAX; i--; )
	{
		uint32 BladeId = GetBladeId(InDriverId, i);

		if (not BladeId)
		{
			return true;
		}

		if (GfDataBlade::IsRareBlade(BladeId))
		{
			UnsetBlade(BladeId);

			return true;
		}
	}

	return false;
}

bool GfDataDriver::LeaveOneScenarioBlade(uint32 InDriverId)
{
	for (uint32 i = GF_DRIVER_BLADE_SLOT_MAX; i--; )
	{
		uint32 BladeId = GetBladeId(InDriverId, i);

		if (not BladeId)
		{
			return true;
		}

		if (BladeId != GfBladeId_Homura and GfDataBlade::IsRegularBlade(BladeId))
		{
			UnsetBlade(BladeId);

			return true;
		}
	}

	return false;
}

bool GfDataDriver::IsEnableEquipBlade(uint32 InDriverId, uint32 InBladeId)
{
	if (not InBladeId)
	{
		return false;
	}

	uint32 SetDriverId = GfDataBlade::GetDriverId(InBladeId);

	if (SetDriverId and SetDriverId != InDriverId)
	{
		return false;
	}

	if (InDriverId != GfDriverId_Tora and GfDataHana::IsValid(InBladeId))
	{
		return false;
	}

	uint32 CreatorDriverId = GfDataBlade::GetCreatorDriverId(InBladeId);

	if (not CreatorDriverId)
	{
		return false;
	}

	if (InDriverId == GfDriverId_Rex and GfGameManager::IsRexAwakening())
	{
		return true;
	}

	return InDriverId == CreatorDriverId;
}

static bool EquipDriverBladeFromReserveBladeInternal(uint32 InDriverId, GfBladeIdList& InOutEquippedBladeIds)
{
	GfBladeIdList ReserveBladeIds;

	GfDataBlade::GetListReserve(ReserveBladeIds);

	for (uint32 BladeId : ReserveBladeIds)
	{
		if (InOutEquippedBladeIds.Contains(BladeId))
		{
			continue;
		}

		if (mm::OneOf(BladeId, GfBladeId_Homura, GfBladeId_Hikari, GfBladeId_Pneuma))
		{
			continue;
		}

		if (GfDataBlade::IsDisableMomo(BladeId))
		{
			continue;
		}

		if (not GfDataDriver::IsEnableEquipBlade(InDriverId, BladeId))
		{
			continue;
		}

		GfDataBlade::SetActivateReserve(BladeId);
		GfDataDriver::SetBlade(InDriverId, BladeId, NO_INDEX);

		if (InDriverId == GfDriverId_Rex and GfDataBlade::GetCreatorDriverId(BladeId) != GfDriverId_Rex)
		{
			GfDataBlade::SetEnableEngageRex(BladeId, true);
		}

		InOutEquippedBladeIds.Add(BladeId);

		return true;
	}

	uint32 DefaultBladeId;

	switch (InDriverId)
	{
		case GfDriverId_Nia:
			DefaultBladeId = GfBladeId_Byakko;
			break;
		case GfDriverId_Melef:
			DefaultBladeId = GfBladeId_Kagutsuchi;
			break;
		case GfDriverId_Sieg:
			DefaultBladeId = GfBladeId_Saika;
			break;
		default:
			return false;
	}

	if (GfDataBlade::IsActivateUnuse(DefaultBladeId) or GfDataBlade::IsActivateMercenaryTeam(DefaultBladeId))
	{
		return false;
	}

	uint32 PrevDriverId = GfDataBlade::GetDriverId(DefaultBladeId);

	GfDataDriver::UnsetBlade(DefaultBladeId);
	GfDataDriver::SetBlade(InDriverId, DefaultBladeId, NO_INDEX);

	InOutEquippedBladeIds.Add(DefaultBladeId);

	if (GfDataDriver::GetActiveBladeSlot(PrevDriverId) == NO_INDEX)
	{
		return EquipDriverBladeFromReserveBladeInternal(PrevDriverId, InOutEquippedBladeIds);
	}

	return true;
}

bool GfDataDriver::EquipDriverBladeFromReserveBlade(uint32 InDriverId)
{
	GfBladeIdList EquippedBladeIds;

	return EquipDriverBladeFromReserveBladeInternal(InDriverId, EquippedBladeIds);
}

uint32 GfDataDriver::GetRuleBladeSlot(uint32 InDriverId, uint32 InBladeId, uint32 InBladeSlot)
{
	if (InDriverId == GfDriverId_Rex)
	{
		if (InBladeId == GfBladeId_Pneuma)
		{
			return GF_DRIVER_BLADE_SLOT_PNEUMA;
		}
		else if (InBladeId == GfBladeId_Hikari and GfDataBlade::GetBladeSlot(GfBladeId_Homura) != NO_INDEX)
		{
			return GF_DRIVER_BLADE_SLOT_HIKARI;
		}
	}

	return InBladeSlot;
}

uint32 GfDataDriver::GetBladeSlotCount(uint32 InDriverId)
{
	if (not InDriverId)
	{
		return 0;
	}

	return GetBladeSlotCount(GetDriverData(InDriverId));
}

uint32 GfDataDriver::GetBladeSlotCount(const GfDriverData& InDriverData)
{
	if (not InDriverData.Id)
	{
		return 0;
	}
	else if (InDriverData.Id == GfDriverId_Rex)
	{
		return GF_DRIVER_BLADE_SLOT_MAX_WITH_RULE;
	}
	else
	{
		return GF_DRIVER_BLADE_SLOT_MAX;
	}
}

uint32 GfDataDriver::GetDummyBladeId(uint32 InDriverId)
{
	switch (InDriverId)
	{
		case GfDriverId_Rex:
			return GfBladeId_RexDummy;
		case GfDriverId_Shin:
			return GfBladeId_ShinDummy;
		case GfDriverId_Shin_Pc:
			return GfBladeId_ShinDummy_Pc;
		case GfDriverId_Shin_Challenge:
			return GfBladeId_ShinDummy_Challenge;
	}

	return 0;
}

uint32 GfDataDriver::GetDummyBladeSlot(uint32 InDriverId)
{
	const GfDriverData& DriverData = GetDriverData(InDriverId);

	for (uint32 i = 0; i < GF_DRIVER_BLADE_SLOT_MAX; ++i)
	{
		if (GfDataBlade::IsDummyBlade(DriverData.BladeIds[i]))
		{
			return i;
		}
	}

	return NO_INDEX;
}

uint32 GfDataDriver::GetBladeId(uint32 InDriverId, uint32 InBladeSlot)
{
	if (not InDriverId)
	{
		return 0;
	}

	return GetBladeId(GetDriverData(InDriverId), InBladeSlot);
}

uint32 GfDataDriver::GetBladeId(const GfDriverData& InDriverData, uint32 InBladeSlot)
{
	if (InBladeSlot == NO_INDEX)
	{
		InBladeSlot = InDriverData.ActiveBladeSlot;
	}

	if (InBladeSlot == NO_INDEX)
	{
		return 0;
	}

	if (InBladeSlot == GF_DRIVER_BLADE_SLOT_MOMO)
	{
		for (uint32 i = 0; i < GF_DRIVER_BLADE_SLOT_MAX; ++i)
		{
			if (uint32 OtherBladeId = GfMomoManager::GetOtherBladeId(InDriverData.BladeIds[i]))
			{
				return OtherBladeId;
			}
		}

		return 0;
	}

	return InDriverData.BladeIds[InBladeSlot];
}

void GfDataDriver::SetActivateWeaponType(uint32 InDriverId, uint32 InWeaponTypeId)
{
	if (not InDriverId)
	{
		return;
	}

	if (InWeaponTypeId < 28)
	{
		mm::Bit::Set(GetDriverData(InDriverId).ActivateWeaponBitmap, InWeaponTypeId);
	}
	else
	{
		mm::Bit::Set(GetDriverExData(InDriverId).ActivateWeaponBitmap, InWeaponTypeId - 28);
	}
}

void GfDataDriver::ReleaseWeapon(uint32 InDriverId, uint32 InBladeId)
{
	uint32 BladeIds[] = { InBladeId, GfMomoManager::GetOtherBladeId(InBladeId) };

	for (uint32 BladeId : BladeIds)
	{
		if (BladeId)
		{
			GfDataObjAcc BladeDataAcc(GfObjType_Blade, BladeId);

			SetActivateWeaponType(InDriverId, BladeDataAcc.GetWeaponTypeId());
			ReleaseArts(InDriverId, BladeId, false);
		}
	}
}

bool GfDataDriver::IsActivateWeaponType(uint32 InDriverId, uint32 InWeaponTypeId)
{
	if (not InDriverId)
	{
		return false;
	}

	if (InWeaponTypeId < 28)
	{
		return mm::Bit::Test(GetDriverData(InDriverId).ActivateWeaponBitmap, InWeaponTypeId);
	}
	else
	{
		return mm::Bit::Test(GetDriverExData(InDriverId).ActivateWeaponBitmap, InWeaponTypeId - 28);
	}
}

bool GfDataDriver::IsEnableEquipWeapon(uint32 InDriverId, uint32 InWeaponTypeId)
{
	if (not InDriverId)
	{
		return false;
	}

	return IsEnableEquipWeapon(GetDriverData(InDriverId), InWeaponTypeId);
}

bool GfDataDriver::IsEnableEquipWeapon(const GfDriverData& InDriverData, uint32 InWeaponTypeId)
{
	uint32 EquipType = CHR_Dr_WpnType(InDriverData.Id, InWeaponTypeId - 1);

	return EquipType >= 1 and EquipType <= 4;
}

void GfDataDriver::ReleaseArts(uint32 InDriverId, uint32 InBladeId, bool bInPopup)
{
	GfBladeIdList BladeIds;

	if (InBladeId)
	{
		BladeIds.Add(InBladeId);
	}
	else
	{
		GfDataBlade::GetListPartyAll(BladeIds);
	}

	GfDataObjAcc DriverDataAcc(GfObjType_Driver, InDriverId);

	for (uint32 BladeId : BladeIds)
	{
		GfDataObjAcc BladeDataAcc(GfObjType_Blade, BladeId);
		uint32 WeaponTypeId = BladeDataAcc.GetWeaponTypeId();

		if (not IsActivateWeaponType(InDriverId, WeaponTypeId))
		{
			continue;
		}

		if (not IsEnableEquipWeapon(InDriverId, WeaponTypeId))
		{
			continue;
		}

		for (uint32 IterArtsId : BTL_Arts_Dr)
		{
			if (BTL_Arts_Dr_Normal(IterArtsId))
			{
				continue;
			}

			if (WeaponTypeId != GfDataDriverArts::GetWeaponTypeId(IterArtsId))
			{
				continue;
			}

			uint32 ArtsDriverId = BTL_Arts_Dr_Driver(IterArtsId);

			if (ArtsDriverId != InDriverId)
			{
				continue;
			}

			if (not DriverDataAcc.IsValid())
			{
				continue;
			}

			if (DriverDataAcc.GetLevel() < GfDataDriverArts::GetReleaseLevel(IterArtsId, 1))
			{
				continue;
			}

			if (DriverDataAcc.GetDriverArtsLevel(IterArtsId) == 0)
			{
				uint32 ArtsPriority = BTL_Arts_Dr_Priority(IterArtsId);

				DriverDataAcc.SetDriverArtsLevel(IterArtsId, 1);
				DriverDataAcc.SetDriverArtsId(WeaponTypeId, ArtsPriority - 1, IterArtsId);

				GfEventManager::CallReleaseDriverArts(InDriverId, IterArtsId, bInPopup);
			}
		}
	}
}

void GfDataDriver::SetLevel(uint32 InDriverId, uint32 InLevel)
{
	SetLevel(GetDriverData(InDriverId), InLevel);
}

void GfDataDriver::SetLevel(GfDriverData& InDriverData, uint32 InLevel)
{
	InDriverData.Level = InLevel;

	SetupDriverBaseParamByLevel(InDriverData);
}

uint32 GfDataDriver::GetLevel(uint32 InDriverId)
{
	return GetLevel(GetDriverData(InDriverId));
}

uint32 GfDataDriver::GetLevel(const GfDriverData& InDriverData)
{
	return InDriverData.Level;
}

uint32 GfDataDriver::GetHpMaxRev(uint32 InDriverId)
{
	return GetHpMaxRev(GetDriverData(InDriverId));
}

uint32 GfDataDriver::GetHpMaxRev(const GfDriverData& InDriverData)
{
	uint32 HpMaxRev = 0;
	uint32 BladeSlotCount = GetBladeSlotCount(InDriverData);
	bool bHikari = false;

	for (uint32 i = 0; i < BladeSlotCount; ++i)
	{
		if (uint32 BladeId = InDriverData.BladeIds[i])
		{
			HpMaxRev += GfDataBlade::GetHpMaxRev(BladeId);

			if (uint32 OtherBladeId = GfMomoManager::GetOtherBladeId(BladeId))
			{
				HpMaxRev += GfDataBlade::GetHpMaxRev(OtherBladeId);
			}

			if (BladeId == GfBladeId_Hikari)
			{
				bHikari = true;
			}
		}
	}

	if (InDriverData.Id == GfDriverId_Rex and not bHikari and not GfDataBlade::IsActivateUnuse(GfBladeId_Hikari))
	{
		HpMaxRev += GfDataBlade::GetHpMaxRev(GfBladeId_Hikari);
	}

	return HpMaxRev;
}

uint32 GfDataDriver::GetStrengthRev(uint32 InDriverId)
{
	return GetStrengthRev(GetDriverData(InDriverId));
}

uint32 GfDataDriver::GetStrengthRev(const GfDriverData& InDriverData)
{
	uint32 StrengthRev = 0;
	uint32 BladeSlotCount = GetBladeSlotCount(InDriverData);

	for (uint32 i = 0; i < BladeSlotCount; ++i)
	{
		if (uint32 BladeId = InDriverData.BladeIds[i])
		{
			StrengthRev += GfDataBlade::GetStrengthRev(BladeId);

			if (uint32 OtherBladeId = GfMomoManager::GetOtherBladeId(BladeId))
			{
				StrengthRev += GfDataBlade::GetStrengthRev(OtherBladeId);
			}
		}
	}

	return StrengthRev;
}

uint32 GfDataDriver::GetEtherRev(uint32 InDriverId)
{
	return GetEtherRev(GetDriverData(InDriverId));
}

uint32 GfDataDriver::GetEtherRev(const GfDriverData& InDriverData)
{
	uint32 EtherRev = 0;
	uint32 BladeSlotCount = GetBladeSlotCount(InDriverData);

	for (uint32 i = 0; i < BladeSlotCount; ++i)
	{
		if (uint32 BladeId = InDriverData.BladeIds[i])
		{
			EtherRev += GfDataBlade::GetEtherRev(BladeId);

			if (uint32 OtherBladeId = GfMomoManager::GetOtherBladeId(BladeId))
			{
				EtherRev += GfDataBlade::GetEtherRev(OtherBladeId);
			}
		}
	}

	return EtherRev;
}

uint32 GfDataDriver::GetDexterityRev(uint32 InDriverId)
{
	return GetDexterityRev(GetDriverData(InDriverId));
}

uint32 GfDataDriver::GetDexterityRev(const GfDriverData& InDriverData)
{
	uint32 DexterityRev = 0;
	uint32 BladeSlotCount = GetBladeSlotCount(InDriverData);

	for (uint32 i = 0; i < BladeSlotCount; ++i)
	{
		if (uint32 BladeId = InDriverData.BladeIds[i])
		{
			DexterityRev += GfDataBlade::GetDexterityRev(BladeId);

			if (uint32 OtherBladeId = GfMomoManager::GetOtherBladeId(BladeId))
			{
				DexterityRev += GfDataBlade::GetDexterityRev(OtherBladeId);
			}
		}
	}

	return DexterityRev;
}

uint32 GfDataDriver::GetAgilityRev(uint32 InDriverId)
{
	return GetAgilityRev(GetDriverData(InDriverId));
}

uint32 GfDataDriver::GetAgilityRev(const GfDriverData& InDriverData)
{
	uint32 AgilityRev = 0;
	uint32 BladeSlotCount = GetBladeSlotCount(InDriverData);

	for (uint32 i = 0; i < BladeSlotCount; ++i)
	{
		if (uint32 BladeId = InDriverData.BladeIds[i])
		{
			AgilityRev += GfDataBlade::GetAgilityRev(BladeId);

			if (uint32 OtherBladeId = GfMomoManager::GetOtherBladeId(BladeId))
			{
				AgilityRev += GfDataBlade::GetAgilityRev(OtherBladeId);
			}
		}
	}

	return AgilityRev;
}

uint32 GfDataDriver::GetLuckRev(uint32 InDriverId)
{
	return GetLuckRev(GetDriverData(InDriverId));
}

uint32 GfDataDriver::GetLuckRev(const GfDriverData& InDriverData)
{
	uint32 LuckRev = 0;
	uint32 BladeSlotCount = GetBladeSlotCount(InDriverData);

	for (uint32 i = 0; i < BladeSlotCount; ++i)
	{
		if (uint32 BladeId = InDriverData.BladeIds[i])
		{
			LuckRev += GfDataBlade::GetLuckRev(BladeId);

			if (uint32 OtherBladeId = GfMomoManager::GetOtherBladeId(BladeId))
			{
				LuckRev += GfDataBlade::GetLuckRev(OtherBladeId);
			}
		}
	}

	return LuckRev;
}

uint32 GfDataDriver::GetClass(uint32 InDriverId)
{
	return GetClass(GetDriverData(InDriverId));
}

uint32 GfDataDriver::GetClass(const GfDriverData& InDriverData)
{
	uint32 BladeRoles[GfRole_COUNT - 1] = {};

	for (uint32 i = 0; i < GF_DRIVER_BLADE_SLOT_MAX; ++i)
	{
		if (GfRole Role = GfDataBlade::GetRole(InDriverData.BladeIds[i]))
		{
			BladeRoles[Role - 1]++;
		}
	}

	for (uint32 IterClassId : BTL_Class)
	{
		uint32 ClassRoles[GfRole_COUNT - 1] = {};

		for (uint32 i = 0; i < GF_DRIVER_BLADE_SLOT_MAX; ++i)
		{
			if (GfRole Role = (GfRole)BTL_Class_Role(IterClassId, i))
			{
				ClassRoles[Role - 1]++;
			}
		}

		if (mm::Mem::Equals(BladeRoles, ClassRoles))
		{
			return IterClassId;
		}
	}

	return 0;
}

ui::Str GfDataDriver::GetName(uint32 InDriverId)
{
	return ui::Str(chr_dr_ms, CHR_Dr_Name(InDriverId));
}

const char* GfDataDriver::GetModelResourceName(uint32 InDriverId)
{
	return CHR_Dr_Model(InDriverId);
}

const char* GfDataDriver::GetMotionResourceName(uint32 InDriverId)
{
	return CHR_Dr_Motion(InDriverId);
}

const char* GfDataDriver::GetEffectResourceName(uint32 InDriverId)
{
	return CHR_Dr_Com_Eff(InDriverId);
}

const char* GfDataDriver::GetCenterBoneName(uint32 InDriverId)
{
	return CHR_Dr_CenterBone(InDriverId);
}

const char* GfDataDriver::GetCameraBoneName(uint32 InDriverId)
{
	return CHR_Dr_CamBone(InDriverId);
}

const char* GfDataDriver::GetVoice(uint32 InDriverId)
{
	return GetVoice(GetDriverData(InDriverId));
}

const char* GfDataDriver::GetVoice(const GfDriverData& InDriverData)
{
	return CHR_Dr_Voice(InDriverData.Id);
}

const char* GfDataDriver::GetFieldSkillVoice(uint32 InDriverId, uint32 InCategory)
{
	return FLD_VoiceTable_Driver(InCategory, InDriverId - 1);
}

GfRace GfDataDriver::GetRace(uint32 InDriverId)
{
	return (GfRace)CHR_Dr_Race(InDriverId);
}

GfGender GfDataDriver::GetGender(uint32 InDriverId)
{
	return (GfGender)CHR_Dr_Gender(InDriverId);
}

GfEyeRotationType GfDataDriver::GetEyeRotationType(uint32 InDriverId)
{
	return (GfEyeRotationType)CHR_Dr_EyeRot(InDriverId);
}

uint32 GfDataDriver::GetCollisionId(uint32 InDriverId)
{
	return CHR_Dr_CollisionId(InDriverId);
}

GfFootstepType GfDataDriver::GetFootstepType(uint32 InDriverId)
{
	return (GfFootstepType)CHR_Dr_FootStep(InDriverId);
}

uint32 GfDataDriver::GetFootstepEffectId(uint32 InDriverId)
{
	return CHR_Dr_FootStepEffect(InDriverId);
}

uint32 GfDataDriver::GetMenuOffsetId(uint32 InDriverId)
{
	return CHR_Dr_OffsetID(InDriverId);
}

uint32 GfDataDriver::GetFaceIconId(uint32 InDriverId)
{
	return CHR_Dr_Still(InDriverId);
}

uint16 GfDataDriver::GetChestHeight(uint32 InDriverId)
{
	return CHR_Dr_ChestHeight(InDriverId);
}

uint16 GfDataDriver::GetLandingHeight(uint32 InDriverId)
{
	return CHR_Dr_LandingHeight(InDriverId);
}

uint32 GfDataDriver::GetExtraMountResourceId(uint32 InDriverId)
{
	return CHR_DriverParam_ExtMountNpc(InDriverId);
}

const char* GfDataDriver::GetExtraMountBone(uint32 InDriverId)
{
	return CHR_DriverParam_ExtMountBone(InDriverId);
}

const char* GfDataDriver::GetBelongingModelResourceName(uint32 InDriverId, bool bInSalvage)
{
	if (InDriverId == GfDriverId_Rex)
	{
		if (bInSalvage)
		{
			return "oj/oj300002";
		}
		else
		{
			return "oj/oj300001";
		}
	}

	return nullptr;
}

const char* GfDataDriver::GetBelongingMountBone()
{
	return "MT_wire";
}

const char* GfDataDriver::GetBelongingMountBoneA()
{
	return "EX_wireA";
}

const char* GfDataDriver::GetBelongingMountBoneB()
{
	return "EX_wireB";
}

uint32 GfDataDriver::GetAiId(uint32 InDriverId)
{
	return CHR_Dr_AiID(InDriverId);
}

bool GfDataDriver::GetWeaponResourceName(mm::Str128& OutName, uint32 InDriverId, uint32 InWeaponTypeId)
{
	GfDataObjAcc DriverDataAcc(GfObjType_Driver, InDriverId);

	if (DriverDataAcc.IsValid())
	{
		if (IsEnableEquipWeapon(InDriverId, InWeaponTypeId))
		{
			OutName = mm::Str128::Format("%s_%02d", DriverDataAcc.GetModelResourceName(), InWeaponTypeId);

			return true;
		}
	}

	return false;
}

uint32 GfDataDriver::GetWeaponMotionFileIndex(uint32 InIndex)
{
	return GfAssetFileIndex_Pc_Weapon_Motion_START + InIndex;
}

uint32 GfDataDriver::GetWeaponWeaponTrailFileIndex(uint32 InIndex)
{
	return GfAssetFileIndex_Pc_Weapon_Trail_START + InIndex;
}

uint32 GfDataDriver::GetWeaponEffectAnimFileIndex(uint32 InIndex)
{
	return GfAssetFileIndex_Pc_Weapon_Effect_Anim_START + InIndex;
}

uint32 GfDataDriver::GetWeaponEffectFileIndex(uint32 InIndex)
{
	return GfAssetFileIndex_Pc_Weapon_Effect_START + InIndex;
}

uint32 GfDataDriver::GetDeathBlowEffectAnimFileIndex(uint32 InSlot, uint32 InIndex)
{
	if (InIndex == NO_INDEX)
	{
		return GfAssetFileIndex_Pc_Weapon_DeathBlow_Effect_Anim_START + InSlot + 1;
	}
	else
	{
		return GfAssetFileIndex_Pc_Weapon_DeathBlow_Effect_Anim_START + (InSlot * 5) + InIndex;
	}
}

uint32 GfDataDriver::GetDeathBlowEffectFileIndex(uint32 InSlot, uint32 InIndex)
{
	if (InIndex == NO_INDEX)
	{
		return GfAssetFileIndex_Pc_Weapon_DeathBlow_Effect_START + InSlot + 1;
	}
	else
	{
		return GfAssetFileIndex_Pc_Weapon_DeathBlow_Effect_START + (InSlot * 5) + InIndex;
	}
}

GfActivateType GfDataDriver::GetActivateType(const GfDriverData& InDriverData)
{
	if (InDriverData.State == GfDriverState_Active)
	{
		for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
		{
			if (InDriverData.Id == GfGameParty::GetDriverId(i))
			{
				return GfActivateType_Party;
			}
		}

		return GfActivateType_Reserve;
	}

	return GfActivateType_Unuse;
}

GfActivateType GfDataDriver::GetActivateType(uint32 InDriverId)
{
	return GetActivateType(GetDriverData(InDriverId));
}

bool GfDataDriver::SetActivateUnuse(uint32 InDriverId)
{
	if (not InDriverId)
	{
		return false;
	}

	GfDriverData& DriverData = GetDriverData(InDriverId);
	GfActivateType PrevActivateType = GetActivateType(DriverData);

	DriverData.State = GfDriverState_Inactive;

	bool bResult = false;
	uint32 PartyIndex = GfDataParty::GetDriverPartyIndex(InDriverId);

	if (PartyIndex != NO_INDEX)
	{
		bResult = GfDataParty::SetDriver(PartyIndex, 0);
	}

	GfActivateType NewActivateType = GetActivateType(DriverData);

	GfEventManager::CallDriverActivate(InDriverId, PrevActivateType, NewActivateType);

	return bResult;
}

bool GfDataDriver::IsActivateUnuse(uint32 InDriverId)
{
	if (not InDriverId)
	{
		return false;
	}

	const GfDriverData& DriverData = GetDriverData(InDriverId);

	return DriverData.State == GfDriverState_Inactive;
}

static void SetupActivate(uint32 InDriverId)
{
	if (not InDriverId)
	{
		return;
	}

	GfDriverData& DriverData = GfDataDriver::GetDriverData(InDriverId);

	if (DriverData.AcquireState != GfDriverAcquireState_Unknown)
	{
		return;
	}

	DriverData.AcquireState = GfDriverAcquireState_Acquired;

	const GfDriverData* RexDriverData = &GfDataDriver::GetDriverData(GfDriverId_Rex);
	const GfDriverExData* RexDriverExData = &GfDataDriver::GetDriverExData(GfDriverId_Rex);

	switch (CHR_Dr_DefLvType(InDriverId))
	{
		case 0:
			DriverData.Level = RexDriverData->Level;
			DriverData.Exp = RexDriverData->Exp;
			DriverData.BattleExp = RexDriverData->BattleExp;
			break;
		case 1:
			DriverData.BattleExp = 0;
			break;
		case 2:
			DriverData.Level += RexDriverData->Level;
			DriverData.BattleExp = 0;
			break;
		case 3:
			DriverData.Level = RexDriverData->Level >= DriverData.Level ? RexDriverData->Level - DriverData.Level : RexDriverData->Level;
			DriverData.BattleExp = 0;
			break;
	}

	DriverData.Level = mm::Math::Clamp<uint32>(DriverData.Level, 1, GF_DRIVER_LEVEL_MAX);

	uint32 WeaponPoint = 0;
	uint32 WeaponPointType = CHR_Dr_DefWPType(InDriverId);

	if (mm::OneOf(WeaponPointType, 0, 2))
	{
		for (const GfDriverWeaponData& WeaponData : RexDriverData->Weapons)
		{
			WeaponPoint += WeaponData.PointTotal;
		}

		for (const GfDriverWeaponData& WeaponData : RexDriverExData->Weapons)
		{
			WeaponPoint += WeaponData.PointTotal;
		}
	}

	if (mm::OneOf(WeaponPointType, 1, 2))
	{
		WeaponPoint += CHR_Dr_DefWP(InDriverId);
	}

	for (uint32 i = GfWeaponTypeId_GrailSword; i <= GfWeaponTypeId_Tonfa; ++i)
	{
		GfDriverWeaponData& WeaponData = GfDataDriver::GetWeaponData(DriverData.Id, i);
		uint32 Point = (WeaponPoint * CHR_Dr_WpRate(InDriverId, i - 1)) / 100;

		WeaponData.Point = Point;
		WeaponData.PointTotal = Point;
	}

	switch (CHR_Dr_DefSPType(InDriverId))
	{
		case 0:
			DriverData.SkillPoint = RexDriverData->SkillPointTotal;
			DriverData.SkillPointTotal = DriverData.SkillPoint;
			break;
		case 1:
			DriverData.SkillPoint = CHR_Dr_DefSP(InDriverId);
			DriverData.SkillPointTotal = DriverData.SkillPoint;
			break;
		case 2:
			DriverData.SkillPoint = RexDriverData->SkillPointTotal + CHR_Dr_DefSP(InDriverId);
			DriverData.SkillPointTotal = DriverData.SkillPoint;
			break;
	}

	GfDataDriver::SetupDriverBaseParamByLevel(DriverData);
}

bool GfDataDriver::SetActivateReserve(uint32 InDriverId, uint32 InPartyIndex)
{
	if (not InDriverId)
	{
		return false;
	}

	GfDriverData& DriverData = GetDriverData(InDriverId);
	GfActivateType PrevActivateType = GetActivateType(DriverData);

	DriverData.State = GfDriverState_Active;

	SetupActivate(InDriverId);

	uint32 PrevPartyIndex = GfDataParty::GetDriverPartyIndex(InDriverId);

	if (InPartyIndex != NO_INDEX and PrevPartyIndex == InPartyIndex)
	{
		return false;
	}

	if (InPartyIndex == NO_INDEX)
	{
		for (uint32 i = GF_PARTY_ACTIVE_MAX; i < GF_PARTY_MAX; ++i)
		{
			if (not GfGameParty::GetDriverId(i))
			{
				InPartyIndex = i;

				break;
			}
		}
	}

	if (InPartyIndex == NO_INDEX)
	{
		return false;
	}

	if (PrevPartyIndex != NO_INDEX)
	{
		GfDataParty::SetDriver(PrevPartyIndex, 0);
	}

	bool bResult = GfDataParty::SetDriver(InPartyIndex, InDriverId);

	GfActivateType NewActivateType = GetActivateType(DriverData);

	GfEventManager::CallDriverActivate(InDriverId, PrevActivateType, NewActivateType);

	return bResult;
}

bool GfDataDriver::IsActivateReserve(uint32 InDriverId)
{
	if (not InDriverId)
	{
		return false;
	}

	const GfDriverData& DriverData = GetDriverData(InDriverId);

	if (DriverData.State != GfDriverState_Active)
	{
		return false;
	}

	uint32 PartyIndex = GfDataParty::GetDriverPartyIndex(InDriverId);

	return PartyIndex != NO_INDEX and PartyIndex >= GF_PARTY_ACTIVE_MAX;
}

bool GfDataDriver::SetActivateParty(uint32 InDriverId, uint32 InPartyIndex)
{
	if (not InDriverId)
	{
		return false;
	}

	GfActivateType PrevActivateType = GetActivateType(InDriverId);
	uint32 PrevPartyIndex = GfDataParty::GetDriverPartyIndex(InDriverId);

	if (InPartyIndex != NO_INDEX and PrevPartyIndex == InPartyIndex)
	{
		return false;
	}

	if (PrevPartyIndex != NO_INDEX)
	{
		SetActivateUnuse(InDriverId);
	}

	GetDriverData(InDriverId).State = GfDriverState_Active;

	if (InPartyIndex == NO_INDEX)
	{
		for (uint32 i = 0; i < GF_PARTY_MAX; ++i)
		{
			if (not GfGameParty::GetDriverId(i))
			{
				InPartyIndex = i;

				break;
			}
		}
	}

	if (InPartyIndex == NO_INDEX)
	{
		SetupActivate(InDriverId);

		return false;
	}

	SetupActivate(InDriverId);

	if (GetActiveBladeSlot(InDriverId) == NO_INDEX)
	{
		if (uint32 DummyBladeId = GetDummyBladeId(InDriverId))
		{
			GfDataBlade::SetActivateDriver(DummyBladeId, 0, InDriverId, 0);
		}
	}

	bool bSet = GfDataParty::SetDriver(InPartyIndex, InDriverId);

	GfActivateType NewActivateType = GetActivateType(InDriverId);

	GfEventManager::CallDriverActivate(InDriverId, PrevActivateType, NewActivateType);

	return bSet;
}

bool GfDataDriver::IsActivateParty(uint32 InDriverId)
{
	if (not InDriverId)
	{
		return false;
	}

	const GfDriverData& DriverData = GetDriverData(InDriverId);

	if (DriverData.State != GfDriverState_Active)
	{
		return false;
	}

	uint32 PartyIndex = GfDataParty::GetDriverPartyIndex(InDriverId);

	return PartyIndex < GF_PARTY_ACTIVE_MAX;
}

bool GfDataDriver::IsActivatePartyAll(uint32 InDriverId)
{
	if (not InDriverId)
	{
		return false;
	}

	const GfDriverData& DriverData = GetDriverData(InDriverId);

	return DriverData.State == GfDriverState_Active;
}

void GfDataDriver::GetListPartyForm(GfDriverIdList& InOutDriverIds)
{
	for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
	{
		if (uint32 DriverId = GfDataParty::GetDriverId(i))
		{
			InOutDriverIds.Add(DriverId);
		}
	}
}

void GfDataDriver::GetListPartyAll(GfDriverIdList& InOutDriverIds)
{
	for (uint32 i = 0; i < GF_PARTY_MAX; ++i)
	{
		if (uint32 DriverId = GfDataParty::GetDriverId(i))
		{
			InOutDriverIds.Add(DriverId);
		}
	}
}

void GfDataDriver::GetListReserve(GfDriverIdList& InOutDriverIds)
{
	for (uint32 i = GF_PARTY_ACTIVE_MAX; i < GF_PARTY_MAX; ++i)
	{
		if (uint32 DriverId = GfDataParty::GetDriverId(i))
		{
			InOutDriverIds.Add(DriverId);
		}
	}
}

void GfDataDriver::GetListDriver(GfDriverIdList& InOutDriverIds)
{
	InOutDriverIds.Add(GfDriverId_Rex);
	InOutDriverIds.Add(GfDriverId_Nia);
	InOutDriverIds.Add(GfDriverId_Sieg);
	InOutDriverIds.Add(GfDriverId_Tora);
	InOutDriverIds.Add(GfDriverId_Vandamme);
	InOutDriverIds.Add(GfDriverId_Melef);
	InOutDriverIds.Add(GfDriverId_Shin);
	InOutDriverIds.Add(GfDriverId_Metsu);
	InOutDriverIds.Add(GfDriverId_Shin_Pc);
}

void GfDataDriver::GetListEquip(GfDriverIdList& InOutDriverIds)
{
	InOutDriverIds.Add(GfDriverId_Rex);
	InOutDriverIds.Add(GfDriverId_Nia);
	InOutDriverIds.Add(GfDriverId_Sieg);
	InOutDriverIds.Add(GfDriverId_Tora);

	if (not GfGameUtil::IsVandammeDead())
	{
		InOutDriverIds.Add(GfDriverId_Vandamme);
	}

	InOutDriverIds.Add(GfDriverId_Melef);
	InOutDriverIds.Add(GfDriverId_Shin);
	InOutDriverIds.Add(GfDriverId_Metsu);
}

bool GfDataDriver::IsEquipDefaultAccessory(uint32 InDriverId)
{
	if (not InDriverId)
	{
		return false;
	}

	return GetDriverData(InDriverId).bEquipDefaultAccessory;
}

void GfDataDriver::SetEquipDefaultAccessory(uint32 InDriverId, bool bInEnable)
{
	if (not InDriverId)
	{
		return;
	}

	GetDriverData(InDriverId).bEquipDefaultAccessory = bInEnable;
}

bool GfDataDriver::IsAccessoryExEnable(uint32 InDriverId)
{
	return GetDriverData(InDriverId).AccessoryExEnable < 0;
}

void GfDataDriver::SetAccessoryExEnable(uint32 InDriverId, bool bInEnable)
{
	GetDriverData(InDriverId).AccessoryExEnable = bInEnable ? -1 : 0;
}

void GfDataDriver::SetArtsLevel(uint32 InDriverId, uint32 InArtsId, uint32 InLevel)
{
	if (InArtsId < 640)
	{
		GetDriverData(InDriverId).ArtsLevels[InArtsId] = InLevel;
	}
	else
	{
		GetDriverExData(InDriverId).ArtsLevels[InArtsId - 640] = InLevel;
	}
}

uint32 GfDataDriver::GetArtsLevel(uint32 InDriverId, uint32 InArtsId)
{
	if (InArtsId < 640)
	{
		return GetDriverData(InDriverId).ArtsLevels[InArtsId];
	}
	else
	{
		return GetDriverExData(InDriverId).ArtsLevels[InArtsId - 640];
	}
}

uint32 GfDataDriver::GetArts(uint32 InDriverId, uint32 InWeaponTypeId, uint32 InIndex)
{
	const GfDriverWeaponData& WeaponData = GetWeaponData(InDriverId, InWeaponTypeId);

	return WeaponData.ArtsIds[InIndex];
}

void GfDataDriver::SetArts(uint32 InDriverId, uint32 InWeaponTypeId, uint32 InIndex, uint32 InArtsIs)
{
	GfDriverWeaponData& WeaponData = GetWeaponData(InDriverId, InWeaponTypeId);

	WeaponData.ArtsIds[InIndex] = InArtsIs;
}

void GfDataDriver::SetExp(uint32 InDriverId, uint32 InExp)
{
	GetDriverData(InDriverId).Exp = mm::Math::Min(InExp, GF_EXP_MAX);
}

uint32 GfDataDriver::GetExp(uint32 InDriverId)
{
	return GetExp(GetDriverData(InDriverId));
}

uint32 GfDataDriver::GetExp(const GfDriverData& InDriverData)
{
	return InDriverData.Exp;
}

void GfDataDriver::SetBattleExp(uint32 InDriverId, uint32 InExp)
{
	GetDriverData(InDriverId).BattleExp = mm::Math::Min(InExp, GF_EXP_MAX);
}

uint32 GfDataDriver::GetBattleExp(uint32 InDriverId)
{
	return GetBattleExp(GetDriverData(InDriverId));
}

uint32 GfDataDriver::GetBattleExp(const GfDriverData& InDriverData)
{
	return InDriverData.BattleExp;
}

uint32 GfDataDriver::GetExpUsed(uint32 InDriverId)
{
	return GetExpUsed(GetDriverData(InDriverId));
}

uint32 GfDataDriver::GetExpUsed(const GfDriverData& InDriverData)
{
	uint32 UsedExp = 0;

	for (uint32 i = 0; i < InDriverData.Level; ++i)
	{
		UsedExp += BTL_Grow_LevelExp(i + 1);
	}

	return UsedExp;
}

uint32 GfDataDriver::GetExpNext(uint32 InDriverId)
{
	return GetExpNext(GetDriverData(InDriverId));
}

uint32 GfDataDriver::GetExpNext(const GfDriverData& InDriverData)
{
	uint32 BattleExp = GetBattleExp(InDriverData);
	uint32 NextLevelExp = BTL_Grow_LevelExp(InDriverData.Level + 1);

	if (NextLevelExp < BattleExp)
	{
		return NextLevelExp;
	}
	else if (InDriverData.Level < GF_DRIVER_LEVEL_MAX)
	{
		return NextLevelExp - BattleExp;
	}
	else
	{
		return 0;
	}
}

bool GfDataDriver::IsEnableLevelUp(uint32 InDriverId)
{
	return IsEnableLevelUp(GetDriverData(InDriverId));
}

bool GfDataDriver::IsEnableLevelUp(const GfDriverData& InDriverData)
{
	if (InDriverData.Level >= GF_DRIVER_LEVEL_MAX)
	{
		return false;
	}

	uint32 TotalExp = GetBattleExp(InDriverData) + GetExp(InDriverData);
	uint32 NextLevelExp = BTL_Grow_LevelExp(InDriverData.Level + 1);

	return TotalExp >= NextLevelExp;
}

bool GfDataDriver::GetEnableLevel(uint32 InDriverId, uint32& OutLevel)
{
	return GetEnableLevel(GetDriverData(InDriverId), OutLevel);
}

bool GfDataDriver::GetEnableLevel(const GfDriverData& InDriverData, uint32& OutLevel)
{
	uint32 Level = InDriverData.Level;

	OutLevel = Level;

	if (Level >= GF_DRIVER_LEVEL_MAX)
	{
		return false;
	}

	uint32 TotalExp = GetBattleExp(InDriverData) + GetExp(InDriverData);

	while (Level < GF_DRIVER_LEVEL_MAX)
	{
		uint32 NextLevelExp = BTL_Grow_LevelExp(Level + 1);

		if (TotalExp < NextLevelExp)
		{
			break;
		}

		TotalExp -= NextLevelExp;
		Level++;
	}

	OutLevel = Level;

	return true;
}

uint32 GfDataDriver::GetWeaponPoint(uint32 InDriverId, uint32 InWeaponTypeId)
{
	const GfDriverWeaponData& WeaponData = GetWeaponData(InDriverId, InWeaponTypeId);

	return WeaponData.Point;
}

void GfDataDriver::AddWeaponPoint(uint32 InDriverId, uint32 InWeaponTypeId, int32 InPoint)
{
	GfDriverWeaponData& WeaponData = GetWeaponData(InDriverId, InWeaponTypeId);

	if (InPoint > 0)
	{
		WeaponData.Point += InPoint;

		if (WeaponData.Point > GF_WP_MAX)
		{
			WeaponData.Point = GF_WP_MAX;
		}

		WeaponData.PointTotal += InPoint;

		if (WeaponData.PointTotal > INT32_MAX)
		{
			WeaponData.PointTotal = INT32_MAX;
		}
	}
	else if (InPoint < 0)
	{
		if (WeaponData.Point < (uint32)(-InPoint))
		{
			WeaponData.Point = 0;
		}
		else
		{
			WeaponData.Point += InPoint;
		}
	}
}

uint32 GfDataDriver::GetSkillPoint(uint32 InDriverId)
{
	return GetDriverData(InDriverId).SkillPoint;
}

void GfDataDriver::AddSkillPoint(uint32 InDriverId, int32 InPoint)
{
	GfDriverData& DriverData = GetDriverData(InDriverId);

	if (InPoint > 0)
	{
		DriverData.SkillPoint += InPoint;

		if (DriverData.SkillPoint > GF_SP_MAX)
		{
			DriverData.SkillPoint = GF_SP_MAX;
		}

		DriverData.SkillPointTotal += InPoint;

		if (DriverData.SkillPointTotal > INT32_MAX)
		{
			DriverData.SkillPointTotal = INT32_MAX;
		}
	}
	else if (InPoint < 0)
	{
		if (DriverData.SkillPoint < (uint32)(-InPoint))
		{
			DriverData.SkillPoint = 0;
		}
		else
		{
			DriverData.SkillPoint += InPoint;
		}
	}
}

bool GfDataDriver::IsNeedAttributeResource(uint32 InDriverId, uint32 InBladeId)
{
	if (InBladeId == GfBladeId_Saika)
	{
		return false;
	}

	if (InBladeId >= GfDataBlade::GetRareBladeIdStart())
	{
		return true;
	}

	uint32 WeaponTypeId = GfDataBlade::GetWeaponTypeId(InBladeId);

	if (InDriverId == GfDriverId_Rex)
	{
		if (not mm::OneOf(InBladeId, GfBladeId_Homura, GfBladeId_Hikari, GfBladeId_Pneuma))
		{
			return false;
		}
	}
	else if (mm::OneOf(InDriverId, GfDriverId_Nia, GfDriverId_Sieg))
	{
		if (WeaponTypeId != GfWeaponTypeId_TwinRings)
		{
			return false;
		}
	}
	else if (InDriverId == GfDriverId_Melef)
	{
		if (WeaponTypeId == GfWeaponTypeId_Sabers)
		{
			return false;
		}
	}

	return true;
}

bool GfDataDriver::IsNeedDeathblowAttributeResource(uint32 InDriverId, uint32 InBladeId)
{
	uint32 WeaponTypeId = GfDataBlade::GetWeaponTypeId(InBladeId);

	switch (WeaponTypeId)
	{
		case GfWeaponTypeId_Sabers:
			return false;
		case GfWeaponTypeId_Axe:
		case GfWeaponTypeId_Lance:
		case GfWeaponTypeId_EtherCannon:
		case GfWeaponTypeId_Hammer:
		case GfWeaponTypeId_Katana:
		case GfWeaponTypeId_Ball:
		case GfWeaponTypeId_KnuckleClaws:
			return true;
	}

	if (mm::OneOf(InDriverId, GfDriverId_Sieg, GfDriverId_Melef))
	{
		if (WeaponTypeId == GfWeaponTypeId_TwinRings)
		{
			return true;
		}
	}

	if (GfDataHana::IsValid(InBladeId))
	{
		return true;
	}

	if (GfDataBlade::IsCommonTemplateBlade(InBladeId))
	{
		return true;
	}

	if (GfDataBlade::IsCommonBlade(InBladeId))
	{
		return true;
	}

	if (GfDataBlade::IsCommonEnemyBlade(InBladeId))
	{
		return true;
	}

	if (GfDataBlade::IsIraBlade(InBladeId))
	{
		return true;
	}

	if (InBladeId >= GfDataBlade::GetCommonEnemyBladeIdEnd())
	{
		return true;
	}

	return false;
}

bool GfDataDriver::IsAttachedParty(uint32 InDriverId)
{
	return GetDriverData(InDriverId).AcquireState != GfDriverAcquireState_Unknown;
}

void GfDataDriver::SetScenarioMask(uint32 InDriverId, bool bInEnable)
{
	GetDriverData(InDriverId).bScenarioMask = bInEnable;
}

bool GfDataDriver::IsScenarioMask(uint32 InDriverId)
{
	return GetDriverData(InDriverId).bScenarioMask;
}

uint32 GfDataDriver::GetFavorite(uint32 InDriverId, GfFavoriteType InType)
{
	switch (InType)
	{
		case GfFavoriteType_Category1:
			return CHR_Dr_FavoriteCategory1(InDriverId);
		case GfFavoriteType_Category2:
			return CHR_Dr_FavoriteCategory2(InDriverId);
		case GfFavoriteType_Item1:
			return CHR_Dr_FavoriteItem1(InDriverId);
		case GfFavoriteType_Item2:
			return CHR_Dr_FavoriteItem2(InDriverId);
	}

	return 0;
}

bool GfDataDriver::IsFavoriteCategory(uint32 InDriverId, uint32 InItemId)
{
	if (not InDriverId)
	{
		return false;
	}

	if (not InItemId)
	{
		return false;
	}

	uint32 Category = GfDataItem::GetCategory(InItemId);

	return mm::OneOf(Category, GetFavorite(InDriverId, GfFavoriteType_Category1), GetFavorite(InDriverId, GfFavoriteType_Category2));
}

bool GfDataDriver::IsFavoriteItem(uint32 InDriverId, uint32 InItemId)
{
	if (not InDriverId)
	{
		return false;
	}

	if (not InItemId)
	{
		return false;
	}

	return mm::OneOf(InItemId, GetFavorite(InDriverId, GfFavoriteType_Item1), GetFavorite(InDriverId, GfFavoriteType_Item2));
}

bool GfDataDriver::IsFavoriteKnown(uint32 InDriverId, GfFavoriteType InType)
{
	return mm::Bit::Test(GfDataFlags::Get(GfFlag8_DriverFavorite_Start, InDriverId), InType);
}

void GfDataDriver::SetFavoriteItemKnown(uint32 InDriverId, uint32 InItemId)
{
	if (not InDriverId)
	{
		return;
	}

	if (not InItemId)
	{
		return;
	}

	uint8 Bitmap = GfDataFlags::Get(GfFlag8_DriverFavorite_Start, InDriverId);
	uint32 ItemCategory = GfDataItem::GetCategory(InItemId);

	if (ItemCategory == GetFavorite(InDriverId, GfFavoriteType_Category1))
	{
		mm::Bit::Set(Bitmap, GfFavoriteType_Category1);
	}

	if (ItemCategory == GetFavorite(InDriverId, GfFavoriteType_Category2))
	{
		mm::Bit::Set(Bitmap, GfFavoriteType_Category2);
	}

	if (InItemId == GetFavorite(InDriverId, GfFavoriteType_Item1))
	{
		mm::Bit::Set(Bitmap, GfFavoriteType_Item1);
	}

	if (InItemId == GetFavorite(InDriverId, GfFavoriteType_Item2))
	{
		mm::Bit::Set(Bitmap, GfFavoriteType_Item2);
	}

	GfDataFlags::Set(GfFlag8_DriverFavorite_Start, InDriverId, Bitmap);
}

uint32 GfDataDriver::GetKizunaRingCompleteCount(uint32 InDriverId, uint32 InRound)
{
	const GfDriverData& DriverData = GetDriverData(InDriverId);
	uint32 CompleteCount = 0;

	for (uint32 i = 0; i < GF_DRIVER_SKILL_LINE_MAX; ++i)
	{
		for (uint32 j = 0; j < GF_DRIVER_SKILL_LEVEL_MAX; ++j)
		{
			if (GetKizunaRingSkillId(DriverData, i, j + 1, InRound))
			{
				CompleteCount++;
			}
		}
	}

	return CompleteCount;
}

uint32 GfDataDriver::GetKizunaRingCount(uint32 InDriverId)
{
	return GF_DRIVER_SKILL_MAX;
}

void GfDataDriver::SetKizunaRingComplete(uint32 InDriverId, uint32 InRound)
{
	mm::Bit::Set(GetDriverData(InDriverId).KizunaRingCompleteBitmap, InRound);
}

bool GfDataDriver::IsKizunaRingComplete(uint32 InDriverId, uint32 InRound)
{
	return mm::Bit::Test(GetDriverData(InDriverId).KizunaRingCompleteBitmap, InRound);
}

uint32 GfDataDriver::GetKizunaRingSkillId(uint32 InDriverId, uint32 InLine, uint32 InLevel, uint32 InRound)
{
	return GetKizunaRingSkillId(GetDriverData(InDriverId), InLine, InLevel, InRound);
}

uint32 GfDataDriver::GetKizunaRingSkillId(const GfDriverData& InDriverData, uint32 InLine, uint32 InLevel, uint32 InRound)
{
	if (not mm::Math::IsWithin(InLevel, 1, GF_DRIVER_SKILL_LEVEL_MAX))
	{
		return false;
	}

	return InDriverData.Skills[InRound][InLine].Ids[InLevel - 1];
}

void GfDataDriver::SetKizunaRingLevel(uint32 InDriverId, uint32 InLine, uint32 InLevel, uint32 InRound)
{
	GfDriverData& DriverData = GetDriverData(InDriverId);

	for (uint32 i = 0; i < InLevel; ++i)
	{
		if (not DriverData.Skills[InRound][InLine].Ids[i])
		{
			DriverData.Skills[InRound][InLine].Ids[i] = GfDataDriverSkill::GetSkillId(InDriverId, InLine, i + 1, InRound);
		}
	}

	for (uint32 i = InLevel; i < GF_DRIVER_SKILL_LEVEL_MAX; ++i)
	{
		DriverData.Skills[InRound][InLine].Ids[i] = 0;
	}

	DriverData.Skills[InRound][InLine].Level = InLevel;
}

uint32 GfDataDriver::GetKizunaRingLevel(uint32 InDriverId, uint32 InLine, uint32 InRound)
{
	return GetDriverData(InDriverId).Skills[InRound][InLine].Level;
}

uint32 GfDataDriver::GetKizunaRingLevelUnlockNeed(uint32 InDriverId, uint32 InLevel, uint32 InRound)
{
	if (InLevel <= 1)
	{
		return 0;
	}

	uint32 UnlockThreshold = 0;

	if (InLevel == 2)
	{
		UnlockThreshold = BTL_SystemBalance_Param(GfSystemBalanceId_DriverKizunaRingLevel2Unlock);
	}
	else if (InLevel == 3)
	{
		UnlockThreshold = BTL_SystemBalance_Param(GfSystemBalanceId_DriverKizunaRingLevel3Unlock);
	}

	uint32 CompleteCount = GfDataDriver::GetKizunaRingCompleteCount(InDriverId, InRound);

	if (CompleteCount >= UnlockThreshold)
	{
		return 0;
	}
	else
	{
		return UnlockThreshold - CompleteCount;
	}
}

bool GfDataDriver::IsKizunaRingLevelUnlock(uint32 InDriverId, uint32 InLevel, uint32 InRound)
{
	if (not mm::Math::IsWithin(InLevel, 1, GF_DRIVER_SKILL_LEVEL_MAX))
	{
		return false;
	}

	if (InLevel == 1)
	{
		return true;
	}

	uint32 SkillUnlockThreshold = 0;

	if (InLevel == 2)
	{
		SkillUnlockThreshold = BTL_SystemBalance_Param(GfSystemBalanceId_DriverKizunaRingLevel2Unlock);
	}
	else if (InLevel == 3)
	{
		SkillUnlockThreshold = BTL_SystemBalance_Param(GfSystemBalanceId_DriverKizunaRingLevel3Unlock);
	}

	return GfDataDriver::GetKizunaRingCompleteCount(InDriverId, InRound) >= SkillUnlockThreshold;
}
