#include "GfSlotMapping.h"

#include "GfAssetManager.h"
#include "GfAssetPack.h"
#include "GfAssetUtil.h"
#include "GfSlotAll.h"
#include "GfSlotAllocator.h"
#include "GfSlotBase.h"

#include "mm/MemManager.h"

GfSlotMapping::GfSlotMapping()
{
	SlotAll = mm::New<GfSlotAll>(MM_TAG_ALLOC(GfMem_Initial));
	MasterAllocator = mm::New<GfSlotAllocator>(MM_TAG_ALLOC(GfMem_Initial));
}

GfSlotMapping::~GfSlotMapping()
{
	mm::Delete(GfMem_Initial, MasterAllocator);
	mm::Delete(GfMem_Initial, SlotAll);
}

void GfSlotMapping::Initialize(mm::MemHandle InMemHandle, uint64 InSize)
{
	MasterAllocator->Setup("SLOT_ALL", InMemHandle, InSize, MM_DEFAULT_ALIGNMENT, false);

	SlotAll->CreateSlots(GfAssetType_Map, 1, "SLOT_MA", 0x22A0000, MasterAllocator, false);
	SlotAll->CreateSlots(GfAssetType_Driver, 8, "SLOT_PC", 0x28000, MasterAllocator, false);
	SlotAll->CreateSlots(GfAssetType_DriverMot, 72, "SLOT_PM", 0x78000, MasterAllocator, false);
	SlotAll->CreateSlots(GfAssetType_Blade, 22, "SLOT_BL", 0x28000, MasterAllocator, false);
	SlotAll->CreateSlots(GfAssetType_BladeMot, 304, "SLOT_BM", 0x4A000, MasterAllocator, false);
	SlotAll->CreateSlots(GfAssetType_Weapon, 168, "SLOT_WP", 0x20000, MasterAllocator, false);
	SlotAll->CreateSlots(GfAssetType_WeaponMot, 204, "SLOT_WM", 0x50000, MasterAllocator, false);
	SlotAll->CreateSlots(GfAssetType_WeaponEff, 512, "SLOT_WE", 0x20000, MasterAllocator, false);
	SlotAll->CreateSlots(GfAssetType_Npc, 160, "SLOT_EN", 0x4000, MasterAllocator, false);
	SlotAll->CreateSlots(GfAssetType_NpcMot, 528, "SLOT_EM", 0x20000, MasterAllocator, false);
	SlotAll->CreateSlots(GfAssetType_NpcArc, 160, "SLOT_EA", 0x2000, MasterAllocator, false);
	SlotAll->CreateSlots(GfAssetType_NpcEff, 240, "SLOT_EF", 0x20000, MasterAllocator, false);
	SlotAll->CreateSlots(GfAssetType_FieldObj, 32, "SLOT_FO", 0x20000, MasterAllocator, false);
	SlotAll->CreateSlots(GfAssetType_MapObj, 300, "SLOT_MO", 0x30000, MasterAllocator, false);
	SlotAll->CreateSlots(GfAssetType_Option, 304, "SLOT_OP", 0x14000, MasterAllocator, false);
	SlotAll->CreateSlots(GfAssetType_Temp, 1304, "SLOT_TP", 0x10000, MasterAllocator, false);
	SlotAll->CreateSlots(GfAssetType_Sound, 150, "SLOT_SE", 0x40000, MasterAllocator, false);

	TempMemoryBottom = (*SlotAll->GetSlots(GfAssetType_Temp).Front())->GetBuffer();
	TempMemoryTop = (*SlotAll->GetSlots(GfAssetType_Temp).Back())->GetBuffer();
}

void GfSlotMapping::Finalize()
{
	while (not LoadRequests.IsEmpty())
	{
		GfSleepTicks();
	}

	SlotAll->DestroySlots();
	MasterAllocator->Cleanup();
}

