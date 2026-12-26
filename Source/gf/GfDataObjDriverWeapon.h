#pragma once

#include "gf.h"

#include "IGfDataObj.h"

MM_NAMESPACE(gf)

class GfDataObjDriverWeapon : public IGfDataObj
{
public:
	explicit GfDataObjDriverWeapon(GfObjHandle InObjHandle);
	explicit GfDataObjDriverWeapon(uint32 InObjId);
	virtual bool IsValid() const override;
	virtual uint32 GetId() const override;
	virtual GfObjType GetType() const override;
	virtual GfAttribute GetAttribute(bool bInVirtual, uint32 InBladeSlot) const override;
	virtual uint32 GetWeaponItemId(bool bInVirtual, uint32 InBladeSlot) const override;
	virtual uint32 GetWeaponTypeId(bool bInVirtual, uint32 InBladeSlot) const override;
	virtual uint32 GetActiveBladeSlot(bool bInVirtual) const override;
	virtual uint32 GetWeaponDamage(bool bInVirtual) const override;
	virtual uint32 GetWeaponStability(bool bInVirtual) const override;
	virtual ui::Str GetName() const override;
	virtual bool IsEnableTarget() const override;

private:
	uint32 WeaponItemId = 0;
	GfObjHandle ObjHandle;
};

MM_NAMESPACE_END()
