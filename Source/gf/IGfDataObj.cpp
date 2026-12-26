#include "IGfDataObj.h"

#include "GfObjCommon.h"

#include "ui/Str.h"

bool IGfDataObj::IsValid() const
{
	return false;
}

bool IGfDataObj::IsVirtual() const
{
	return false;
}

void IGfDataObj::SetMenuParam()
{
}

uint32 IGfDataObj::GetId() const
{
	return 0;
}

GfObjType IGfDataObj::GetType() const
{
	return GfObjType_None;
}

GfGender IGfDataObj::GetGender() const
{
	return GfGender_None;
}

GfAttribute IGfDataObj::GetAttribute(bool bInVirtual, uint32 InBladeSlot) const
{
	return GfAttribute_None;
}

uint32 IGfDataObj::GetGenusId() const
{
	return 0;
}

bool IGfDataObj::IsGenusLink() const
{
	return false;
}

float IGfDataObj::GetGenusLinkRadius() const
{
	return 0.0f;
}

uint32 IGfDataObj::GetBladeId(bool bInVirtual, uint32 InBladeSlot) const
{
	return 0;
}

uint32 IGfDataObj::GetEnemyArrangeId() const
{
	return 0;
}

uint32 IGfDataObj::GetEnemyParamId() const
{
	return 0;
}

uint32 IGfDataObj::GetEnemyResourceId() const
{
	return 0;
}

int32 IGfDataObj::GetPhysicalResistance() const
{
	return 0;
}

int32 IGfDataObj::GetEtherResistance() const
{
	return 0;
}

uint32 IGfDataObj::GetWeaponItemId(bool bInVirtual, uint32 InBladeSlot) const
{
	return 0;
}

uint32 IGfDataObj::GetWeaponTypeId(bool bInVirtual, uint32 InBladeSlot) const
{
	return 0;
}

uint32 IGfDataObj::GetAccessoryItemId(bool bInVirtual, uint32 InSlot) const
{
	return 0;
}

uint32 IGfDataObj::GetOrbItemId(bool bInVirtual, uint32 InSlot) const
{
	return 0;
}

uint32 IGfDataObj::GetActiveBladeSlot(bool bInVirtual) const
{
	return NO_INDEX;
}

void IGfDataObj::SetActiveBladeSlot(uint32 InBladeSlot) const
{
}

GfEnemyData* IGfDataObj::GetEnemyData() const
{
	return nullptr;
}

uint32 IGfDataObj::GetHp() const
{
	return 0;
}

uint32 IGfDataObj::GetLevel(bool bInVirtual) const
{
	return 0;
}

uint32 IGfDataObj::GetLevelExp() const
{
	return 0;
}

uint32 IGfDataObj::GetLevelWp() const
{
	return 0;
}

uint32 IGfDataObj::GetLevelSp() const
{
	return 0;
}

uint32 IGfDataObj::GetLevelGold() const
{
	return 0;
}

uint32 IGfDataObj::GetHpMax(bool bInVirtual) const
{
	return 0;
}

uint32 IGfDataObj::GetStrength(bool bInVirtual) const
{
	return 0;
}

uint32 IGfDataObj::GetEther(bool bInVirtual) const
{
	return 0;
}

uint32 IGfDataObj::GetDexterity(bool bInVirtual) const
{
	return 0;
}

uint32 IGfDataObj::GetAgility(bool bInVirtual) const
{
	return 0;
}

uint32 IGfDataObj::GetLuck(bool bInVirtual) const
{
	return 0;
}

uint32 IGfDataObj::GetPhysicalArmor(bool bInVirtual) const
{
	return 0;
}

uint32 IGfDataObj::GetEtherArmor(bool bInVirtual) const
{
	return 0;
}

uint32 IGfDataObj::GetCriticalRate(bool bInVirtual) const
{
	return 0;
}

uint32 IGfDataObj::GetGuardRate(bool bInVirtual) const
{
	return 0;
}

uint32 IGfDataObj::GetAutoAttackDamageMin(bool bInVirtual) const
{
	return 0;
}

uint32 IGfDataObj::GetAutoAttackDamageMax(bool bInVirtual) const
{
	return 0;
}

int32 IGfDataObj::GetAutoHate(bool bInVirtual) const
{
	return 0;
}

int32 IGfDataObj::GetArtsHate(bool bInVirtual) const
{
	return 0;
}

uint32 IGfDataObj::GetWeaponDamage(bool bInVirtual) const
{
	return 0;
}

uint32 IGfDataObj::GetWeaponStability(bool bInVirtual) const
{
	return 0;
}

uint32 IGfDataObj::GetDriverArtsId(uint32 InWeaponTypeId, uint32 InIndex) const
{
	return 0;
}

void IGfDataObj::SetDriverArtsId(uint32 InWeaponTypeId, uint32 InIndex, uint32 InId) const
{
}

