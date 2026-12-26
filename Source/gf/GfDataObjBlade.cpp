#include "GfDataObjBlade.h"

#include "GfBdat_FLD_IdeaTable.h"
#include "GfBdat_ITM_PcWpn.h"
#include "GfDataBlade.h"
#include "GfDataDriver.h"
#include "GfDataParty.h"
#include "GfObjAcc.h"
#include "GfObjUtil.h"
#include "GfSaveData.h"

#include "ui/Str.h"

GfDataObjBlade::GfDataObjBlade(GfObjHandle InObjHandle)
{
	ObjHandle = InObjHandle;

	GfObjAcc ObjAcc(InObjHandle);

	BladeId = ObjAcc.GetBladeId();

	if (BladeId)
	{
		BladeData = &GfDataBlade::GetBladeData(BladeId);
	}
}

GfDataObjBlade::GfDataObjBlade(uint32 InObjId)
{
	BladeId = InObjId;

	if (BladeId)
	{
		BladeData = &GfDataBlade::GetBladeData(BladeId);
	}
}

GfDataObjBlade::~GfDataObjBlade()
{
	mm::SafeDelete(GfMem_Program, VirtualBladeData);
}

bool GfDataObjBlade::IsValid() const
{
	return BladeData and BladeData->Id;
}

bool GfDataObjBlade::IsVirtual() const
{
	return VirtualBladeData != nullptr;
}

void GfDataObjBlade::SetMenuParam()
{
	bMenu = true;
}

uint32 GfDataObjBlade::GetId() const
{
	return BladeId;
}

GfObjType GfDataObjBlade::GetType() const
{
	return GfObjType_Blade;
}

GfGender GfDataObjBlade::GetGender() const
{
	return GfDataBlade::GetGender(BladeId);
}

GfAttribute GfDataObjBlade::GetAttribute(bool bInVirtual, uint32 InBladeSlot) const
{
	return GfDataBlade::GetAttribute(BladeId);
}

uint32 GfDataObjBlade::GetBladeId(bool bInVirtual, uint32 InBladeSlot) const
{
	return BladeId;
}

uint32 GfDataObjBlade::GetWeaponItemId(bool bInVirtual, uint32 InBladeSlot) const
{
	return GetBladeData(bInVirtual).WeaponItemId;
}

uint32 GfDataObjBlade::GetWeaponTypeId(bool bInVirtual, uint32 InBladeSlot) const
{
	return GetBladeData(bInVirtual).WeaponTypeId;
}

uint32 GfDataObjBlade::GetOrbItemId(bool bInVirtual, uint32 InSlot) const
{
	return GfDataBlade::GetOrbItemId(BladeId, InSlot);
}

uint32 GfDataObjBlade::GetActiveBladeSlot(bool bInVirtual) const
{
	uint32 CreatorDriverId = GfDataBlade::GetCreatorDriverId(BladeId);

	if (GfDataParty::GetDriverPartyIndex(CreatorDriverId) == NO_INDEX)
	{
		return NO_INDEX;
	}

	uint32 BladeSlotCount = GfDataDriver::GetBladeSlotCount(CreatorDriverId);

	for (uint32 i = 0; i < BladeSlotCount; ++i)
	{
		if (GfDataDriver::GetBladeId(CreatorDriverId, i) == BladeId)
		{
			return i;
		}
	}

	return NO_INDEX;
}

uint32 GfDataObjBlade::GetHpMax(bool bInVirtual) const
{
	return GfDataBlade::GetHpMaxRev(BladeId);
}

uint32 GfDataObjBlade::GetStrength(bool bInVirtual) const
{
	return GfDataBlade::GetStrengthRev(BladeId);
}

uint32 GfDataObjBlade::GetEther(bool bInVirtual) const
{
	return GfDataBlade::GetEtherRev(BladeId);
}

uint32 GfDataObjBlade::GetDexterity(bool bInVirtual) const
{
	return GfDataBlade::GetDexterityRev(BladeId);
}

