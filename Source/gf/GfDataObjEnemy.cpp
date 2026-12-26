#include "GfDataObjEnemy.h"

#include "GfBdat_BTL_Grow.h"
#include "GfBdat_CHR_EnArrange.h"
#include "GfBdat_CHR_EnParam_Rev.h"
#include "GfBdat_RSC_En.h"
#include "GfDataBlade.h"
#include "GfDataEnemy.h"
#include "GfObjSetupEnemy.h"
#include "GfObjUtil.h"

#include "ui/Str.h"

GfDataObjEnemy::GfDataObjEnemy(GfObjHandle InObjHandle)
{
	ObjHandle = InObjHandle;
	EnemyData = GfObjUtil::GetSetupEnemy(InObjHandle)->EnemyData;
}

GfDataObjEnemy::GfDataObjEnemy(uint32 InObjId)
{
	GfDataEnemy::SetupEnemyData(VirtualEnemyData, InObjId, 1);

	EnemyData = &VirtualEnemyData;
}

bool GfDataObjEnemy::IsValid() const
{
	return EnemyData;
}

uint32 GfDataObjEnemy::GetId() const
{
	return EnemyData->ArrangeId;
}

GfObjType GfDataObjEnemy::GetType() const
{
	return GfObjType_Enemy;
}

GfAttribute GfDataObjEnemy::GetAttribute(bool bInVirtual, uint32 InBladeSlot) const
{
	if (uint32 BladeId = GfDataEnemy::GetEquipBladeId(EnemyData->ArrangeId))
	{
		if (uint32 BladeArrangeId = CHR_EnArrange_EnemyBladeID(EnemyData->ArrangeId))
		{
			if (GfAttribute Attribute = (GfAttribute)CHR_EnArrange_BladeAtr(BladeArrangeId))
			{
				return Attribute;
			}
		}

		return GfDataBlade::GetAttribute(BladeId);
	}
	else
	{
		if (GfAttribute Attribute = (GfAttribute)CHR_EnArrange_BladeAtr(EnemyData->ArrangeId))
		{
			return Attribute;
		}

		return (GfAttribute)EnemyData->Attribute;
	}
}

uint32 GfDataObjEnemy::GetGenusId() const
{
	return EnemyData->GenusId;
}

bool GfDataObjEnemy::IsGenusLink() const
{
	return EnemyData->Flags & GfEnemyDataFlag_GenusLink;
}

float GfDataObjEnemy::GetGenusLinkRadius() const
{
	return EnemyData->LinkRadius;
}

uint32 GfDataObjEnemy::GetBladeId(bool bInVirtual, uint32 InBladeSlot) const
{
	return GfDataEnemy::GetEquipBladeId(EnemyData->ArrangeId);
}

uint32 GfDataObjEnemy::GetWeaponItemId(bool bInVirtual, uint32 InBladeSlot) const
{
	MM_ASSERT(InBladeSlot < GF_DRIVER_BLADE_SLOT_MAX_WITH_RULE);

	return EnemyData->WeaponItemIds[InBladeSlot];
}

uint32 GfDataObjEnemy::GetWeaponTypeId(bool bInVirtual, uint32 InBladeSlot) const
{
	if (uint32 BladeId = GfDataEnemy::GetEquipBladeId(EnemyData->ArrangeId))
	{
		return GfDataBlade::GetWeaponTypeId(BladeId);
	}

	return 0;
}

uint32 GfDataObjEnemy::GetEnemyArrangeId() const
{
	return EnemyData->ArrangeId;
}

uint32 GfDataObjEnemy::GetEnemyParamId() const
{
	return EnemyData->ParamId;
}

uint32 GfDataObjEnemy::GetEnemyResourceId() const
{
	return EnemyData->ResourceId;
}

int32 GfDataObjEnemy::GetPhysicalResistance() const
{
	return EnemyData->PhysicalResistance;
}

int32 GfDataObjEnemy::GetEtherResistance() const
{
	return EnemyData->EtherResistance;
}

GfEnemyData* GfDataObjEnemy::GetEnemyData() const
{
	return EnemyData;
}

uint32 GfDataObjEnemy::GetHp() const
{
	if (ObjHandle)
	{
		return GfObjUtil::GetHp(ObjHandle);
	}
	else
	{
		return GetHpMax(false);
	}
}

uint32 GfDataObjEnemy::GetLevel(bool bInVirtual) const
{
	return mm::Math::Clamp(EnemyData->Level, 1, GF_ENEMY_LEVEL_MAX);
}

uint32 GfDataObjEnemy::GetLevelExp() const
{
	uint32 Exp = BTL_Grow_EnemyExp(GetLevel(false));

	return Exp * EnemyData->ExpRev / 100.0f;
}

