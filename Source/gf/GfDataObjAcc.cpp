#include "GfDataObjAcc.h"

#include "GfDataObjBlade.h"
#include "GfDataObjDriver.h"
#include "GfDataObjDriverWeapon.h"
#include "GfDataObjEnemy.h"
#include "GfDataObjEnemyBlade.h"
#include "GfDataObjMob.h"
#include "GfDataObjNpc.h"
#include "GfMomoManager.h"
#include "GfObjUtil.h"
#include "IGfDataObj.h"

#include "mm/InlinePool.h"

#include "ui/Str.h"

union GfDataObjHolder
{
	GfDataObjDriver Driver;
	GfDataObjBlade Blade;
	GfDataObjEnemy Enemy;
	GfDataObjEnemyBlade EnemyBlade;
	GfDataObjNpc Npc;
	GfDataObjMob Mob;
	GfDataObjDriverWeapon DriverWeapon;

	GfDataObjHolder()
	{
	}

	~GfDataObjHolder()
	{
	}
};

static mm::InlinePool<GfDataObjHolder, 128, 0> DataObjPool;

GfDataObjAcc::GfDataObjAcc(const GfObjIdent& InObjIdent)
{
	if (InObjIdent.ObjHandle)
	{
		SetupObjHandle(InObjIdent.ObjHandle);
	}
	else
	{
		SetupObjId(InObjIdent.ObjType, InObjIdent.ObjId);
	}
}

GfDataObjAcc::GfDataObjAcc(GfObjHandle InObjHandle)
{
	SetupObjHandle(InObjHandle);
}

GfDataObjAcc::GfDataObjAcc(GfObjType InObjType, uint32 InObjId)
{
	SetupObjId(InObjType, InObjId);
}

GfDataObjAcc::~GfDataObjAcc()
{
	if (DataObj)
	{
		mm::Destruct(DataObj);

		DataObjPool.Free(mm::PtrCast<GfDataObjHolder>(DataObj));

		DataObj = nullptr;
	}
}

void GfDataObjAcc::SetupObjHandle(GfObjHandle InObjHandle)
{
	ObjHandle = InObjHandle;

	GfDataObjHolder* Holder = DataObjPool.Allocate();

	switch (GfObjUtil::GetType(InObjHandle))
	{
		case GfObjType_Driver:
		{
			DataObj = mm::Construct(&Holder->Driver, InObjHandle);

			break;
		}
		case GfObjType_Blade:
		{
			DataObj = mm::Construct(&Holder->Blade, InObjHandle);

			break;
		}
		case GfObjType_Enemy:
		{
			if (GfObjUtil::IsEnemyBlade(InObjHandle))
			{
				DataObj = mm::Construct(&Holder->EnemyBlade, InObjHandle);
			}
			else
			{
				DataObj = mm::Construct(&Holder->Enemy, InObjHandle);
			}

			break;
		}
		case GfObjType_Npc:
		{
			DataObj = mm::Construct(&Holder->Npc, InObjHandle);

			break;
		}
		case GfObjType_Mob:
		{
			DataObj = mm::Construct(&Holder->Mob, InObjHandle);

			break;
		}
		case GfObjType_DriverWeapon:
		{
			DataObj = mm::Construct(&Holder->DriverWeapon, InObjHandle);

			break;
		}
		default:
		{
			DataObjPool.Free(Holder);

			break;
		}
	}
}

void GfDataObjAcc::SetupObjId(GfObjType InObjType, uint32 InObjId)
{
	GfDataObjHolder* Holder = DataObjPool.Allocate();

	switch (InObjType)
	{
		case GfObjType_Driver:
			DataObj = mm::Construct(&Holder->Driver, InObjId);
			break;
		case GfObjType_Blade:
			DataObj = mm::Construct(&Holder->Blade, InObjId);
			break;
		case GfObjType_Enemy:
			DataObj = mm::Construct(&Holder->Enemy, InObjId);
			break;
		case GfObjType_Npc:
			DataObj = mm::Construct(&Holder->Npc, InObjId);
			break;
		case GfObjType_Mob:
			DataObj = mm::Construct(&Holder->Mob, InObjId);
			break;
		case GfObjType_DriverWeapon:
			DataObj = mm::Construct(&Holder->DriverWeapon, InObjId);
			break;
		default:
			DataObjPool.Free(Holder);
			break;
	}
}

