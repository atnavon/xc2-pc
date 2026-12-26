#pragma once

#include "gf.h"

#include "GfObjCommon.h"

#include "mm/RefObj.h"

MM_NAMESPACE(gf)

class GfGameMount : public mm::RefObj
{
public:
	explicit GfGameMount(GfAppendHandles* InAppendHandles, GfObjHandle InObjHandle, GfObjMountSlot InMountSlot, GfObjMountType InMountType);
	virtual ~GfGameMount() override;
	virtual bool ExecMount(GfObjMountType InMountType);
	virtual bool UpdateWeaponOwner(GfObjMountType InMountType);
	virtual GfObjHandle GetObjHandle(GfObjMountType InMountType);
	virtual GfAppendInfo* GetAppendInfo();
	void Attach(GfObjMountType InMountType, GfObjHandle InObjHandle);
	void Detach();
	void ResetMountType();
	void SetMountType(GfObjMountType InMountType);
	void SetWeaponOwner(GfObjHandle InOwnerObjHandle);
	void SetScale(float InScale);
	void SetPendingAttach();
	GfAppendHandles* GetAppendHandles() const;
	GfObjMountSlot GetMountSlot() const;
	GfObjMountType GetMountType() const;
	GfObjMountType GetPendingMountType() const;
	bool IsPendingAttach() const;

protected:
	GfObjHandle ObjHandle;
	GfAppendHandles* AppendHandles = nullptr;
	GfObjMountSlot MountSlot = GfObjMountSlot_Weapon;
	GfObjMountType MountType = GfObjMountType_INVALID;
	GfObjMountType PendingMountType = GfObjMountType_INVALID;
	bool bPendingAttach = true;
};

MM_NAMESPACE_END()
