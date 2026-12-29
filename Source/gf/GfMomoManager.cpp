#include "GfMomoManager.h"

#include "GfDataBlade.h"
#include "GfDataObjAcc.h"
#include "GfGameParty.h"
#include "GfMountManager.h"
#include "GfObjFactory.h"
#include "GfObjSetupBlade.h"
#include "GfObjSetupWeapon.h"
#include "GfObjUtil.h"

void GfMomoManager::CreateExtraBlade(uint32 InPartyIndex, uint32 InBladeSlot, uint32 InBladeId, GfObjHandle InDriverObjHandle, bool bInModelCameraClip)
{
	uint32 HomeIndex = This->FindIndex(InBladeId);

	if (HomeIndex == NO_INDEX)
	{
		return;
	}

	for (uint32 i = 0; i < MODE_COUNT; ++i)
	{
		GfMomoModeInfo& ModeInfo = This->ModeInfos[i];

		if (i == HomeIndex)
		{
			ModeInfo.ObjHandle = GfGameParty::GetHandleBlade(InPartyIndex, InBladeSlot);
			ModeInfo.BladeSlot = InBladeSlot;

			This->HomeIndex = i;
			This->CurrentIndex = i;
			This->NextIndex = i;
		}
		else
		{
			GfObjParamsBlade BladeParams;

			BladeParams.Use = GfObjUse_PartyMomo;
			BladeParams.Id = ModeInfo.BladeId;
			BladeParams.PartyIndex = InPartyIndex;
			BladeParams.Scale = GfDataBlade::GetScale(ModeInfo.BladeId);
			BladeParams.bStay = true;
			BladeParams.bStaying = false;
			BladeParams.MasterObjHandle = InDriverObjHandle;

			GfObjHandle BladeObjHandle = GfObjFactory::CreateBlade(BladeParams);

			ModeInfo.ObjHandle = BladeObjHandle;
			ModeInfo.bExtra = true;
			ModeInfo.BladeSlot = GF_DRIVER_BLADE_SLOT_MOMO;

			if (not GfObjUtil::GetMountHandle(BladeObjHandle, GfObjMountSlot_Weapon))
			{
				GfMountHandle MountHandle = GfMountManager::CreateMount(InDriverObjHandle, BladeObjHandle, GfObjMountSlot_Weapon, GfObjMountType_In);

				GfMountManager::AddMountHandle(BladeObjHandle, MountHandle);
			}

			GfDataObjAcc BladeDataAcc(BladeObjHandle);

			if (uint32 WeaponItemId = BladeDataAcc.GetWeaponItemId())
			{
				GfObjParamsWeapon WeaponParams;

				WeaponParams.Use = GfObjUse_PartyMomo;
				WeaponParams.Id = WeaponItemId;
				WeaponParams.PartyIndex = InPartyIndex;
				WeaponParams.BladeId = ModeInfo.BladeId;
				WeaponParams.bStay = true;
				WeaponParams.PartyOwnerObjHandle = InDriverObjHandle;
				WeaponParams.OwnerObjHandle = InDriverObjHandle;
				WeaponParams.MasterObjHandle = BladeObjHandle;
				WeaponParams.bModelCameraClip = bInModelCameraClip;

				GfObjFactory::CreateDriverWeapon(WeaponParams);
			}
		}
	}
}

void GfMomoManager::DestroyExtraBlade(GfObjHandle InObjHandle)
{
	if (not IsMomo(InObjHandle))
	{
		return;
	}

	This->DestroyExtraObj();
	This->HomeIndex = NO_INDEX;
	This->CurrentIndex = NO_INDEX;
	This->NextIndex = NO_INDEX;
}

bool GfMomoManager::IsEnable()
{
#ifdef SWITCH2_EDITION
	return true;
#else
	return false;
#endif
}

bool GfMomoManager::IsMomo(uint32 InBladeId)
{
	return This->FindIndex(InBladeId) != NO_INDEX;
}

bool GfMomoManager::IsMomo(GfObjHandle InObjHandle)
{
	return This->FindIndex(InObjHandle) != NO_INDEX;
}

uint32 GfMomoManager::GetOtherBladeId(uint32 InBladeId)
{
	switch (InBladeId)
	{
		case GfBladeId_Momo:
			return GfBladeId_MomoImaginary;
		case GfBladeId_MomoImaginary:
			return GfBladeId_Momo;
		default:
			return 0;
	}
}

void GfMomoManager::AddOtherBladeId(GfBladeIdList& InOutBladeIds)
{
	bool bMomo = InOutBladeIds.Contains(GfBladeId_Momo);
	bool bMomoImaginary = InOutBladeIds.Contains(GfBladeId_MomoImaginary);

	if (bMomo and not bMomoImaginary)
	{
		InOutBladeIds.Add(GfBladeId_MomoImaginary);
	}
	else if (bMomoImaginary and not bMomo)
	{
		InOutBladeIds.Add(GfBladeId_Momo);
	}
}

uint32 GfMomoManager::GetHomeBladeId(uint32 InBladeId)
{
	if (This->HomeIndex == NO_INDEX or not IsMomo(InBladeId))
	{
		return InBladeId;
	}

	return This->ModeInfos[This->HomeIndex].BladeId;
}