void GfDataObjAcc::SetMenuParam()
{
	if (IsValid())
	{
		DataObj->SetMenuParam();
	}
}

bool GfDataObjAcc::IsValid() const
{
	return DataObj and DataObj->IsValid();
}

GfObjHandle GfDataObjAcc::GetObjHandle() const
{
	return ObjHandle;
}

GfObjType GfDataObjAcc::GetType() const
{
	if (IsValid())
	{
		return DataObj->GetType();
	}
	else
	{
		return GfObjType_None;
	}
}

uint32 GfDataObjAcc::GetId() const
{
	if (IsValid())
	{
		return DataObj->GetId();
	}
	else
	{
		return 0;
	}
}

GfGender GfDataObjAcc::GetGender() const
{
	if (IsValid())
	{
		return DataObj->GetGender();
	}
	else
	{
		return GfGender_None;
	}
}

GfAttribute GfDataObjAcc::GetAttribute(uint32 InBladeSlot, bool bInVirtual) const
{
	if (IsValid())
	{
		return DataObj->GetAttribute(bInVirtual, InBladeSlot);
	}
	else
	{
		return GfAttribute_None;
	}
}

uint32 GfDataObjAcc::GetGenusId() const
{
	if (IsValid())
	{
		return DataObj->GetGenusId();
	}
	else
	{
		return 0;
	}
}

bool GfDataObjAcc::IsGenusLink() const
{
	if (IsValid())
	{
		return DataObj->IsGenusLink();
	}
	else
	{
		return false;
	}
}

float GfDataObjAcc::GetGenusLinkRadius() const
{
	if (IsValid())
	{
		return DataObj->GetGenusLinkRadius();
	}
	else
	{
		return 0.0f;
	}
}

uint32 GfDataObjAcc::GetBladeId(uint32 InBladeSlot, bool bInVirtual) const
{
	if (IsValid())
	{
		return DataObj->GetBladeId(bInVirtual, InBladeSlot);
	}
	else
	{
		return 0;
	}
}

uint32 GfDataObjAcc::GetWeaponItemId(uint32 InBladeSlot, bool bInVirtual) const
{
	if (IsValid())
	{
		return DataObj->GetWeaponItemId(bInVirtual, InBladeSlot);
	}
	else
	{
		return 0;
	}
}

uint32 GfDataObjAcc::GetWeaponTypeId(uint32 InBladeSlot, bool bInVirtual) const
{
	if (IsValid())
	{
		return DataObj->GetWeaponTypeId(bInVirtual, InBladeSlot);
	}
	else
	{
		return 0;
	}
}

uint32 GfDataObjAcc::GetAccessoryItemId(uint32 InSlot, bool bInVirtual) const
{
	if (IsValid())
	{
		return DataObj->GetAccessoryItemId(bInVirtual, InSlot);
	}
	else
	{
		return 0;
	}
}

uint32 GfDataObjAcc::GetOrbItemId(uint32 InSlot, bool bInVirtual) const
{
	if (IsValid())
	{
		return DataObj->GetOrbItemId(bInVirtual, InSlot);
	}
	else
	{
		return 0;
	}
}

uint32 GfDataObjAcc::GetActiveBladeSlot(bool bInVirtual) const
{
	if (IsValid())
	{
		return DataObj->GetActiveBladeSlot(bInVirtual);
	}
	else
	{
		return NO_INDEX;
	}
}

uint32 GfDataObjAcc::GetCurrentBladeSlot(uint32 InBladeSlot) const
{
	if (InBladeSlot == GF_DRIVER_BLADE_SLOT_MOMO)
	{
		return InBladeSlot;
	}

	if (InBladeSlot == NO_INDEX)
	{
		InBladeSlot = GetActiveBladeSlot();
	}

	return GfMomoManager::GetCurrentBladeSlot(GetBladeId(InBladeSlot), InBladeSlot);
}

void GfDataObjAcc::SetActiveBladeSlot(uint32 InBladeSlot) const
{
	if (IsValid())
	{
		DataObj->SetActiveBladeSlot(InBladeSlot);
	}
}

uint32 GfDataObjAcc::GetEnemyArrangeId() const
{
	if (IsValid())
	{
		return DataObj->GetEnemyArrangeId();
	}
	else
	{
		return 0;
	}
}

