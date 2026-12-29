#include "GfDataObjDriver.h"

#include "GfBdat_ITM_PcWpn.h"
#include "GfDataBlade.h"
#include "GfDataDriver.h"
#include "GfDataItem.h"
#include "GfDataObjAcc.h"
#include "GfEventManager.h"
#include "GfMomoManager.h"
#include "GfObjAcc.h"
#include "GfObjSetup.h"
#include "GfObjSetupDriver.h"
#include "GfObjUtil.h"
#include "GfSaveData.h"

#include "ui/Str.h"

GfDataObjDriver::GfDataObjDriver(GfObjHandle InObjHandle)
{
	ObjHandle = InObjHandle;

	GfObjAcc ObjAcc(InObjHandle);

	DriverId = ObjAcc.GetId();

	if (DriverId)
	{
		DriverData = &GfDataDriver::GetDriverData(DriverId);
	}
}

GfDataObjDriver::GfDataObjDriver(uint32 InObjId)
{
	DriverId = InObjId;

	if (DriverId)
	{
		DriverData = &GfDataDriver::GetDriverData(DriverId);
	}
}

GfDataObjDriver::~GfDataObjDriver()
{
	mm::SafeDelete(GfMem_Program, VirtualDriverData);
}

bool GfDataObjDriver::IsValid() const
{
	return DriverData and DriverData->Id;
}

bool GfDataObjDriver::IsVirtual() const
{
	return VirtualDriverData != nullptr;
}

void GfDataObjDriver::SetMenuParam()
{
	bMenu = true;
}

uint32 GfDataObjDriver::GetId() const
{
	return DriverId;
}

GfObjType GfDataObjDriver::GetType() const
{
	return GfObjType_Driver;
}

GfGender GfDataObjDriver::GetGender() const
{
	return GfDataDriver::GetGender(DriverId);
}

GfAttribute GfDataObjDriver::GetAttribute(bool bInVirtual, uint32 InBladeSlot) const
{
	if (InBladeSlot == NO_INDEX)
	{
		InBladeSlot = GetActiveBladeSlot(bInVirtual);
	}

	uint32 BladeId = 0;

	if (InBladeSlot != NO_INDEX)
	{
		BladeId = GfDataDriver::GetBladeId(GetDriverData(bInVirtual), InBladeSlot);
	}

	if (InBladeSlot != GF_DRIVER_BLADE_SLOT_MOMO)
	{
		BladeId = GfMomoManager::GetCurrentBladeId(BladeId);
	}

	return GfDataBlade::GetAttribute(BladeId);
}

uint32 GfDataObjDriver::GetBladeId(bool bInVirtual, uint32 InBladeSlot) const
{
	if (InBladeSlot != NO_INDEX)
	{
		return GfDataDriver::GetBladeId(*DriverData, InBladeSlot);
	}

	uint32 BladeSlot = GetActiveBladeSlot(bInVirtual);

	if (BladeSlot == NO_INDEX)
	{
		return 0;
	}

	return GfDataDriver::GetBladeId(GetDriverData(bInVirtual), BladeSlot);
}

uint32 GfDataObjDriver::GetWeaponItemId(bool bInVirtual, uint32 InBladeSlot) const
{
	if (InBladeSlot == NO_INDEX)
	{
		InBladeSlot = GetActiveBladeSlot(bInVirtual);
	}

	uint32 BladeId = GetBladeId(bInVirtual, InBladeSlot);

	if (not BladeId)
	{
		return 0;
	}

	const GfBladeData& BladeData = GfDataBlade::GetBladeData(BladeId);

	if (not BladeData.Id)
	{
		return 0;
	}

	if (bInVirtual and VirtualWeaponItemIds[InBladeSlot])
	{
		return VirtualWeaponItemIds[InBladeSlot];
	}

	return BladeData.WeaponItemId;
}

uint32 GfDataObjDriver::GetWeaponTypeId(bool bInVirtual, uint32 InBladeSlot) const
{
	uint32 BladeId = GetBladeId(bInVirtual, InBladeSlot);

	if (not BladeId)
	{
		return 0;
	}

	const GfBladeData& BladeData = GfDataBlade::GetBladeData(BladeId);

	if (not BladeData.Id)
	{
		return 0;
	}

	return BladeData.WeaponTypeId;
}

