#pragma once

#include "gf.h"

#include "IGfDataObj.h"

MM_NAMESPACE(gf)

class GfDataObjBlade : public IGfDataObj
{
public:
	explicit GfDataObjBlade(GfObjHandle InObjHandle);
	explicit GfDataObjBlade(uint32 InObjId);
	virtual ~GfDataObjBlade() override;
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
	virtual uint32 GetOrbItemId(bool bInVirtual, uint32 InSlot) const override;
	virtual uint32 GetActiveBladeSlot(bool bInVirtual) const override;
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
	virtual uint32 GetBladePower(bool bInVirtual) const override;
	virtual uint32 GetBladeArtsId(bool bInVirtual, uint32 InIndex) const override;
	virtual uint32 GetBladeArtsEnhance(bool bInVirtual, uint32 InSlot) const override;
	virtual uint8 GetBladeArtsLevel(bool bInVirtual, uint32 InIndex) const override;
	virtual uint8 GetBladeArtsRev(bool bInVirtual, uint32 InIndex) const override;
	virtual uint32 GetBladeArtsExId(bool bInVirtual) const override;
	virtual uint8 GetBladeArtsExRev(bool bInVirtual) const override;
	virtual uint32 GetBladeArtsEx2Id(bool bInVirtual) const override;
	virtual uint8 GetBladeArtsEx2Rev(bool bInVirtual) const override;
	virtual uint32 GetBladeSupportArtsId(bool bInVirtual, uint32 InIndex) const override;
	virtual uint8 GetBladeSupportArtsRev(bool bInVirtual, uint32 InIndex) const override;
	virtual uint32 GetBladeSkillId(bool bInVirtual, uint32 InIndex) const override;
	virtual uint8 GetBladeSkillLevel(bool bInVirtual, uint32 InIndex) const override;
	virtual uint32 GetBladeFieldSkillId(bool bInVirtual, uint32 InIndex) const override;
	virtual uint8 GetBladeFieldSkillLevel(bool bInVirtual, uint32 InIndex) const override;
	virtual uint32 GetPersonality() const override;
	virtual uint32 GetCoolTime() const override;
	virtual ui::Str GetName() const override;
	virtual const char* GetModelResourceName() const override;
	virtual const char* GetMotionResourceName() const override;
	virtual const char* GetEffectResourceName() const override;
	virtual const char* GetCenterBoneName() const override;
	virtual const char* GetCameraBoneName() const override;
	virtual const char* GetVoice() const override;
	virtual bool IsDispInitialExtraPart(uint32 InIndex) const override;
	virtual bool IsEnableTarget() const override;
	virtual GfEyeRotationType GetEyeRotationType() const override;
	virtual GfFootstepType GetFootstepType() const override;
	virtual uint32 GetFootstepEffectId() const override;
	virtual uint32 GetMenuOffsetId() const override;
	virtual uint32 GetFaceIconId() const override;
	virtual uint16 GetChestHeight() const override;
	virtual uint16 GetLandingHeight() const override;
	virtual void SetVirtualWeaponItemId(uint32 InItemId, uint32 InBladeSlot) override;
	virtual void SetVirtualWeaponChipItemId(uint32 InItemId) override;
	virtual void SetVirtualOrbItemId(uint32 InSlot, uint32 InItemId) override;
	void SetupVirtualData();
	GfBladeData& GetBladeData(bool bInVirtual) const;

private:
	uint32 BladeId = 0;
	GfObjHandle ObjHandle;
	GfBladeData* BladeData = nullptr;
	GfBladeData* VirtualBladeData = nullptr;
	bool bMenu = false;
};

MM_NAMESPACE_END()