uint32 GfDataObjBlade::GetAgility(bool bInVirtual) const
{
	return GfDataBlade::GetAgilityRev(BladeId);
}

uint32 GfDataObjBlade::GetLuck(bool bInVirtual) const
{
	return GfDataBlade::GetLuckRev(BladeId);
}

uint32 GfDataObjBlade::GetPhysicalArmor(bool bInVirtual) const
{
	uint32 PhysicalArmor = GfDataBlade::GetPhysicalArmor(BladeId);

	if (uint32 WeaponItemId = GetWeaponItemId(bInVirtual, NO_INDEX))
	{
		PhysicalArmor += ITM_PcWpn_PArmor(WeaponItemId);
	}

	PhysicalArmor = GfDataBlade::GetEnhanceValue(PhysicalArmor, GetBladeData(bInVirtual), GfEnhanceEffectId_PhysicalDefenseBoost, GfEnhanceEffectId_PhysicalDefenseUp, bMenu or IsVirtual());
	PhysicalArmor = GfDataBlade::GetEnhanceValue(PhysicalArmor, GetBladeData(bInVirtual), 0, GfEnhanceEffectId_DefenseUp, bMenu or IsVirtual());

	return PhysicalArmor;
}

uint32 GfDataObjBlade::GetEtherArmor(bool bInVirtual) const
{
	uint32 EtherArmor = GfDataBlade::GetEtherArmor(BladeId);

	if (uint32 WeaponItemId = GetWeaponItemId(bInVirtual, NO_INDEX))
	{
		EtherArmor += ITM_PcWpn_EArmor(WeaponItemId);
	}

	EtherArmor = GfDataBlade::GetEnhanceValue(EtherArmor, GetBladeData(bInVirtual), GfEnhanceEffectId_EtherDefenseBoost, GfEnhanceEffectId_EtherDefenseUp, bMenu or IsVirtual());
	EtherArmor = GfDataBlade::GetEnhanceValue(EtherArmor, GetBladeData(bInVirtual), 0, GfEnhanceEffectId_DefenseUp, bMenu or IsVirtual());

	return EtherArmor;
}

uint32 GfDataObjBlade::GetCriticalRate(bool bInVirtual) const
{
	uint32 CriticalRate = 0;

	if (uint32 WeaponItemId = GetWeaponItemId(bInVirtual, NO_INDEX))
	{
		CriticalRate += ITM_PcWpn_CriRate(WeaponItemId);
	}

	CriticalRate = GfDataBlade::GetEnhanceValue(CriticalRate, GetBladeData(bInVirtual), GfEnhanceEffectId_CriticalRateBoost, GfEnhanceEffectId_CriticalRateUp, bMenu or IsVirtual());

	return CriticalRate;
}

uint32 GfDataObjBlade::GetGuardRate(bool bInVirtual) const
{
	uint32 GuardRate = 0;

	if (uint32 WeaponItemId = GetWeaponItemId(bInVirtual, NO_INDEX))
	{
		GuardRate += ITM_PcWpn_GuardRate(WeaponItemId);
	}

	GuardRate = GfDataBlade::GetEnhanceValue(GuardRate, GetBladeData(bInVirtual), GfEnhanceEffectId_GuardRateBoost, GfEnhanceEffectId_GuardRateUp, bMenu or IsVirtual());

	return GuardRate;
}

uint32 GfDataObjBlade::GetAutoAttackDamageMin(bool bInVirtual) const
{
	uint32 WeaponDamage = GetWeaponDamage(bInVirtual);
	uint32 TrustRev = FLD_IdeaTable_WpnRatio(GfDataBlade::GetTrustRank(BladeId));
	uint32 StabilityRev = GetWeaponStability(bInVirtual);

	return mm::Math::Trunc(WeaponDamage * (TrustRev / 100.0f) * (1.0f - (StabilityRev / 100.0f)));
}