uint32 GfDataObjDriver::GetAccessoryItemId(bool bInVirtual, uint32 InSlot) const
{
	return GfDataDriver::GetAccessoryItemId(GetDriverData(bInVirtual), InSlot);
}

uint32 GfDataObjDriver::GetActiveBladeSlot(bool bInVirtual) const
{
	return GfDataDriver::GetActiveBladeSlot(GetDriverData(bInVirtual));
}

void GfDataObjDriver::SetActiveBladeSlot(uint32 InBladeSlot) const
{
	if (InBladeSlot != NO_INDEX and GetBladeId(false, InBladeSlot))
	{
		uint32 PrevBladeSlot = GfDataDriver::GetActiveBladeSlot(*DriverData);

		if (PrevBladeSlot != NO_INDEX)
		{
			GfDataDriver::SetActiveBladeSlot(DriverData->Id, PrevBladeSlot, false);
		}

		GfDataDriver::SetActiveBladeSlot(DriverData->Id, InBladeSlot, true);
		GfEventManager::CallBladeChange(ObjHandle, PrevBladeSlot, InBladeSlot);
	}
}

uint32 GfDataObjDriver::GetHp() const
{
	return GfObjUtil::GetHp(ObjHandle);
}

uint32 GfDataObjDriver::GetLevel(bool bInVirtual) const
{
	return mm::Math::Min(GfDataDriver::GetLevel(GetDriverData(bInVirtual)), 99);
}

uint32 GfDataObjDriver::GetHpMax(bool bInVirtual) const
{
	const GfDriverData& DriverData = GetDriverData(bInVirtual);

	uint32 HpMax = GfDataDriver::GetEnhanceValue(DriverData.BaseHpMax, DriverData, GfEnhanceEffectId_MaxHPBoost, GfEnhanceEffectId_MaxHPUp);
	uint32 HpMaxRev = GfDataDriver::GetHpMaxRev(DriverData);

	return mm::Math::Min(HpMax + mm::Math::Trunc(HpMax * (HpMaxRev / 100.0f)), GF_DRIVER_HP_MAX);
}

uint32 GfDataObjDriver::GetStrength(bool bInVirtual) const
{
	const GfDriverData& DriverData = GetDriverData(bInVirtual);

	uint32 Strength = GfDataDriver::GetEnhanceValue(DriverData.BaseStrength, DriverData, GfEnhanceEffectId_StrengthBoost, GfEnhanceEffectId_StrengthUp);
	uint32 StrengthRev = GfDataDriver::GetStrengthRev(DriverData);

	return mm::Math::Min(Strength + mm::Math::Trunc(Strength * (StrengthRev / 100.0f)), GF_DRIVER_STR_MAX);
}

uint32 GfDataObjDriver::GetEther(bool bInVirtual) const
{
	const GfDriverData& DriverData = GetDriverData(bInVirtual);

	uint32 Ether = GfDataDriver::GetEnhanceValue(DriverData.BaseEther, DriverData, GfEnhanceEffectId_EtherBoost, GfEnhanceEffectId_EtherUp);
	uint32 EtherRev = GfDataDriver::GetEtherRev(DriverData);

	return mm::Math::Min(Ether + mm::Math::Trunc(Ether * (EtherRev / 100.0f)), GF_DRIVER_ETH_MAX);
}

uint32 GfDataObjDriver::GetDexterity(bool bInVirtual) const
{
	const GfDriverData& DriverData = GetDriverData(bInVirtual);

	uint32 Dexterity = GfDataDriver::GetEnhanceValue(DriverData.BaseDexterity, DriverData, GfEnhanceEffectId_DexterityBoost, GfEnhanceEffectId_DexterityUp);
	uint32 DexterityRev = GfDataDriver::GetDexterityRev(DriverData);

	return mm::Math::Min(Dexterity + mm::Math::Trunc(Dexterity * (DexterityRev / 100.0f)), GF_DRIVER_DEX_MAX);
}