uint32 GfDataObjAcc::GetEnemyParamId() const
{
	if (IsValid())
	{
		return DataObj->GetEnemyParamId();
	}
	else
	{
		return 0;
	}
}

uint32 GfDataObjAcc::GetEnemyResourceId() const
{
	if (IsValid())
	{
		return DataObj->GetEnemyResourceId();
	}
	else
	{
		return 0;
	}
}

int32 GfDataObjAcc::GetPhysicalResistance() const
{
	if (IsValid())
	{
		return DataObj->GetPhysicalResistance();
	}
	else
	{
		return 0;
	}
}

int32 GfDataObjAcc::GetEtherResistance() const
{
	if (IsValid())
	{
		return DataObj->GetEtherResistance();
	}
	else
	{
		return 0;
	}
}

GfEnemyData* GfDataObjAcc::GetEnemyData() const
{
	if (IsValid())
	{
		return DataObj->GetEnemyData();
	}
	else
	{
		return nullptr;
	}
}

uint32 GfDataObjAcc::GetHp() const
{
	if (IsValid())
	{
		return DataObj->GetHp();
	}
	else
	{
		return 0;
	}
}

uint32 GfDataObjAcc::GetLevel(bool bInVirtual) const
{
	if (IsValid())
	{
		return DataObj->GetLevel(bInVirtual);
	}
	else
	{
		return 0;
	}
}

uint32 GfDataObjAcc::GetLevelExp() const
{
	if (IsValid())
	{
		return DataObj->GetLevelExp();
	}
	else
	{
		return 0;
	}
}

uint32 GfDataObjAcc::GetLevelWp() const
{
	if (IsValid())
	{
		return DataObj->GetLevelWp();
	}
	else
	{
		return 0;
	}
}

uint32 GfDataObjAcc::GetLevelSp() const
{
	if (IsValid())
	{
		return DataObj->GetLevelSp();
	}
	else
	{
		return 0;
	}
}

uint32 GfDataObjAcc::GetLevelGold() const
{
	if (IsValid())
	{
		return DataObj->GetLevelGold();
	}
	else
	{
		return 0;
	}
}

uint32 GfDataObjAcc::GetHpMax(bool bInVirtual) const
{
	if (IsValid())
	{
		return DataObj->GetHpMax(bInVirtual);
	}
	else
	{
		return 0;
	}
}

uint32 GfDataObjAcc::GetStrength(bool bInVirtual) const
{
	if (IsValid())
	{
		return DataObj->GetStrength(bInVirtual);
	}
	else
	{
		return 0;
	}
}

uint32 GfDataObjAcc::GetEther(bool bInVirtual) const
{
	if (IsValid())
	{
		return DataObj->GetEther(bInVirtual);
	}
	else
	{
		return 0;
	}
}

uint32 GfDataObjAcc::GetDexterity(bool bInVirtual) const
{
	if (IsValid())
	{
		return DataObj->GetDexterity(bInVirtual);
	}
	else
	{
		return 0;
	}
}

uint32 GfDataObjAcc::GetAgility(bool bInVirtual) const
{
	if (IsValid())
	{
		return DataObj->GetAgility(bInVirtual);
	}
	else
	{
		return 0;
	}
}

uint32 GfDataObjAcc::GetLuck(bool bInVirtual) const
{
	if (IsValid())
	{
		return DataObj->GetLuck(bInVirtual);
	}
	else
	{
		return 0;
	}
}

uint32 GfDataObjAcc::GetPhysicalArmor(bool bInVirtual) const
{
	if (IsValid())
	{
		return DataObj->GetPhysicalArmor(bInVirtual);
	}
	else
	{
		return 0;
	}
}

uint32 GfDataObjAcc::GetEtherArmor(bool bInVirtual) const
{
	if (IsValid())
	{
		return DataObj->GetEtherArmor(bInVirtual);
	}
	else
	{
		return 0;
	}
}

uint32 GfDataObjAcc::GetCriticalRate(bool bInVirtual) const
{
	if (IsValid())
	{
		return DataObj->GetCriticalRate(bInVirtual);
	}
	else
	{
		return 0;
	}
}