uint32 GfDataObjBlade::GetAutoAttackDamageMax(bool bInVirtual) const
{
	uint32 WeaponDamage = GetWeaponDamage(bInVirtual);
	uint32 TrustRev = FLD_IdeaTable_WpnRatio(GfDataBlade::GetTrustRank(BladeId));
	uint32 StabilityRev = GetWeaponStability(bInVirtual);

	return mm::Math::Trunc(WeaponDamage * (TrustRev / 100.0f) * (1.0f + (StabilityRev / 100.0f)));
}

int32 GfDataObjBlade::GetAutoHate(bool bInVirtual) const
{
	return GfDataBlade::GetAutoHate(GetId());
}

int32 GfDataObjBlade::GetArtsHate(bool bInVirtual) const
{
	return GfDataBlade::GetArtsHate(GetId());
}

uint32 GfDataObjBlade::GetWeaponDamage(bool bInVirtual) const
{
	if (uint32 WeaponItemId = GetWeaponItemId(bInVirtual, NO_INDEX))
	{
		return ITM_PcWpn_Damage(WeaponItemId);
	}

	return 0;
}

uint32 GfDataObjBlade::GetWeaponStability(bool bInVirtual) const
{
	if (uint32 WeaponItemId = GetWeaponItemId(bInVirtual, NO_INDEX))
	{
		return ITM_PcWpn_Stability(WeaponItemId);
	}

	return 0;
}

uint32 GfDataObjBlade::GetBladePower(bool bInVirtual) const
{
	return GfDataBlade::GetPower(GetBladeData(bInVirtual));
}

uint32 GfDataObjBlade::GetBladeArtsId(bool bInVirtual, uint32 InIndex) const
{
	return GetBladeData(bInVirtual).Arts[InIndex].Id;
}

uint32 GfDataObjBlade::GetBladeArtsEnhance(bool bInVirtual, uint32 InSlot) const
{
	return GfDataBlade::GetArtsEnhance(GetId(), InSlot);
}

uint8 GfDataObjBlade::GetBladeArtsLevel(bool bInVirtual, uint32 InIndex) const
{
	return GetBladeData(bInVirtual).Arts[InIndex].Level;
}

uint8 GfDataObjBlade::GetBladeArtsRev(bool bInVirtual, uint32 InIndex) const
{
	return GetBladeData(bInVirtual).Arts[InIndex].Rev;
}

uint32 GfDataObjBlade::GetBladeArtsExId(bool bInVirtual) const
{
	return GetBladeData(bInVirtual).ArtsEx[0].Id;
}

uint8 GfDataObjBlade::GetBladeArtsExRev(bool bInVirtual) const
{
	return GetBladeData(bInVirtual).ArtsEx[0].Rev;
}

uint32 GfDataObjBlade::GetBladeArtsEx2Id(bool bInVirtual) const
{
	return GetBladeData(bInVirtual).ArtsEx[1].Id;
}

uint8 GfDataObjBlade::GetBladeArtsEx2Rev(bool bInVirtual) const
{
	return GetBladeData(bInVirtual).ArtsEx[1].Rev;
}

uint32 GfDataObjBlade::GetBladeSupportArtsId(bool bInVirtual, uint32 InIndex) const
{
	return GetBladeData(bInVirtual).SupportArts[InIndex].Id;
}

uint8 GfDataObjBlade::GetBladeSupportArtsRev(bool bInVirtual, uint32 InIndex) const
{
	return GetBladeData(bInVirtual).SupportArts[InIndex].Rev;
}

uint32 GfDataObjBlade::GetBladeSkillId(bool bInVirtual, uint32 InIndex) const
{
	return GetBladeData(bInVirtual).Skills[InIndex].Id;
}

uint8 GfDataObjBlade::GetBladeSkillLevel(bool bInVirtual, uint32 InIndex) const
{
	return GetBladeData(bInVirtual).Skills[InIndex].Level;
}

uint32 GfDataObjBlade::GetBladeFieldSkillId(bool bInVirtual, uint32 InIndex) const
{
	return GetBladeData(bInVirtual).FieldSkills[InIndex].Id;
}