uint32 GfDataObjDriver::GetAgility(bool bInVirtual) const
{
	const GfDriverData& DriverData = GetDriverData(bInVirtual);

	uint32 Agility = GfDataDriver::GetEnhanceValue(DriverData.BaseAgility, DriverData, GfEnhanceEffectId_AgilityBoost, GfEnhanceEffectId_AgilityUp);
	uint32 AgilityRev = GfDataDriver::GetAgilityRev(DriverData);

	return mm::Math::Min(Agility + mm::Math::Trunc(Agility * (AgilityRev / 100.0f)), GF_DRIVER_AGI_MAX);
}

uint32 GfDataObjDriver::GetLuck(bool bInVirtual) const
{
	const GfDriverData& DriverData = GetDriverData(bInVirtual);

	uint32 Luck = GfDataDriver::GetEnhanceValue(DriverData.BaseLuck, DriverData, GfEnhanceEffectId_LuckBoost, GfEnhanceEffectId_LuckUp);
	uint32 LuckRev = GfDataDriver::GetLuckRev(DriverData);

	return mm::Math::Min(Luck + mm::Math::Trunc(Luck * (LuckRev / 100.0f)), GF_DRIVER_LUK_MAX);
}

uint32 GfDataObjDriver::GetPhysicalArmor(bool bInVirtual) const
{
	uint32 PhysicalArmor = GetDriverData(bInVirtual).PhysicalArmor;

	if (uint32 BladeId = GetCurrentBladeId(bInVirtual))
	{
		GfDataObjAcc BladeDataAcc(GfObjType_Blade, BladeId);
		uint32 ActiveBladeSlot = GetActiveBladeSlot(bInVirtual);

		if (ActiveBladeSlot != NO_INDEX and VirtualWeaponItemIds[ActiveBladeSlot])
		{
			BladeDataAcc.SetVirtualWeaponItemId(VirtualWeaponItemIds[ActiveBladeSlot], ActiveBladeSlot);
		}

		PhysicalArmor = mm::Math::Min(PhysicalArmor + BladeDataAcc.GetPhysicalArmor(bInVirtual), 100);
	}

	return PhysicalArmor;
}

uint32 GfDataObjDriver::GetEtherArmor(bool bInVirtual) const
{
	uint32 EtherArmor = GetDriverData(bInVirtual).EtherArmor;

	if (uint32 BladeId = GetCurrentBladeId(bInVirtual))
	{
		GfDataObjAcc BladeDataAcc(GfObjType_Blade, BladeId);
		uint32 ActiveBladeSlot = GetActiveBladeSlot(bInVirtual);

		if (ActiveBladeSlot != NO_INDEX and VirtualWeaponItemIds[ActiveBladeSlot])
		{
			BladeDataAcc.SetVirtualWeaponItemId(VirtualWeaponItemIds[ActiveBladeSlot], ActiveBladeSlot);
		}

		EtherArmor = mm::Math::Min(EtherArmor + BladeDataAcc.GetEtherArmor(bInVirtual), 100);
	}

	return EtherArmor;
}

uint32 GfDataObjDriver::GetCriticalRate(bool bInVirtual) const
{
	uint32 CriticalRate = GetDriverData(bInVirtual).CriticalRate;

	if (uint32 BladeId = GetCurrentBladeId(bInVirtual))
	{
		GfDataObjAcc BladeDataAcc(GfObjType_Blade, BladeId);
		uint32 ActiveBladeSlot = GetActiveBladeSlot(bInVirtual);

		if (ActiveBladeSlot != NO_INDEX and VirtualWeaponItemIds[ActiveBladeSlot])
		{
			BladeDataAcc.SetVirtualWeaponItemId(VirtualWeaponItemIds[ActiveBladeSlot], ActiveBladeSlot);
		}

		CriticalRate = mm::Math::Min(CriticalRate + BladeDataAcc.GetCriticalRate(bInVirtual), 100);
	}

	return CriticalRate;
}

