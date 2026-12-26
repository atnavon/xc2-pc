#pragma once

#include "gf.h"

MM_NAMESPACE(gf)

class IGfDataObj
{
public:
	virtual ~IGfDataObj() = default;
	virtual bool IsValid() const;
	virtual bool IsVirtual() const;
	virtual void SetMenuParam();
	virtual uint32 GetId() const;
	virtual GfObjType GetType() const;
	virtual GfGender GetGender() const;
	virtual GfAttribute GetAttribute(bool bInVirtual, uint32 InBladeSlot) const;
	virtual uint32 GetGenusId() const;
	virtual bool IsGenusLink() const;
	virtual float GetGenusLinkRadius() const;
	virtual uint32 GetBladeId(bool bInVirtual, uint32 InBladeSlot) const;
	virtual uint32 GetEnemyArrangeId() const;
	virtual uint32 GetEnemyParamId() const;
	virtual uint32 GetEnemyResourceId() const;
	virtual int32 GetPhysicalResistance() const;
	virtual int32 GetEtherResistance() const;
	virtual uint32 GetWeaponItemId(bool bInVirtual, uint32 InBladeSlot) const;
	virtual uint32 GetWeaponTypeId(bool bInVirtual, uint32 InBladeSlot) const;
	virtual uint32 GetAccessoryItemId(bool bInVirtual, uint32 InSlot) const;
	virtual uint32 GetOrbItemId(bool bInVirtual, uint32 InSlot) const;
	virtual uint32 GetActiveBladeSlot(bool bInVirtual) const;
	virtual void SetActiveBladeSlot(uint32 InBladeSlot) const;
	virtual GfEnemyData* GetEnemyData() const;
	virtual uint32 GetHp() const;
	virtual uint32 GetLevel(bool bInVirtual) const;
	virtual uint32 GetLevelExp() const;
	virtual uint32 GetLevelWp() const;
	virtual uint32 GetLevelSp() const;
	virtual uint32 GetLevelGold() const;
	virtual uint32 GetHpMax(bool bInVirtual) const;
	virtual uint32 GetStrength(bool bInVirtual) const;
	virtual uint32 GetEther(bool bInVirtual) const;
	virtual uint32 GetDexterity(bool bInVirtual) const;
	virtual uint32 GetAgility(bool bInVirtual) const;
	virtual uint32 GetLuck(bool bInVirtual) const;
	virtual uint32 GetPhysicalArmor(bool bInVirtual) const;
	virtual uint32 GetEtherArmor(bool bInVirtual) const;
	virtual uint32 GetCriticalRate(bool bInVirtual) const;
	virtual uint32 GetGuardRate(bool bInVirtual) const;
	virtual uint32 GetAutoAttackDamageMin(bool bInVirtual) const;
	virtual uint32 GetAutoAttackDamageMax(bool bInVirtual) const;
	virtual int32 GetAutoHate(bool bInVirtual) const;
	virtual int32 GetArtsHate(bool bInVirtual) const;
	virtual uint32 GetWeaponDamage(bool bInVirtual) const;
	virtual uint32 GetWeaponStability(bool bInVirtual) const;
	virtual uint32 GetDriverArtsId(uint32 InWeaponTypeId, uint32 InIndex) const;
	virtual void SetDriverArtsId(uint32 InWeaponTypeId, uint32 InIndex, uint32 InId) const;
	virtual uint32 GetDriverArtsLevel(uint32 InArtsId) const;
	virtual void SetDriverArtsLevel(uint32 InArtsId, uint32 InLevel) const;
	virtual uint32 GetClass(bool bInVirtual) const;
	virtual uint32 GetBladePower(bool bInVirtual) const;
	virtual uint32 GetBladeArtsId(bool bInVirtual, uint32 InIndex) const;
	virtual uint32 GetBladeArtsEnhance(bool bInVirtual, uint32 InSlot) const;
	virtual uint8 GetBladeArtsLevel(bool bInVirtual, uint32 InIndex) const;
	virtual uint8 GetBladeArtsRev(bool bInVirtual, uint32 InIndex) const;
	virtual uint32 GetBladeArtsExId(bool bInVirtual) const;
	virtual uint8 GetBladeArtsExRev(bool bInVirtual) const;
	virtual uint32 GetBladeArtsEx2Id(bool bInVirtual) const;
	virtual uint8 GetBladeArtsEx2Rev(bool bInVirtual) const;
	virtual uint32 GetBladeSupportArtsId(bool bInVirtual, uint32 InIndex) const;
	virtual uint8 GetBladeSupportArtsRev(bool bInVirtual, uint32 InIndex) const;
	virtual uint32 GetBladeSkillId(bool bInVirtual, uint32 InIndex) const;
	virtual uint8 GetBladeSkillLevel(bool bInVirtual, uint32 InIndex) const;
	virtual uint32 GetBladeFieldSkillId(bool bInVirtual, uint32 InIndex) const;
	virtual uint8 GetBladeFieldSkillLevel(bool bInVirtual, uint32 InIndex) const;
	virtual uint32 GetPersonality() const;
	virtual uint32 GetCoolTime() const;
	virtual ui::Str GetName() const;
	virtual const char* GetModelResourceName() const;
	virtual const char* GetMotionResourceName() const;
	virtual const char* GetEffectResourceName() const;
	virtual const char* GetCenterBoneName() const;
	virtual const char* GetRotateBoneName() const;
	virtual const char* GetCameraBoneName() const;
	virtual const char* GetVoice() const;
	virtual bool IsDispInitialExtraPart(uint32 InIndex) const;
	virtual bool IsHideInitialExtraPart(uint32 InIndex) const;
	virtual bool IsEnableTarget() const;
	virtual bool IsNoCameraFade() const;
	virtual bool IsDispDrawWeapon() const;
	virtual bool IsScenarioMask() const;
	virtual GfEyeRotationType GetEyeRotationType() const;
	virtual GfFootstepType GetFootstepType() const;
	virtual uint32 GetFootstepEffectId() const;
	virtual uint32 GetMenuOffsetId() const;
	virtual uint32 GetFaceIconId() const;
	virtual uint16 GetChestHeight() const;
	virtual uint16 GetLandingHeight() const;
	virtual void SetVirtualLevel(uint32 InLevel);
	virtual void SetVirtualBladeId(uint32 InBladeId, uint32 InBladeSlot);
	virtual void SetVirtualWeaponItemId(uint32 InItemId, uint32 InBladeSlot);
	virtual void SetVirtualWeaponChipItemId(uint32 InItemId);
	virtual void SetVirtualAccessoryItemId(uint32 InSlot, uint32 InItemId);
	virtual void SetVirtualOrbItemId(uint32 InSlot, uint32 InItemId);
};

MM_NAMESPACE_END()