uint32 GfDataObjAcc::GetGuardRate(bool bInVirtual) const
{
	if (IsValid())
	{
		return DataObj->GetGuardRate(bInVirtual);
	}
	else
	{
		return 0;
	}
}

uint32 GfDataObjAcc::GetAutoAttackDamageMin(bool bInVirtual) const
{
	if (IsValid())
	{
		return DataObj->GetAutoAttackDamageMin(bInVirtual);
	}
	else
	{
		return 0;
	}
}

uint32 GfDataObjAcc::GetAutoAttackDamageMax(bool bInVirtual) const
{
	if (IsValid())
	{
		return DataObj->GetAutoAttackDamageMax(bInVirtual);
	}
	else
	{
		return 0;
	}
}

int32 GfDataObjAcc::GetAutoHate(bool bInVirtual) const
{
	if (IsValid())
	{
		return DataObj->GetAutoHate(bInVirtual);
	}
	else
	{
		return 0;
	}
}

int32 GfDataObjAcc::GetArtsHate(bool bInVirtual) const
{
	if (IsValid())
	{
		return DataObj->GetArtsHate(bInVirtual);
	}
	else
	{
		return 0;
	}
}

uint32 GfDataObjAcc::GetWeaponDamage(bool bInVirtual) const
{
	if (IsValid())
	{
		return DataObj->GetWeaponDamage(bInVirtual);
	}
	else
	{
		return 0;
	}
}

uint32 GfDataObjAcc::GetWeaponStability(bool bInVirtual) const
{
	if (IsValid())
	{
		return DataObj->GetWeaponStability(bInVirtual);
	}
	else
	{
		return 0;
	}
}

uint32 GfDataObjAcc::GetDriverArtsId(uint32 InWeaponTypeId, uint32 InIndex)
{
	if (IsValid())
	{
		return DataObj->GetDriverArtsId(InWeaponTypeId, InIndex);
	}
	else
	{
		return 0;
	}
}

void GfDataObjAcc::SetDriverArtsId(uint32 InWeaponTypeId, uint32 InIndex, uint32 InId)
{
	if (IsValid())
	{
		DataObj->SetDriverArtsId(InWeaponTypeId, InIndex, InId);
	}
}

uint32 GfDataObjAcc::GetDriverArtsLevel(uint32 InArtsId)
{
	if (IsValid())
	{
		return DataObj->GetDriverArtsLevel(InArtsId);
	}
	else
	{
		return 0;
	}
}

void GfDataObjAcc::SetDriverArtsLevel(uint32 InArtsId, uint32 InLevel)
{
	if (IsValid())
	{
		DataObj->SetDriverArtsLevel(InArtsId, InLevel);
	}
}

uint32 GfDataObjAcc::GetClass(bool bInVirtual) const
{
	if (IsValid())
	{
		return DataObj->GetClass(bInVirtual);
	}
	else
	{
		return 0;
	}
}

uint32 GfDataObjAcc::GetBladePower(bool bInVirtual) const
{
	if (IsValid())
	{
		return DataObj->GetBladePower(bInVirtual);
	}
	else
	{
		return 0;
	}
}

uint32 GfDataObjAcc::GetBladeArtsId(uint32 InIndex, bool bInVirtual) const
{
	if (IsValid())
	{
		return DataObj->GetBladeArtsId(bInVirtual, InIndex);
	}
	else
	{
		return 0;
	}
}

uint32 GfDataObjAcc::GetBladeArtsEnhance(uint32 InSlot, bool bInVirtual) const
{
	if (IsValid())
	{
		return DataObj->GetBladeArtsEnhance(bInVirtual, InSlot);
	}
	else
	{
		return 0;
	}
}

uint8 GfDataObjAcc::GetBladeArtsLevel(uint32 InIndex, bool bInVirtual) const
{
	if (IsValid())
	{
		return DataObj->GetBladeArtsLevel(bInVirtual, InIndex);
	}
	else
	{
		return 0;
	}
}

uint8 GfDataObjAcc::GetBladeArtsRev(uint32 InIndex, bool bInVirtual) const
{
	if (IsValid())
	{
		return DataObj->GetBladeArtsRev(bInVirtual, InIndex);
	}
	else
	{
		return 100;
	}
}