uint32 GfDataObjDriver::GetGuardRate(bool bInVirtual) const
{
	uint32 GuardRate = GetDriverData(bInVirtual).GuardRate;

	if (uint32 BladeId = GetCurrentBladeId(bInVirtual))
	{
		GfDataObjAcc BladeDataAcc(GfObjType_Blade, BladeId);
		uint32 ActiveBladeSlot = GetActiveBladeSlot(bInVirtual);

		if (ActiveBladeSlot != NO_INDEX and VirtualWeaponItemIds[ActiveBladeSlot])
		{
			BladeDataAcc.SetVirtualWeaponItemId(VirtualWeaponItemIds[ActiveBladeSlot], ActiveBladeSlot);
		}

		GuardRate = mm::Math::Min(GuardRate + BladeDataAcc.GetGuardRate(bInVirtual), 100);
	}

	return GuardRate;
}

uint32 GfDataObjDriver::GetAutoAttackDamageMin(bool bInVirtual) const
{
	if (uint32 BladeId = GetCurrentBladeId(bInVirtual))
	{
		GfDataObjAcc BladeDataAcc(GfObjType_Blade, BladeId);

		if (BladeDataAcc.IsValid())
		{
			return GetStrength(bInVirtual) + BladeDataAcc.GetAutoAttackDamageMin(bInVirtual);
		}
	}

	return 0;
}

uint32 GfDataObjDriver::GetAutoAttackDamageMax(bool bInVirtual) const
{
	if (uint32 BladeId = GetCurrentBladeId(bInVirtual))
	{
		GfDataObjAcc BladeDataAcc(GfObjType_Blade, BladeId);

		if (BladeDataAcc.IsValid())
		{
			return GetStrength(bInVirtual) + BladeDataAcc.GetAutoAttackDamageMax(bInVirtual);
		}
	}

	return 0;
}

int32 GfDataObjDriver::GetAutoHate(bool bInVirtual) const
{
	if (uint32 BladeId = GetCurrentBladeId(bInVirtual))
	{
		GfDataObjAcc BladeDataAcc(GfObjType_Blade, BladeId);

		if (BladeDataAcc.IsValid())
		{
			return BladeDataAcc.GetAutoHate();
		}
	}

	return 0;
}

int32 GfDataObjDriver::GetArtsHate(bool bInVirtual) const
{
	if (uint32 BladeId = GetCurrentBladeId(bInVirtual))
	{
		GfDataObjAcc BladeDataAcc(GfObjType_Blade, BladeId);

		if (BladeDataAcc.IsValid())
		{
			return BladeDataAcc.GetArtsHate();
		}
	}

	return 0;
}

uint32 GfDataObjDriver::GetWeaponDamage(bool bInVirtual) const
{
	if (uint32 WeaponItemId = GetCurrentWeaponItemId(bInVirtual))
	{
		return ITM_PcWpn_Damage(WeaponItemId);
	}

	return 0;
}

uint32 GfDataObjDriver::GetWeaponStability(bool bInVirtual) const
{
	if (uint32 WeaponItemId = GetCurrentWeaponItemId(bInVirtual))
	{
		return ITM_PcWpn_Stability(WeaponItemId);
	}

	return 0;
}

uint32 GfDataObjDriver::GetDriverArtsId(uint32 InWeaponTypeId, uint32 InIndex) const
{
	return GfDataDriver::GetWeaponData(DriverId, InWeaponTypeId).ArtsIds[InIndex];
}

void GfDataObjDriver::SetDriverArtsId(uint32 InWeaponTypeId, uint32 InIndex, uint32 InId) const
{
	GfDriverWeaponData& DriverWeaponData = GfDataDriver::GetWeaponData(DriverId, InWeaponTypeId);

	if (InId)
	{
		for (uint32 i = 0; i < GF_DRIVER_ARTS_MAX; ++i)
		{
			if (DriverWeaponData.ArtsIds[i] == InId)
			{
				return;
			}
		}
	}

	if (InIndex == NO_INDEX)
	{
		for (uint32 i = 0; i < GF_DRIVER_ARTS_MAX; ++i)
		{
			if (not DriverWeaponData.ArtsIds[i])
			{
				InIndex = i;

				break;
			}
		}
	}

	if (InIndex == NO_INDEX)
	{
		return;
	}

	DriverWeaponData.ArtsIds[InIndex] = InId;
}