uint8 GfDataObjBlade::GetBladeFieldSkillLevel(bool bInVirtual, uint32 InIndex) const
{
	return GetBladeData(bInVirtual).FieldSkills[InIndex].Level;
}

uint32 GfDataObjBlade::GetPersonality() const
{
	return GfDataBlade::GetPersonality(BladeId);
}

uint32 GfDataObjBlade::GetCoolTime() const
{
	return GfDataBlade::GetCoolTime(BladeId);
}

ui::Str GfDataObjBlade::GetName() const
{
	return GfDataBlade::GetName(BladeId);
}

const char* GfDataObjBlade::GetModelResourceName() const
{
	return GfDataBlade::GetModelResourceName(BladeId);
}

const char* GfDataObjBlade::GetMotionResourceName() const
{
	return GfDataBlade::GetMotionResourceName(BladeId);
}

const char* GfDataObjBlade::GetEffectResourceName() const
{
	return GfDataBlade::GetEffectResourceName(BladeId);
}

const char* GfDataObjBlade::GetCenterBoneName() const
{
	return GfDataBlade::GetCenterBoneName(BladeId);
}

const char* GfDataObjBlade::GetCameraBoneName() const
{
	return GfDataBlade::GetCameraBoneName(BladeId);
}

const char* GfDataObjBlade::GetVoice() const
{
	return GfDataBlade::GetVoice(BladeId);
}

bool GfDataObjBlade::IsDispInitialExtraPart(uint32 InIndex) const
{
	if (InIndex >= GF_BLADE_EXTRA_PART_MAX)
	{
		return false;
	}

	return GfDataBlade::IsExtraPart(GetBladeData(false), InIndex);
}

bool GfDataObjBlade::IsEnableTarget() const
{
	return false;
}

GfEyeRotationType GfDataObjBlade::GetEyeRotationType() const
{
	return GfDataBlade::GetEyeRotationType(BladeId);
}

GfFootstepType GfDataObjBlade::GetFootstepType() const
{
	return GfDataBlade::GetFootstepType(BladeId);
}

uint32 GfDataObjBlade::GetFootstepEffectId() const
{
	return GfDataBlade::GetFootstepEffectId(BladeId);
}

uint32 GfDataObjBlade::GetMenuOffsetId() const
{
	return GfDataBlade::GetMenuOffsetId(BladeId);
}

uint32 GfDataObjBlade::GetFaceIconId() const
{
	return GfDataBlade::GetFaceIconId(BladeId);
}

uint16 GfDataObjBlade::GetChestHeight() const
{
	return GfDataBlade::GetChestHeight(BladeId);
}

uint16 GfDataObjBlade::GetLandingHeight() const
{
	return GfDataBlade::GetLandingHeight(BladeId);
}

void GfDataObjBlade::SetVirtualWeaponItemId(uint32 InItemId, uint32 InBladeSlot)
{
	SetupVirtualData();

	BladeData->WeaponItemId = InItemId;
}

void GfDataObjBlade::SetVirtualWeaponChipItemId(uint32 InItemId)
{
	SetupVirtualData();

	if (uint32 WeaponItemId = GfDataBlade::GetChipWeapon(BladeId, InItemId))
	{
		VirtualBladeData->WeaponItemId = WeaponItemId;
	}
}

void GfDataObjBlade::SetVirtualOrbItemId(uint32 InSlot, uint32 InItemId)
{
	SetupVirtualData();

	BladeData->OrbItemIds[InSlot] = InItemId;
}

void GfDataObjBlade::SetupVirtualData()
{
	if (not VirtualBladeData)
	{
		VirtualBladeData = mm::New<GfBladeData>(MM_TAG_ALLOC(GfMem_Program), *BladeData);
		BladeData = VirtualBladeData;
	}
}

GfBladeData& GfDataObjBlade::GetBladeData(bool bInVirtual) const
{
	if (bInVirtual)
	{
		return *BladeData;
	}
	else
	{
		return GfDataBlade::GetBladeData(BladeId);
	}
}
