#pragma once

#include "gf.h"

#include "GfGameMount.h"

MM_NAMESPACE(gf)

class GfGameMountBlade : public GfGameMount
{
public:
	explicit GfGameMountBlade(GfAppendHandles* InAppendHandles, GfObjHandle InObjHandle, GfObjHandle InBladeObjHandle, GfObjMountSlot InMountSlot, GfObjMountType InMountType);
	virtual ~GfGameMountBlade() override;
	virtual bool ExecMount(GfObjMountType InMountType) override;
	virtual bool UpdateWeaponOwner(GfObjMountType InMountType) override;
	virtual GfObjHandle GetObjHandle(GfObjMountType InMountType) override;
	virtual GfAppendInfo* GetAppendInfo() override;

private:
	GfObjHandle BladeObjHandle;
};

MM_NAMESPACE_END()
