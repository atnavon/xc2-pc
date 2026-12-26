#pragma once

#include "gf.h"

#include "GfDataObjEnemy.h"

MM_NAMESPACE(gf)

class GfDataObjEnemyBlade : public GfDataObjEnemy
{
public:
	explicit GfDataObjEnemyBlade(GfObjHandle InObjHandle);
	virtual GfGender GetGender() const override;
	virtual GfAttribute GetAttribute(bool bInVirtual, uint32 InBladeSlot) const override;
	virtual uint32 GetWeaponItemId(bool bInVirtual, uint32 InBladeSlot) const override;
	virtual uint32 GetWeaponTypeId(bool bInVirtual, uint32 InBladeSlot) const override;
	virtual uint32 GetPhysicalArmor(bool bInVirtual) const override;
	virtual uint32 GetEtherArmor(bool bInVirtual) const override;
	virtual uint32 GetCriticalRate(bool bInVirtual) const override;
	virtual uint32 GetGuardRate(bool bInVirtual) const override;
	virtual uint32 GetWeaponDamage(bool bInVirtual) const override;
	virtual uint32 GetWeaponStability(bool bInVirtual) const override;
	virtual uint32 GetBladeArtsId(bool bInVirtual, uint32 InIndex) const override;
	virtual uint8 GetBladeArtsLevel(bool bInVirtual, uint32 InIndex) const override;
	virtual uint8 GetBladeArtsRev(bool bInVirtual, uint32 InIndex) const override;
	virtual uint32 GetBladeArtsExId(bool bInVirtual) const override;
	virtual uint8 GetBladeArtsExRev(bool bInVirtual) const override;
	virtual uint32 GetBladeArtsEx2Id(bool bInVirtual) const override;
	virtual uint8 GetBladeArtsEx2Rev(bool bInVirtual) const override;
	virtual uint32 GetBladeSupportArtsId(bool bInVirtual, uint32 InIndex) const override;
	virtual uint8 GetBladeSupportArtsRev(bool bInVirtual, uint32 InIndex) const override;
	virtual uint32 GetPersonality() const override;
	virtual uint32 GetCoolTime() const override;
	virtual ui::Str GetName() const override;
	virtual const char* GetModelResourceName() const override;
	virtual const char* GetMotionResourceName() const override;
	virtual const char* GetEffectResourceName() const override;
	virtual bool IsDispInitialExtraPart(uint32 InIndex) const override;
	virtual bool IsEnableTarget() const override;
	virtual GfEyeRotationType GetEyeRotationType() const override;
	virtual uint32 GetFaceIconId() const override;
	virtual uint16 GetChestHeight() const override;
	virtual uint16 GetLandingHeight() const override;

private:
	GfObjSetupEnemy* ObjSetup = nullptr;
	GfBladeData* BladeData = nullptr;
};

MM_NAMESPACE_END()
