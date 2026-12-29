#pragma once

#include "gf.h"

#include "GfObjCommon.h"

MM_NAMESPACE(gf)

class GfDataObjAcc : public mm::NoCopy
{
public:
	explicit GfDataObjAcc(const GfObjIdent& InObjIdent);
	explicit GfDataObjAcc(GfObjHandle InObjHandle);
	explicit GfDataObjAcc(GfObjType InObjType, uint32 InObjId);
	~GfDataObjAcc();
	void SetupObjHandle(GfObjHandle InObjHandle);
	void SetupObjId(GfObjType InObjType, uint32 InObjId);
	void SetMenuParam();
	bool IsValid() const;
	GfObjHandle GetObjHandle() const;
	GfObjType GetType() const;
	uint32 GetId() const;
	GfGender GetGender() const;
	GfAttribute GetAttribute(uint32 InBladeSlot = NO_INDEX, bool bInVirtual = false) const;
	uint32 GetGenusId() const;
	bool IsGenusLink() const;
	float GetGenusLinkRadius() const;
	uint32 GetBladeId(uint32 InBladeSlot = NO_INDEX, bool bInVirtual = false) const;
	uint32 GetWeaponItemId(uint32 InBladeSlot = NO_INDEX, bool bInVirtual = false) const;
	uint32 GetWeaponTypeId(uint32 InBladeSlot = NO_INDEX, bool bInVirtual = false) const;
	uint32 GetAccessoryItemId(uint32 InSlot, bool bInVirtual = false) const;
	uint32 GetOrbItemId(uint32 InSlot, bool bInVirtual = false) const;
	uint32 GetActiveBladeSlot(bool bInVirtual = false) const;
	uint32 GetCurrentBladeSlot(uint32 InBladeSlot = NO_INDEX) const;
	void SetActiveBladeSlot(uint32 InBladeSlot) const;
	uint32 GetEnemyArrangeId() const;
	uint32 GetEnemyParamId() const;
	uint32 GetEnemyResourceId() const;
	int32 GetPhysicalResistance() const;
	int32 GetEtherResistance() const;
	GfEnemyData* GetEnemyData() const;
	uint32 GetHp() const;
	uint32 GetLevel(bool bInVirtual = false) const;
	uint32 GetLevelExp() const;
	uint32 GetLevelWp() const;
	uint32 GetLevelSp() const;
	uint32 GetLevelGold() const;
	uint32 GetHpMax(bool bInVirtual = false) const;
	uint32 GetStrength(bool bInVirtual = false) const;
	uint32 GetEther(bool bInVirtual = false) const;
	uint32 GetDexterity(bool bInVirtual = false) const;
	uint32 GetAgility(bool bInVirtual = false) const;
	uint32 GetLuck(bool bInVirtual = false) const;
	uint32 GetPhysicalArmor(bool bInVirtual = false) const;
	uint32 GetEtherArmor(bool bInVirtual = false) const;
	uint32 GetCriticalRate(bool bInVirtual = false) const;
	uint32 GetGuardRate(bool bInVirtual = false) const;
	uint32 GetAutoAttackDamageMin(bool bInVirtual = false) const;
	uint32 GetAutoAttackDamageMax(bool bInVirtual = false) const;
	int32 GetAutoHate(bool bInVirtual = false) const;
	int32 GetArtsHate(bool bInVirtual = false) const;
	uint32 GetWeaponDamage(bool bInVirtual = false) const;
	uint32 GetWeaponStability(bool bInVirtual = false) const;
	uint32 GetDriverArtsId(uint32 InWeaponTypeId, uint32 InIndex);
	void SetDriverArtsId(uint32 InWeaponTypeId, uint32 InIndex, uint32 InId);
	uint32 GetDriverArtsLevel(uint32 InArtsId);
	void SetDriverArtsLevel(uint32 InArtsId, uint32 InLevel);
	uint32 GetClass(bool bInVirtual = false) const;
	uint32 GetBladePower(bool bInVirtual = false) const;
	uint32 GetBladeArtsId(uint32 InIndex, bool bInVirtual = false) const;
	uint32 GetBladeArtsEnhance(uint32 InSlot, bool bInVirtual = false) const;
	uint8 GetBladeArtsLevel(uint32 InIndex, bool bInVirtual = false) const;
	uint8 GetBladeArtsRev(uint32 InIndex, bool bInVirtual = false) const;
	uint32 GetBladeArtsExId(bool bInVirtual = false) const;
	uint8 GetBladeArtsExRev(bool bInVirtual = false) const;
	uint32 GetBladeArtsEx2Id(bool bInVirtual = false) const;
	uint8 GetBladeArtsEx2Rev(bool bInVirtual = false) const;
	uint32 GetBladeSupportArtsId(uint32 InIndex, bool bInVirtual = false) const;
	uint8 GetBladeSupportArtsRev(uint32 InIndex, bool bInVirtual = false) const;
	uint32 GetBladeSkillId(uint32 InIndex, bool bInVirtual = false) const;
	uint8 GetBladeSkillLevel(uint32 InIndex, bool bInVirtual = false) const;
	uint32 GetBladeFieldSkillId(uint32 InIndex, bool bInVirtual = false) const;
	uint8 GetBladeFieldSkillLevel(uint32 InIndex, bool bInVirtual = false) const;
	uint32 GetPersonality() const;
	uint32 GetCoolTime() const;
	ui::Str GetName() const;
	const char* GetModelResourceName() const;
	const char* GetMotionResourceName() const;
	const char* GetEffectResourceName() const;
	const char* GetCenterBoneName() const;
	const char* GetRotateBoneName() const;
	const char* GetCameraBoneName() const;
	const char* GetVoice() const;
	bool IsDispInitialExtraPart(uint32 InIndex) const;
	bool IsHideInitialExtraPart(uint32 InIndex) const;
	bool IsEnableTarget() const;
	bool IsNoCameraFade() const;
	bool IsDispDrawWeapon() const;
	bool IsScenarioMask() const;
	GfEyeRotationType GetEyeRotationType() const;
	GfFootstepType GetFootstepType() const;
	uint32 GetFootstepEffectId() const;
	uint32 GetMenuOffsetId() const;
	uint32 GetFaceIconId() const;
	uint16 GetChestHeight() const;
	uint16 GetLandingHeight() const;
	void SetVirtualLevel(uint32 InLevel);
	void SetVirtualBladeId(uint32 InBladeId, uint32 InBladeSlot);
	void SetVirtualWeaponItemId(uint32 InItemId, uint32 InBladeSlot);
	void SetVirtualWeaponChipItemId(uint32 InItemId);
	void SetVirtualAccessoryItemId(uint32 InSlot, uint32 InItemId);
	void SetVirtualOrbItemId(uint32 InSlot, uint32 InItemId);

private:
	IGfDataObj* DataObj = nullptr;
	GfObjHandle ObjHandle;
};

MM_NAMESPACE_END()