uint32 GfDataObjDriver::GetDriverArtsLevel(uint32 InArtsId) const
{
	return GfDataDriver::GetArtsLevel(DriverId, InArtsId);
}

void GfDataObjDriver::SetDriverArtsLevel(uint32 InArtsId, uint32 InLevel) const
{
	GfDataDriver::SetArtsLevel(DriverId, InArtsId, InLevel);
}

uint32 GfDataObjDriver::GetClass(bool bInVirtual) const
{
	return GfDataDriver::GetClass(GetDriverData(bInVirtual));
}

uint32 GfDataObjDriver::GetBladeArtsId(bool bInVirtual, uint32 InIndex) const
{
	if (uint32 BladeId = GetCurrentBladeId(bInVirtual))
	{
		GfDataObjAcc BladeDataAcc(GfObjType_Blade, BladeId);

		return BladeDataAcc.GetBladeArtsId(InIndex);
	}

	return 0;
}

uint32 GfDataObjDriver::GetBladeArtsEnhance(bool bInVirtual, uint32 InSlot) const
{
	if (uint32 BladeId = GetCurrentBladeId(bInVirtual))
	{
		GfDataObjAcc BladeDataAcc(GfObjType_Blade, BladeId);

		return BladeDataAcc.GetBladeArtsEnhance(InSlot);
	}

	return 0;
}

uint8 GfDataObjDriver::GetBladeArtsLevel(bool bInVirtual, uint32 InIndex) const
{
	if (uint32 BladeId = GetCurrentBladeId(bInVirtual))
	{
		GfDataObjAcc BladeDataAcc(GfObjType_Blade, BladeId);

		return BladeDataAcc.GetBladeArtsLevel(InIndex);
	}

	return 0;
}

uint8 GfDataObjDriver::GetBladeArtsRev(bool bInVirtual, uint32 InIndex) const
{
	if (uint32 BladeId = GetCurrentBladeId(bInVirtual))
	{
		GfDataObjAcc BladeDataAcc(GfObjType_Blade, BladeId);

		return BladeDataAcc.GetBladeArtsRev(InIndex);
	}

	return 0;
}

uint32 GfDataObjDriver::GetBladeArtsExId(bool bInVirtual) const
{
	if (uint32 BladeId = GetCurrentBladeId(bInVirtual))
	{
		GfDataObjAcc BladeDataAcc(GfObjType_Blade, BladeId);

		return BladeDataAcc.GetBladeArtsExId();
	}

	return 0;
}

uint8 GfDataObjDriver::GetBladeArtsExRev(bool bInVirtual) const
{
	if (uint32 BladeId = GetCurrentBladeId(bInVirtual))
	{
		GfDataObjAcc BladeDataAcc(GfObjType_Blade, BladeId);

		return BladeDataAcc.GetBladeArtsExRev();
	}

	return 0;
}

uint32 GfDataObjDriver::GetBladeArtsEx2Id(bool bInVirtual) const
{
	if (uint32 BladeId = GetCurrentBladeId(bInVirtual))
	{
		GfDataObjAcc BladeDataAcc(GfObjType_Blade, BladeId);

		return BladeDataAcc.GetBladeArtsEx2Id();
	}

	return 0;
}

uint8 GfDataObjDriver::GetBladeArtsEx2Rev(bool bInVirtual) const
{
	if (uint32 BladeId = GetCurrentBladeId(bInVirtual))
	{
		GfDataObjAcc BladeDataAcc(GfObjType_Blade, BladeId);

		return BladeDataAcc.GetBladeArtsEx2Rev();
	}

	return 0;
}

uint32 GfDataObjDriver::GetBladeSupportArtsId(bool bInVirtual, uint32 InIndex) const
{
	if (uint32 BladeId = GetCurrentBladeId(bInVirtual))
	{
		GfDataObjAcc BladeDataAcc(GfObjType_Blade, BladeId);

		return BladeDataAcc.GetBladeSupportArtsId(InIndex);
	}

	return 0;
}