uint32 GfDataObjAcc::GetBladeArtsExId(bool bInVirtual) const
{
	if (IsValid())
	{
		return DataObj->GetBladeArtsExId(bInVirtual);
	}
	else
	{
		return 0;
	}
}

uint8 GfDataObjAcc::GetBladeArtsExRev(bool bInVirtual) const
{
	if (IsValid())
	{
		return DataObj->GetBladeArtsExRev(bInVirtual);
	}
	else
	{
		return 100;
	}
}

uint32 GfDataObjAcc::GetBladeArtsEx2Id(bool bInVirtual) const
{
	if (IsValid())
	{
		return DataObj->GetBladeArtsEx2Id(bInVirtual);
	}
	else
	{
		return 0;
	}
}

uint8 GfDataObjAcc::GetBladeArtsEx2Rev(bool bInVirtual) const
{
	if (IsValid())
	{
		return DataObj->GetBladeArtsEx2Rev(bInVirtual);
	}
	else
	{
		return 100;
	}
}

uint32 GfDataObjAcc::GetBladeSupportArtsId(uint32 InIndex, bool bInVirtual) const
{
	if (IsValid())
	{
		return DataObj->GetBladeSupportArtsId(bInVirtual, InIndex);
	}
	else
	{
		return 0;
	}
}

uint8 GfDataObjAcc::GetBladeSupportArtsRev(uint32 InIndex, bool bInVirtual) const
{
	if (IsValid())
	{
		return DataObj->GetBladeSupportArtsRev(bInVirtual, InIndex);
	}
	else
	{
		return 100;
	}
}

uint32 GfDataObjAcc::GetBladeSkillId(uint32 InIndex, bool bInVirtual) const
{
	if (IsValid())
	{
		return DataObj->GetBladeSkillId(bInVirtual, InIndex);
	}
	else
	{
		return 0;
	}
}

uint8 GfDataObjAcc::GetBladeSkillLevel(uint32 InIndex, bool bInVirtual) const
{
	if (IsValid())
	{
		return DataObj->GetBladeSkillLevel(bInVirtual, InIndex);
	}
	else
	{
		return 0;
	}
}

uint32 GfDataObjAcc::GetBladeFieldSkillId(uint32 InIndex, bool bInVirtual) const
{
	if (IsValid())
	{
		return DataObj->GetBladeFieldSkillId(bInVirtual, InIndex);
	}
	else
	{
		return 0;
	}
}

uint8 GfDataObjAcc::GetBladeFieldSkillLevel(uint32 InIndex, bool bInVirtual) const
{
	if (IsValid())
	{
		return DataObj->GetBladeFieldSkillLevel(bInVirtual, InIndex);
	}
	else
	{
		return 0;
	}
}

uint32 GfDataObjAcc::GetPersonality() const
{
	if (IsValid())
	{
		return DataObj->GetPersonality();
	}
	else
	{
		return 0;
	}
}

uint32 GfDataObjAcc::GetCoolTime() const
{
	if (IsValid())
	{
		return DataObj->GetCoolTime();
	}
	else
	{
		return 0;
	}
}

ui::Str GfDataObjAcc::GetName() const
{
	if (IsValid())
	{
		return DataObj->GetName();
	}
	else
	{
		return ui::Str();
	}
}

const char* GfDataObjAcc::GetModelResourceName() const
{
	if (IsValid())
	{
		return DataObj->GetModelResourceName();
	}
	else
	{
		return nullptr;
	}
}

const char* GfDataObjAcc::GetMotionResourceName() const
{
	if (IsValid())
	{
		return DataObj->GetMotionResourceName();
	}
	else
	{
		return nullptr;
	}
}

const char* GfDataObjAcc::GetEffectResourceName() const
{
	if (IsValid())
	{
		return DataObj->GetEffectResourceName();
	}
	else
	{
		return nullptr;
	}
}

const char* GfDataObjAcc::GetCenterBoneName() const
{
	if (IsValid())
	{
		return DataObj->GetCenterBoneName();
	}
	else
	{
		return nullptr;
	}
}

const char* GfDataObjAcc::GetRotateBoneName() const
{
	if (IsValid())
	{
		return DataObj->GetRotateBoneName();
	}
	else
	{
		return nullptr;
	}
}

const char* GfDataObjAcc::GetCameraBoneName() const
{
	if (IsValid())
	{
		return DataObj->GetCameraBoneName();
	}
	else
	{
		return nullptr;
	}
}