uint32 GfMomoManager::GetHomeBladeSlot(uint32 InBladeSlot)
{
	if (This->HomeIndex == NO_INDEX or InBladeSlot != GF_DRIVER_BLADE_SLOT_MOMO)
	{
		return InBladeSlot;
	}

	return This->ModeInfos[This->HomeIndex].BladeSlot;
}

GfObjHandle GfMomoManager::GetHomeObjHandle(GfObjHandle InObjHandle)
{
	if (This->HomeIndex == NO_INDEX or not IsMomo(InObjHandle))
	{
		return InObjHandle;
	}

	return This->ModeInfos[This->HomeIndex].ObjHandle;
}

void GfMomoManager::SetCurrent(GfObjHandle InObjHandle)
{
	uint32 Index = This->FindIndex(InObjHandle);

	if (Index != NO_INDEX)
	{
		This->CurrentIndex = Index;
	}
}

void GfMomoManager::ResetCurrent(GfObjHandle InObjHandle)
{
	if (This->HomeIndex != NO_INDEX and IsMomo(InObjHandle))
	{
		This->CurrentIndex = This->HomeIndex;
		This->NextIndex = This->HomeIndex;
	}
}

uint32 GfMomoManager::GetCurrentBladeId(uint32 InBladeId)
{
	if (This->CurrentIndex == NO_INDEX or not IsMomo(InBladeId))
	{
		return InBladeId;
	}

	return This->ModeInfos[This->CurrentIndex].BladeId;
}

uint32 GfMomoManager::GetCurrentBladeSlot(uint32 InBladeId, uint32 InBladeSlot)
{
	if (This->CurrentIndex == NO_INDEX or not IsMomo(InBladeId))
	{
		return InBladeSlot;
	}

	return This->ModeInfos[This->CurrentIndex].BladeSlot;
}

GfObjHandle GfMomoManager::GetCurrentObjHandle(GfObjHandle InObjHandle)
{
	if (This->CurrentIndex == NO_INDEX or not IsMomo(InObjHandle))
	{
		return InObjHandle;
	}

	return This->ModeInfos[This->CurrentIndex].ObjHandle;
}

void GfMomoManager::SetNext(GfObjHandle InObjHandle)
{
	uint32 Index = This->FindIndex(InObjHandle);

	if (Index != NO_INDEX)
	{
		This->NextIndex = Index;
	}
}

GfObjHandle GfMomoManager::GetNextObjHandle(GfObjHandle InObjHandle)
{
	if (This->NextIndex == NO_INDEX or not IsMomo(InObjHandle))
	{
		return InObjHandle;
	}

	return This->ModeInfos[This->NextIndex].ObjHandle;
}

const GfMomoModeInfo* GfMomoManager::GetModeInfo(uint32 InBladeId)
{
	uint32 Index = This->FindIndex(InBladeId);

	return Index != NO_INDEX ? &This->ModeInfos[Index] : nullptr;
}

const GfMomoModeInfo* GfMomoManager::GetModeInfo(GfObjHandle InObjHandle)
{
	uint32 Index = This->FindIndex(InObjHandle);

	return Index != NO_INDEX ? &This->ModeInfos[Index] : nullptr;
}

const GfMomoModeInfo* GfMomoManager::GetModeInfoBySlot(uint32 InBladeSlot)
{
	for (const GfMomoModeInfo& ModeInfo : This->ModeInfos)
	{
		if (ModeInfo.BladeSlot == InBladeSlot)
		{
			return &ModeInfo;
		}
	}

	return nullptr;
}

const GfMomoModeInfo& GfMomoManager::GetModeInfoByIndex(uint32 InIndex)
{
	return This->ModeInfos[InIndex];
}

GfMomoManager::GfMomoManager()
{
	ModeInfos[0].BladeId = GfBladeId_Momo;
	ModeInfos[1].BladeId = GfBladeId_MomoImaginary;
}

GfMomoManager::~GfMomoManager()
{
	DestroyExtraObj();
}

uint32 GfMomoManager::FindIndex(uint32 InBladeId) const
{
	for (uint32 i = 0; i < MODE_COUNT; ++i)
	{
		if (ModeInfos[i].BladeId == InBladeId)
		{
			return i;
		}
	}

	return NO_INDEX;
}

uint32 GfMomoManager::FindIndex(GfObjHandle InObjHandle) const
{
	if (InObjHandle)
	{
		for (uint32 i = 0; i < MODE_COUNT; ++i)
		{
			if (ModeInfos[i].ObjHandle == InObjHandle)
			{
				return i;
			}
		}
	}

	return NO_INDEX;
}

void GfMomoManager::DestroyExtraObj()
{
	for (GfMomoModeInfo& ModeInfo : ModeInfos)
	{
		if (ModeInfo.bExtra)
		{
			GfObjUtil::Destroy(ModeInfo.ObjHandle);

			ModeInfo.ObjHandle = GfObjHandle();
			ModeInfo.bExtra = false;
		}
	}
}