void GfSlotMapping::Update(const fw::UpdateInfo& InUpdateInfo)
{
	for (auto Iter = LoadRequests.Iter(); Iter; ++Iter)
	{
		GfSlotLoadRequest& LoadRequest = *Iter;

		if (LoadRequest.TimeoutTime > 0.0f)
		{
			LoadRequest.TimeoutTime -= InUpdateInfo.ElapsedGameTime;

			if (LoadRequest.TimeoutTime <= 0.0f)
			{
				if (LoadRequest.AssetPack->ChangeBackupAssetType())
				{
					LoadRequest.TimeoutTime = 0.5f;
				}
				else
				{
					LoadRequest.TimeoutTime = 0.0f;

					LoadRequest.AssetPack->SetTimeout();
				}
			}
		}

		GfSlotHandle SlotHandle = LoadRequest.AssetPack->GetSlotHandle();
		bool bFreeSlot = SetupFreeSlot(LoadRequest);

		if (not SlotHandle and not bFreeSlot)
		{
			LoadRequest.AssetPack->SetFullResource(true);
		}
		else
		{
			LoadRequest.AssetPack->SetFullResource(false);
			LoadRequest.AssetPack->Release();

			Iter.RemoveCurrent();
		}
	}
}

void GfSlotMapping::RequestSlotLoad(GfAssetHandle InAssetHandle, GfAssetPack* InAssetPack)
{
	for (const GfSlotLoadRequest& LoadRequest : LoadRequests)
	{
		if (LoadRequest.AssetPack == InAssetPack)
		{
			return;
		}
	}

	InAssetPack->AddRef();

	GfSlotLoadRequest& LoadRequest = LoadRequests.InsertWhere([Priority = InAssetPack->GetPriority()](const GfSlotLoadRequest& LoadRequest)
	{
		return Priority >= LoadRequest.AssetPack->GetPriority();
	});

	LoadRequest.AssetHandle = InAssetHandle;
	LoadRequest.AssetPack = InAssetPack;
	LoadRequest.TimeoutTime = 0.5f;
}

void GfSlotMapping::ReleaseSlot(GfSlotHandle InHandle)
{
	SlotAll->ReleaseSlot(InHandle);
}

bool GfSlotMapping::SetupFreeSlot(GfSlotLoadRequest& InRequest)
{
	if (GfSlotHandle SlotHandle = InRequest.AssetPack->GetSlotHandle())
	{
		GfAssetManager::LoadStart(InRequest.AssetPack, SlotAll->GetSlot(SlotHandle));

		return true;
	}

	if (GfAssetManager::IsExistSameAsset(InRequest.AssetPack))
	{
		return false;
	}

	uint32 Priority = InRequest.AssetPack->GetPriority();
	GfAssetType AssetType = InRequest.AssetPack->GetAssetType();
	uint32 FileSize = InRequest.AssetPack->GetNeedLoadFileSize(SlotAll->GetBlockSize(AssetType));

	InRequest.AssetPack->SetSlotCount(SlotAll->GetSlotCount(AssetType, FileSize));

	if (GfSlotHandle SlotHandle = SlotAll->SetupSlotSize(AssetType, FileSize, Priority))
	{
		InRequest.AssetPack->SetSlotHandle(SlotHandle);

		GfAssetManager::LoadStart(InRequest.AssetPack, SlotAll->GetSlot(SlotHandle));

		return true;
	}

	GfAssetManager::DestroySlotCache(AssetType);

	if (InRequest.LoadFailFrameCounter < 999)
	{
		InRequest.LoadFailFrameCounter++;
	}

	return InRequest.AssetPack->GetUseCount() <= 1 and GfAssetUtil::IsDestroyObj(InRequest.AssetHandle);
}

void* GfSlotMapping::Allocate(uint32 InSize)
{
	return SlotAll->Allocate(GfAssetType_Temp, InSize);
}

bool GfSlotMapping::Deallocate(void* InAddress)
{
	if (InAddress < TempMemoryBottom)
	{
		return false;
	}

	if (InAddress > TempMemoryTop)
	{
		return false;
	}

	SlotAll->Deallocate(InAddress);

	return true;
}

bool GfSlotMapping::IsExistData(GfSlotHandle InHandle) const
{
	return SlotAll->IsExistData(InHandle);
}

bool GfSlotMapping::IsRequest(GfAssetPack* InAssetPack) const
{
	for (const GfSlotLoadRequest& Request : LoadRequests)
	{
		if (Request.AssetPack == InAssetPack)
		{
			return true;
		}
	}

	return false;
}