const char* GfDataObjAcc::GetVoice() const
{
	if (IsValid())
	{
		if (const char* Voice = DataObj->GetVoice())
		{
			return Voice;
		}
	}

	return "";
}

bool GfDataObjAcc::IsDispInitialExtraPart(uint32 InIndex) const
{
	if (IsValid())
	{
		return DataObj->IsDispInitialExtraPart(InIndex);
	}
	else
	{
		return true;
	}
}

bool GfDataObjAcc::IsHideInitialExtraPart(uint32 InIndex) const
{
	if (IsValid())
	{
		return DataObj->IsHideInitialExtraPart(InIndex);
	}
	else
	{
		return true;
	}
}

bool GfDataObjAcc::IsEnableTarget() const
{
	if (IsValid())
	{
		return DataObj->IsEnableTarget();
	}
	else
	{
		return true;
	}
}

bool GfDataObjAcc::IsNoCameraFade() const
{
	if (IsValid())
	{
		return DataObj->IsNoCameraFade();
	}
	else
	{
		return true;
	}
}

bool GfDataObjAcc::IsDispDrawWeapon() const
{
	if (IsValid())
	{
		return DataObj->IsDispDrawWeapon();
	}
	else
	{
		return true;
	}
}

bool GfDataObjAcc::IsScenarioMask() const
{
	if (IsValid())
	{
		return DataObj->IsScenarioMask();
	}
	else
	{
		return false;
	}
}

GfEyeRotationType GfDataObjAcc::GetEyeRotationType() const
{
	if (IsValid())
	{
		return DataObj->GetEyeRotationType();
	}
	else
	{
		return GfEyeRotationType_None;
	}
}

GfFootstepType GfDataObjAcc::GetFootstepType() const
{
	if (IsValid())
	{
		return DataObj->GetFootstepType();
	}
	else
	{
		return GfFootstepType_None;
	}
}

uint32 GfDataObjAcc::GetFootstepEffectId() const
{
	if (IsValid())
	{
		return DataObj->GetFootstepEffectId();
	}
	else
	{
		return 0;
	}
}

uint32 GfDataObjAcc::GetMenuOffsetId() const
{
	if (IsValid())
	{
		return DataObj->GetMenuOffsetId();
	}
	else
	{
		return 0;
	}
}

uint32 GfDataObjAcc::GetFaceIconId() const
{
	if (IsValid())
	{
		return DataObj->GetFaceIconId();
	}
	else
	{
		return 0;
	}
}

uint16 GfDataObjAcc::GetChestHeight() const
{
	if (IsValid())
	{
		return DataObj->GetChestHeight();
	}
	else
	{
		return 0;
	}
}

uint16 GfDataObjAcc::GetLandingHeight() const
{
	if (IsValid())
	{
		return DataObj->GetLandingHeight();
	}
	else
	{
		return 0;
	}
}

void GfDataObjAcc::SetVirtualLevel(uint32 InLevel)
{
	if (IsValid())
	{
		DataObj->SetVirtualLevel(InLevel);
	}
}

void GfDataObjAcc::SetVirtualBladeId(uint32 InBladeId, uint32 InBladeSlot)
{
	if (IsValid())
	{
		DataObj->SetVirtualBladeId(InBladeId, InBladeSlot);
	}
}

void GfDataObjAcc::SetVirtualWeaponItemId(uint32 InItemId, uint32 InBladeSlot)
{
	if (IsValid())
	{
		DataObj->SetVirtualWeaponItemId(InItemId, InBladeSlot);
	}
}

void GfDataObjAcc::SetVirtualWeaponChipItemId(uint32 InItemId)
{
	if (IsValid())
	{
		DataObj->SetVirtualWeaponChipItemId(InItemId);
	}
}

void GfDataObjAcc::SetVirtualAccessoryItemId(uint32 InSlot, uint32 InItemId)
{
	if (IsValid())
	{
		DataObj->SetVirtualAccessoryItemId(InSlot, InItemId);
	}
}

void GfDataObjAcc::SetVirtualOrbItemId(uint32 InSlot, uint32 InItemId)
{
	if (IsValid())
	{
		DataObj->SetVirtualOrbItemId(InSlot, InItemId);
	}
}
