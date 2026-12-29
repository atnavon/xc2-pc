#pragma once

#include "gf.h"

#include "IGfDataObj.h"

MM_NAMESPACE(gf)

class GfDataObjDriver : public IGfDataObj
{
public:
	explicit GfDataObjDriver(GfObjHandle InObjHandle);
	explicit GfDataObjDriver(uint32 InObjId);
	virtual ~GfDataObjDriver() override;
	virtual bool IsValid() const override;
	virtual bool IsVirtual() const override;
	virtual void SetMenuParam() override;
	virtual uint32 GetId() const override;
	virtual GfObjType GetType() const override;
	virtual GfGender GetGender() const override;
	virtual GfAttribute GetAttribute(bool bInVirtual, uint32 InBladeSlot) const override;
	virtual uint32 GetBladeId(bool bInVirtual, uint32 InBladeSlot) const override;
	virtual uint32 GetWeaponItemId(bool bInVirtual, uint32 InBladeSlot) const override;
	virtual uint32 GetWeaponTypeId(bool bInVirtual, uint32 InBladeSlot) const override;
	virtual uint32 GetAccessoryItemId(bool bInVirtual, uint32 InSlot) const override;
	virtual uint32 GetActiveBladeSlot(bool bInVirtual) const override;
	virtual void SetActiveBladeSlot(uint32 InBladeSlot) const override;
	virtual uint32 GetHp() const override;
	virtual uint32 GetLevel(bool bInVirtual) const override;
	virtual uint32 GetHpMax(bool bInVirtual) const override;
	virtual uint32 GetStrength(bool bInVirtual) const override;
	virtual uint32 GetEther(bool bInVirtual) const override;
	virtual uint32 GetDexterity(bool bInVirtual) const override;
	virtual uint32 GetAgility(bool bInVirtual) const override;
	virtual uint32 GetLuck(bool bInVirtual) const override;
	virtual uint32 GetPhysicalArmor(bool bInVirtual) const override;
	virtual uint32 GetEtherArmor(bool bInVirtual) const override;
	virtual uint32 GetCriticalRate(bool bInVirtual) const override;
	virtual uint32 GetGuardRate(bool bInVirtual) const override;
	virtual uint32 GetAutoAttackDamageMin(bool bInVirtual) const override;
	virtual uint32 GetAutoAttackDamageMax(bool bInVirtual) const override;
	virtual int32 GetAutoHate(bool bInVirtual) const override;
	virtual int32 GetArtsHate(bool bInVirtual) const override;
	virtual uint32 GetWeaponDamage(bool bInVirtual) const override;
	virtual uint32 GetWeaponStability(bool bInVirtual) const override;
	virtual uint32 GetDriverArtsId(uint32 InWeaponTypeId, uint32 InIndex) const override;
	virtual void SetDriverArtsId(uint32 InWeaponTypeId, uint32 InIndex, uint32 InId) const override;
	virtual uint32 GetDriverArtsLevel(uint32 InArtsId) const override;
	virtual void SetDriverArtsLevel(uint32 InArtsId, uint32 InLevel) const override;
	virtual uint32 GetClass(bool bInVirtual) const override;
	virtual uint32 GetBladeArtsId(bool bInVirtual, uint32 InIndex) const override;
	virtual uint32 GetBladeArtsEnhance(bool bInVirtual, uint32 InSlot) const override;
	virtual uint8 GetBladeArtsLevel(bool bInVirtual, uint32 InIndex) const override;
	virtual uint8 GetBladeArtsRev(bool bInVirtual, uint32 InIndex) const override;
	virtual uint32 GetBladeArtsExId(bool bInVirtual) const override;
	virtual uint8 GetBladeArtsExRev(bool bInVirtual) const override;
	virtual uint32 GetBladeArtsEx2Id(bool bInVirtual) const override;
	virtual uint8 GetBladeArtsEx2Rev(bool bInVirtual) const override;
	virtual uint32 GetBladeSupportArtsId(bool bInVirtual, uint32 InIndex) const override;
	virtual uint8 GetBladeSupportArtsRev(bool bInVirtual, uint32 InIndex = false) const override;
	virtual uint32 GetBladeSkillId(bool bInVirtual, uint32 InIndex) const override;
	virtual uint8 GetBladeSkillLevel(bool bInVirtual, uint32 InIndex) const override;
	virtual uint32 GetBladeFieldSkillId(bool bInVirtual, uint32 InIndex) const override;
	virtual uint8 GetBladeFieldSkillLevel(bool bInVirtual, uint32 InIndex) const override;
	virtual ui::Str GetName() const override;
	virtual const char* GetModelResourceName() const override;
	virtual const char* GetMotionResourceName() const override;
	virtual const char* GetEffectResourceName() const override;
	virtual const char* GetCenterBoneName() const override;
	virtual const char* GetCameraBoneName() const override;
	virtual const char* GetVoice() const override;
	virtual bool IsScenarioMask() const override;
	virtual GfEyeRotationType GetEyeRotationType() const override;
	virtual GfFootstepType GetFootstepType() const override;
	virtual uint32 GetFootstepEffectId() const override;
	virtual uint32 GetMenuOffsetId() const override;
	virtual uint32 GetFaceIconId() const override;
	virtual uint16 GetChestHeight() const override;
	virtual uint16 GetLandingHeight() const override;
	virtual void SetVirtualLevel(uint32 InLevel) override;
	virtual void SetVirtualBladeId(uint32 InBladeId, uint32 InBladeSlot) override;
	virtual void SetVirtualWeaponItemId(uint32 InWeaponItemId, uint32 InBladeSlot) override;
	virtual void SetVirtualAccessoryItemId(uint32 InSlot, uint32 InItemId) override;
	void SetupVirtualData();
	uint32 GetCurrentBladeId(bool bInVirtual) const;
	uint32 GetCurrentWeaponItemId(bool bInVirtual) const;
	GfDriverData& GetDriverData(bool bInVirtual) const;

private:
	uint32 DriverId = 0;
	GfObjHandle ObjHandle;
	GfDriverData* DriverData = nullptr;
	GfDriverData* VirtualDriverData = nullptr;
	uint32 VirtualWeaponItemIds[5] = {};
	bool bMenu = false;
};

MM_NAMESPACE_END()