uint8 GfDataObjDriver::GetBladeSupportArtsRev(bool bInVirtual, uint32 InIndex) const
{
	if (uint32 BladeId = GetCurrentBladeId(bInVirtual))
	{
		GfDataObjAcc BladeDataAcc(GfObjType_Blade, BladeId);

		return BladeDataAcc.GetBladeSupportArtsRev(InIndex);
	}

	return 0;
}

uint32 GfDataObjDriver::GetBladeSkillId(bool bInVirtual, uint32 InIndex) const
{
	if (uint32 BladeId = GetCurrentBladeId(bInVirtual))
	{
		GfDataObjAcc BladeDataAcc(GfObjType_Blade, BladeId);

		return BladeDataAcc.GetBladeSkillId(InIndex);
	}
	else
	{
		return 0;
	}
}

uint8 GfDataObjDriver::GetBladeSkillLevel(bool bInVirtual, uint32 InIndex) const
{
	if (uint32 BladeId = GetCurrentBladeId(bInVirtual))
	{
		GfDataObjAcc BladeDataAcc(GfObjType_Blade, BladeId);

		return BladeDataAcc.GetBladeSkillLevel(InIndex);
	}

	return 0;
}

uint32 GfDataObjDriver::GetBladeFieldSkillId(bool bInVirtual, uint32 InIndex) const
{
	if (uint32 BladeId = GetCurrentBladeId(bInVirtual))
	{
		GfDataObjAcc BladeDataAcc(GfObjType_Blade, BladeId);

		return BladeDataAcc.GetBladeFieldSkillId(InIndex);
	}

	return 0;
}

uint8 GfDataObjDriver::GetBladeFieldSkillLevel(bool bInVirtual, uint32 InIndex) const
{
	if (uint32 BladeId = GetCurrentBladeId(bInVirtual))
	{
		GfDataObjAcc BladeDataAcc(GfObjType_Blade, BladeId);

		return BladeDataAcc.GetBladeFieldSkillLevel(InIndex);
	}

	return 0;
}

ui::Str GfDataObjDriver::GetName() const
{
	return GfDataDriver::GetName(DriverId);
}

const char* GfDataObjDriver::GetModelResourceName() const
{
	return GfDataDriver::GetModelResourceName(DriverId);
}

const char* GfDataObjDriver::GetMotionResourceName() const
{
	return GfDataDriver::GetMotionResourceName(DriverId);
}

const char* GfDataObjDriver::GetEffectResourceName() const
{
	return GfDataDriver::GetEffectResourceName(DriverId);
}

const char* GfDataObjDriver::GetCenterBoneName() const
{
	return GfDataDriver::GetCenterBoneName(DriverId);
}

const char* GfDataObjDriver::GetCameraBoneName() const
{
	return GfDataDriver::GetCameraBoneName(DriverId);
}

const char* GfDataObjDriver::GetVoice() const
{
	return GfDataDriver::GetVoice(*DriverData);
}

bool GfDataObjDriver::IsScenarioMask() const
{
	return GfDataDriver::IsScenarioMask(DriverId);
}

GfEyeRotationType GfDataObjDriver::GetEyeRotationType() const
{
	return GfDataDriver::GetEyeRotationType(DriverId);
}

GfFootstepType GfDataObjDriver::GetFootstepType() const
{
	return GfDataDriver::GetFootstepType(DriverId);
}

uint32 GfDataObjDriver::GetFootstepEffectId() const
{
	return GfDataDriver::GetFootstepEffectId(DriverId);
}

uint32 GfDataObjDriver::GetMenuOffsetId() const
{
	return GfDataDriver::GetMenuOffsetId(DriverId);
}

uint32 GfDataObjDriver::GetFaceIconId() const
{
	return GfDataDriver::GetFaceIconId(DriverId);
}

uint16 GfDataObjDriver::GetChestHeight() const
{
	return GfDataDriver::GetChestHeight(DriverId);
}

uint16 GfDataObjDriver::GetLandingHeight() const
{
	return GfDataDriver::GetLandingHeight(DriverId);
}

