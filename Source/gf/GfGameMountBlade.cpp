#include "GfGameMountBlade.h"

#include "GfAppendHandles.h"
#include "GfObjUtil.h"

GfGameMountBlade::GfGameMountBlade(GfAppendHandles* InAppendHandles, GfObjHandle InObjHandle, GfObjHandle InBladeObjHandle, GfObjMountSlot InMountSlot, GfObjMountType InMountType)
	: GfGameMount(InAppendHandles, InObjHandle, InMountSlot, InMountType)
{
	BladeObjHandle = InBladeObjHandle;
}

GfGameMountBlade::~GfGameMountBlade()
{
}

bool GfGameMountBlade::ExecMount(GfObjMountType InMountType)
{
	if (GfGameMount::ExecMount(InMountType))
	{
		return true;
	}

	if (InMountType == GfObjMountType_Blade)
	{
		if (GfObjUtil::GetObj(BladeObjHandle))
		{
			Detach();
			Attach(GfObjMountType_Blade, BladeObjHandle);

			MountType = GfObjMountType_Blade;
		}

		return true;
	}

	return false;
}

bool GfGameMountBlade::UpdateWeaponOwner(GfObjMountType InMountType)
{
	if (GfGameMount::UpdateWeaponOwner(InMountType))
	{
		return true;
	}

	if (InMountType == GfObjMountType_Blade)
	{
		SetWeaponOwner(BladeObjHandle);

		return true;
	}

	return false;
}

GfObjHandle GfGameMountBlade::GetObjHandle(GfObjMountType InMountType)
{
	if (GfObjHandle MountObjHandle = GfGameMount::GetObjHandle(InMountType))
	{
		return MountObjHandle;
	}

	if (InMountType == GfObjMountType_Blade)
	{
		return BladeObjHandle;
	}

	return GfObjHandle();
}

GfAppendInfo* GfGameMountBlade::GetAppendInfo()
{
	if (GfAppendInfo* AppendInfo = GfObjUtil::GetAppendInfo(BladeObjHandle, MountSlot))
	{
		return AppendInfo;
	}

	return GfGameMount::GetAppendInfo();
}
