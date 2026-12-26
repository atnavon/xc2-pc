#pragma once

#include "gf.h"

#include "GfSaveData.h"
#include "IGfDataObj.h"

MM_NAMESPACE(gf)

class GfDataObjEnemy : public IGfDataObj
{
public:
	explicit GfDataObjEnemy(GfObjHandle InObjHandle);
	explicit GfDataObjEnemy(uint32 InObjId);
	virtual bool IsValid() const override;
	virtual uint32 GetId() const override;
	virtual GfObjType GetType() const override;
	virtual GfAttribute GetAttribute(bool bInVirtual, uint32 InBladeSlot) const override;
	virtual uint32 GetGenusId() const override;
	virtual bool IsGenusLink() const override;
	virtual float GetGenusLinkRadius() const override;
	virtual uint32 GetBladeId(bool bInVirtual, uint32 InBladeSlot) const override;
	virtual uint32 GetWeaponItemId(bool bInVirtual, uint32 InBladeSlot) const override;
	virtual uint32 GetWeaponTypeId(bool bInVirtual, uint32 InBladeSlot) const override;
	virtual uint32 GetEnemyArrangeId() const override;
	virtual uint32 GetEnemyParamId() const override;
	virtual uint32 GetEnemyResourceId() const override;
	virtual int32 GetPhysicalResistance() const override;
	virtual int32 GetEtherResistance() const override;
	virtual GfEnemyData* GetEnemyData() const override;
	virtual uint32 GetHp() const override;
	virtual uint32 GetLevel(bool bInVirtual) const override;
	virtual uint32 GetLevelExp() const override;
	virtual uint32 GetLevelWp() const override;
	virtual uint32 GetLevelSp() const override;
	virtual uint32 GetLevelGold() const override;
	virtual uint32 GetHpMax(bool bInVirtual) const override;
	virtual uint32 GetStrength(bool bInVirtual) const override;
	virtual uint32 GetEther(bool bInVirtual) const override;
	virtual uint32 GetDexterity(bool bInVirtual) const override;
	virtual uint32 GetAgility(bool bInVirtual) const override;
	virtual uint32 GetLuck(bool bInVirtual) const override;
	virtual ui::Str GetName() const override;
	virtual const char* GetModelResourceName() const override;
	virtual const char* GetMotionResourceName() const override;
	virtual const char* GetEffectResourceName() const override;
	virtual const char* GetCenterBoneName() const override;
	virtual const char* GetRotateBoneName() const override;
	virtual const char* GetCameraBoneName() const override;
	virtual const char* GetVoice() const override;
	virtual bool IsDispInitialExtraPart(uint32 InIndex) const override;
	virtual bool IsHideInitialExtraPart(uint32 InIndex) const override;
	virtual bool IsEnableTarget() const override;
	virtual bool IsNoCameraFade() const override;
	virtual bool IsDispDrawWeapon() const override;
	virtual GfEyeRotationType GetEyeRotationType() const override;
	virtual GfFootstepType GetFootstepType() const override;
	virtual uint32 GetFootstepEffectId() const override;
	virtual uint32 GetMenuOffsetId() const override;
	virtual uint16 GetChestHeight() const override;

protected:
	GfObjHandle ObjHandle;
	GfEnemyData* EnemyData = nullptr;
	GfEnemyData VirtualEnemyData;
};

MM_NAMESPACE_END()