void GfDataObjDriver::SetVirtualLevel(uint32 InLevel)
{
	SetupVirtualData();

	GfDataDriver::SetLevel(GetDriverData(true), InLevel);
}

void GfDataObjDriver::SetVirtualBladeId(uint32 InBladeId, uint32 InBladeSlot)
{
	SetupVirtualData();

	InBladeSlot = GfDataDriver::GetRuleBladeSlot(DriverId, InBladeId, InBladeSlot);

	uint32 BladeSlotCount = GfDataDriver::GetBladeSlotCount(*DriverData);

	for (uint32 i = 0; i < BladeSlotCount; ++i)
	{
		if (GetBladeId(true, i) == InBladeId)
		{
			DriverData->BladeIds[i] = 0;

			break;
		}
	}

	DriverData->BladeIds[InBladeSlot] = InBladeId;

	if (DriverData->ActiveBladeSlot == NO_INDEX)
	{
		DriverData->ActiveBladeSlot = InBladeSlot;
	}

	bool bHomuraHikari = false;

	for (uint32 i = 0; i < GF_DRIVER_BLADE_SLOT_MAX; ++i)
	{
		if (DriverData->BladeIds[i] == GfBladeId_Homura)
		{
			bHomuraHikari = true;

			break;
		}
		else if (DriverData->BladeIds[i] == GfBladeId_Hikari)
		{
			DriverData->BladeIds[i] = GfBladeId_Homura;

			bHomuraHikari = true;

			break;
		}
	}

	if (bHomuraHikari)
	{
		DriverData->BladeIds[GF_DRIVER_BLADE_SLOT_HIKARI] = GfBladeId_Hikari;
		DriverData->BladeIds[GF_DRIVER_BLADE_SLOT_PNEUMA] = GfBladeId_Pneuma;
	}
	else
	{
		DriverData->BladeIds[GF_DRIVER_BLADE_SLOT_HIKARI] = 0;
		DriverData->BladeIds[GF_DRIVER_BLADE_SLOT_PNEUMA] = 0;
	}
}

void GfDataObjDriver::SetVirtualWeaponItemId(uint32 InWeaponItemId, uint32 InBladeSlot)
{
	SetupVirtualData();

	if (InBladeSlot == NO_INDEX)
	{
		InBladeSlot = GetActiveBladeSlot(false);
	}

	if (InBladeSlot != NO_INDEX)
	{
		VirtualWeaponItemIds[InBladeSlot] = InWeaponItemId;
	}
}

void GfDataObjDriver::SetVirtualAccessoryItemId(uint32 InSlot, uint32 InItemId)
{
	SetupVirtualData();

	if (GfDataItem::GetItemType(InItemId) == GfItemType_Accessory)
	{
		GfDataDriver::SetAccessoryItemId(*DriverData, InSlot, InItemId);
	}
}

void GfDataObjDriver::SetupVirtualData()
{
	if (not VirtualDriverData)
	{
		VirtualDriverData = mm::New<GfDriverData>(MM_TAG_ALLOC(GfMem_Program), *DriverData);
		DriverData = VirtualDriverData;
	}
}

uint32 GfDataObjDriver::GetCurrentBladeId(bool bInVirtual) const
{
	return GfMomoManager::GetCurrentBladeId(GetBladeId(bInVirtual, NO_INDEX));
}

uint32 GfDataObjDriver::GetCurrentWeaponItemId(bool bInVirtual) const
{
	uint32 BladeId = GetCurrentBladeId(bInVirtual);

	if (not GfMomoManager::IsMomo(BladeId))
	{
		return GetWeaponItemId(bInVirtual, NO_INDEX);
	}

	if (bInVirtual)
	{
		if (uint32 WeaponItemId = VirtualWeaponItemIds[GetActiveBladeSlot(bInVirtual)])
		{
			return WeaponItemId;
		}
	}

	return GfDataBlade::GetWeaponItemId(BladeId);
}

GfDriverData& GfDataObjDriver::GetDriverData(bool bInVirtual) const
{
	if (bInVirtual)
	{
		return *DriverData;
	}
	else
	{
		return GfDataDriver::GetDriverData(DriverId);
	}
}