uint32 GfDataObjEnemy::GetLevelWp() const
{
	uint32 Wp = BTL_Grow_EnemyWP(GetLevel(false));

	return Wp * CHR_EnArrange_WPRev(EnemyData->ArrangeId) / 100.0f;
}

uint32 GfDataObjEnemy::GetLevelSp() const
{
	uint32 Sp = BTL_Grow_EnemySP(GetLevel(false));

	return Sp * CHR_EnArrange_SPRev(EnemyData->ArrangeId) / 100.0f;
}

uint32 GfDataObjEnemy::GetLevelGold() const
{
	uint32 Gold = BTL_Grow_EnemyGold(GetLevel(false));

	return Gold * EnemyData->GoldRev / 100.0f;
}

uint32 GfDataObjEnemy::GetHpMax(bool bInVirtual) const
{
	float HpMax = GfDataEnemy::GetEnhanceValue(EnemyData->ArrangeId, EnemyData->HpMax, GfEnhanceEffectId_MaxHPBoost, GfEnhanceEffectId_MaxHPUp);

	if (uint32 BladeId = GfDataEnemy::GetEquipBladeId(EnemyData->ArrangeId))
	{
		HpMax += HpMax * (GfDataBlade::GetHpMaxRev(BladeId) / 100.0f);
	}

	if (EnemyData->ParamRevId)
	{
		if (uint32 HpMaxRev = CHR_EnParam_Rev_HpMaxRev(EnemyData->ParamRevId))
		{
			HpMax *= (HpMaxRev / 1000.0f);
		}
	}

	return mm::Math::Min(HpMax, 1000000000.0f);
}

uint32 GfDataObjEnemy::GetStrength(bool bInVirtual) const
{
	float Strength = GfDataEnemy::GetEnhanceValue(EnemyData->ArrangeId, EnemyData->Strength, GfEnhanceEffectId_StrengthBoost, GfEnhanceEffectId_StrengthUp);

	if (uint32 BladeId = GfDataEnemy::GetEquipBladeId(EnemyData->ArrangeId))
	{
		Strength += Strength * (GfDataBlade::GetStrengthRev(BladeId) / 100.0f);
	}

	if (EnemyData->ParamRevId)
	{
		if (uint32 StrengthRev = CHR_EnParam_Rev_StrengthRev(EnemyData->ParamRevId))
		{
			Strength *= (StrengthRev / 1000.f);
		}
	}

	Strength = mm::Math::Min(Strength, GF_ENEMY_STR_MAX);

	return mm::Math::Trunc(Strength);
}

uint32 GfDataObjEnemy::GetEther(bool bInVirtual) const
{
	float Ether = GfDataEnemy::GetEnhanceValue(EnemyData->ArrangeId, EnemyData->Ether, GfEnhanceEffectId_EtherBoost, GfEnhanceEffectId_EtherUp);

	if (uint32 BladeId = GfDataEnemy::GetEquipBladeId(EnemyData->ArrangeId))
	{
		Ether += Ether * (GfDataBlade::GetEtherRev(BladeId) / 100.0f);
	}

	if (EnemyData->ParamRevId)
	{
		if (uint32 EtherRev = CHR_EnParam_Rev_PowEtherRev(EnemyData->ParamRevId))
		{
			Ether *= (EtherRev / 1000.f);
		}
	}

	Ether = mm::Math::Min(Ether, GF_ENEMY_ETH_MAX);

	return mm::Math::Trunc(Ether);
}

uint32 GfDataObjEnemy::GetDexterity(bool bInVirtual) const
{
	float Dexterity = GfDataEnemy::GetEnhanceValue(EnemyData->ArrangeId, EnemyData->Dexterity, GfEnhanceEffectId_DexterityBoost, GfEnhanceEffectId_DexterityUp);

	if (uint32 BladeId = GfDataEnemy::GetEquipBladeId(EnemyData->ArrangeId))
	{
		Dexterity += Dexterity * (GfDataBlade::GetDexterityRev(BladeId) / 100.0f);
	}

	if (EnemyData->ParamRevId)
	{
		if (uint32 DexterityRev = CHR_EnParam_Rev_DexRev(EnemyData->ParamRevId))
		{
			Dexterity *= (DexterityRev / 1000.f);
		}
	}

	Dexterity = mm::Math::Min(Dexterity, GF_ENEMY_DEX_MAX);

	return mm::Math::Trunc(Dexterity);
}