uint32 IGfDataObj::GetDriverArtsLevel(uint32 InArtsId) const
{
	return 0;
}

void IGfDataObj::SetDriverArtsLevel(uint32 InArtsId, uint32 InLevel) const
{
}

uint32 IGfDataObj::GetClass(bool bInVirtual) const
{
	return 0;
}

uint32 IGfDataObj::GetBladePower(bool bInVirtual) const
{
	return 0;
}

uint32 IGfDataObj::GetBladeArtsId(bool bInVirtual, uint32 InIndex) const
{
	return 0;
}

uint32 IGfDataObj::GetBladeArtsEnhance(bool bInVirtual, uint32 InSlot) const
{
	return 0;
}

uint8 IGfDataObj::GetBladeArtsLevel(bool bInVirtual, uint32 InIndex) const
{
	return 0;
}

uint8 IGfDataObj::GetBladeArtsRev(bool bInVirtual, uint32 InIndex) const
{
	return 0;
}

uint32 IGfDataObj::GetBladeArtsExId(bool bInVirtual) const
{
	return 0;
}

uint8 IGfDataObj::GetBladeArtsExRev(bool bInVirtual) const
{
	return 100;
}

uint32 IGfDataObj::GetBladeArtsEx2Id(bool bInVirtual) const
{
	return 0;
}

uint8 IGfDataObj::GetBladeArtsEx2Rev(bool bInVirtual) const
{
	return 100;
}

uint32 IGfDataObj::GetBladeSupportArtsId(bool bInVirtual, uint32 InIndex) const
{
	return 0;
}

uint8 IGfDataObj::GetBladeSupportArtsRev(bool bInVirtual, uint32 InIndex) const
{
	return 100;
}

uint32 IGfDataObj::GetBladeSkillId(bool bInVirtual, uint32 InIndex) const
{
	return 0;
}

uint8 IGfDataObj::GetBladeSkillLevel(bool bInVirtual, uint32 InIndex) const
{
	return 0;
}

uint32 IGfDataObj::GetBladeFieldSkillId(bool bInVirtual, uint32 InIndex) const
{
	return 0;
}

uint8 IGfDataObj::GetBladeFieldSkillLevel(bool bInVirtual, uint32 InIndex) const
{
	return 0;
}

uint32 IGfDataObj::GetPersonality() const
{
	return 0;
}

uint32 IGfDataObj::GetCoolTime() const
{
	return 0;
}

ui::Str IGfDataObj::GetName() const
{
	return ui::Str();
}

const char* IGfDataObj::GetModelResourceName() const
{
	return nullptr;
}

const char* IGfDataObj::GetMotionResourceName() const
{
	return nullptr;
}

const char* IGfDataObj::GetEffectResourceName() const
{
	return nullptr;
}

const char* IGfDataObj::GetCenterBoneName() const
{
	return nullptr;
}

const char* IGfDataObj::GetRotateBoneName() const
{
	return nullptr;
}

const char* IGfDataObj::GetCameraBoneName() const
{
	return nullptr;
}

const char* IGfDataObj::GetVoice() const
{
	return nullptr;
}

GfEyeRotationType IGfDataObj::GetEyeRotationType() const
{
	return GfEyeRotationType_None;
}

bool IGfDataObj::IsDispInitialExtraPart(uint32 InIndex) const
{
	return false;
}

bool IGfDataObj::IsHideInitialExtraPart(uint32 InIndex) const
{
	return false;
}

bool IGfDataObj::IsEnableTarget() const
{
	return true;
}

bool IGfDataObj::IsNoCameraFade() const
{
	return false;
}

bool IGfDataObj::IsDispDrawWeapon() const
{
	return false;
}

bool IGfDataObj::IsScenarioMask() const
{
	return false;
}

GfFootstepType IGfDataObj::GetFootstepType() const
{
	return GfFootstepType_None;
}

uint32 IGfDataObj::GetFootstepEffectId() const
{
	return 0;
}

uint32 IGfDataObj::GetMenuOffsetId() const
{
	return 0;
}

uint32 IGfDataObj::GetFaceIconId() const
{
	return 0;
}

uint16 IGfDataObj::GetChestHeight() const
{
	return 0;
}

uint16 IGfDataObj::GetLandingHeight() const
{
	return 0;
}

void IGfDataObj::SetVirtualLevel(uint32 InLevel)
{
}

void IGfDataObj::SetVirtualBladeId(uint32 InBladeId, uint32 InBladeSlot)
{
}

void IGfDataObj::SetVirtualWeaponItemId(uint32 InItemId, uint32 InBladeSlot)
{
}

void IGfDataObj::SetVirtualWeaponChipItemId(uint32 InItemId)
{
}

void IGfDataObj::SetVirtualAccessoryItemId(uint32 InSlot, uint32 InItemId)
{
}

void IGfDataObj::SetVirtualOrbItemId(uint32 InSlot, uint32 InItemId)
{
}