uint32 GfDataObjEnemy::GetAgility(bool bInVirtual) const
{
	float Agility = GfDataEnemy::GetEnhanceValue(EnemyData->ArrangeId, EnemyData->Agility, GfEnhanceEffectId_AgilityBoost, GfEnhanceEffectId_AgilityUp);

	if (uint32 BladeId = GfDataEnemy::GetEquipBladeId(EnemyData->ArrangeId))
	{
		Agility += Agility * (GfDataBlade::GetAgilityRev(BladeId) / 100.0f);
	}

	if (EnemyData->ParamRevId)
	{
		if (uint32 AgilityRev = CHR_EnParam_Rev_AgilityRev(EnemyData->ParamRevId))
		{
			Agility *= (AgilityRev / 1000.f);
		}
	}

	Agility = mm::Math::Min(Agility, GF_ENEMY_AGI_MAX);

	return mm::Math::Trunc(Agility);
}

uint32 GfDataObjEnemy::GetLuck(bool bInVirtual) const
{
	float Luck = GfDataEnemy::GetEnhanceValue(EnemyData->ArrangeId, EnemyData->Luck, GfEnhanceEffectId_LuckBoost, GfEnhanceEffectId_LuckUp);

	if (uint32 BladeId = GfDataEnemy::GetEquipBladeId(EnemyData->ArrangeId))
	{
		Luck += Luck * (GfDataBlade::GetLuckRev(BladeId) / 100.0f);
	}

	if (EnemyData->ParamRevId)
	{
		if (uint32 LuckRev = CHR_EnParam_Rev_LuckRev(EnemyData->ParamRevId))
		{
			Luck *= (LuckRev / 1000.f);
		}
	}

	Luck = mm::Math::Min(Luck, GF_ENEMY_LUK_MAX);

	return mm::Math::Trunc(Luck);
}

ui::Str GfDataObjEnemy::GetName() const
{
	return GfDataEnemy::GetName(EnemyData->ArrangeId);
}

const char* GfDataObjEnemy::GetModelResourceName() const
{
	return RSC_En_Model(EnemyData->ResourceId);
}

const char* GfDataObjEnemy::GetMotionResourceName() const
{
	return RSC_En_Motion(EnemyData->ResourceId);
}

const char* GfDataObjEnemy::GetEffectResourceName() const
{
	return RSC_En_Comp_Eff(EnemyData->ResourceId);
}

const char* GfDataObjEnemy::GetCenterBoneName() const
{
	return RSC_En_CenterBone(EnemyData->ResourceId);
}

const char* GfDataObjEnemy::GetRotateBoneName() const
{
	return RSC_En_RotateBone(EnemyData->ResourceId);
}

const char* GfDataObjEnemy::GetCameraBoneName() const
{
	return RSC_En_CamBone(EnemyData->ResourceId);
}

const char* GfDataObjEnemy::GetVoice() const
{
	return GfDataEnemy::GetVoice(EnemyData->ResourceId);
}

bool GfDataObjEnemy::IsDispInitialExtraPart(uint32 InIndex) const
{
	if (mm::Bit::Test(EnemyData->ExtraPartDispBitmap, InIndex))
	{
		return true;
	}

	return GfDataEnemy::IsExtraPart(EnemyData->ResourceId, InIndex);
}

bool GfDataObjEnemy::IsHideInitialExtraPart(uint32 InIndex) const
{
	return GfDataEnemy::IsHideExtraPart(EnemyData->ResourceId, InIndex);
}

bool GfDataObjEnemy::IsEnableTarget() const
{
	if (CHR_EnArrange_BladeID(EnemyData->ArrangeId))
	{
		return false;
	}

	return not CHR_EnArrange_NoTarget(EnemyData->ArrangeId);
}

bool GfDataObjEnemy::IsNoCameraFade() const
{
	return EnemyData->Flags & GfEnemyDataFlag_NoCameraFade;
}

bool GfDataObjEnemy::IsDispDrawWeapon() const
{
	return EnemyData->Flags & GfEnemyDataFlag_WeaponDrawDisp;
}

GfEyeRotationType GfDataObjEnemy::GetEyeRotationType() const
{
	return (GfEyeRotationType)RSC_En_EyeRot(EnemyData->ResourceId);
}

GfFootstepType GfDataObjEnemy::GetFootstepType() const
{
	return (GfFootstepType)RSC_En_FootStep(EnemyData->ResourceId);
}

uint32 GfDataObjEnemy::GetFootstepEffectId() const
{
	return RSC_En_FootStepEffect(EnemyData->ResourceId);
}

uint32 GfDataObjEnemy::GetMenuOffsetId() const
{
	return RSC_En_offsetID(EnemyData->ResourceId);
}

uint16 GfDataObjEnemy::GetChestHeight() const
{
	return RSC_En_ChestHeight(EnemyData->ResourceId);
}
