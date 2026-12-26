#include "GfSlotAll.h"

#include "GfAssetCommon.h"
#include "GfSlotBase.h"

#include "mm/InlineString.h"

GfSlotAll::GfSlotAll()
{
}

GfSlotAll::~GfSlotAll()
{
}

void GfSlotAll::CreateSlots(GfAssetType InAssetType, uint32 InCount, const char* InName, uint32 InSize, GfSlotAllocator* InParentAllocator, bool bInDebug)
{
	mm::FixedVector<GfSlotBase*>& Slots = GetSlots(InAssetType);

	Slots.Initialize(GfMem_Initial, InCount);
	Slots.Resize(InCount);

	for (uint32 i = 0; i < InCount; ++i)
	{
		Slots[i] = mm::New<GfSlotBase>(MM_TAG_ALLOC(GfMem_Initial), mm::Str16::Format("%s%d", InName, i + 1), InParentAllocator, InSize, bInDebug);
	}
}

void GfSlotAll::DestroySlots()
{
	for (uint32 i = 0; i < mm::CountOf(AssetTypeSlots); ++i)
	{
		mm::FixedVector<GfSlotBase*>& Slots = AssetTypeSlots[i];

		for (uint32 j = 0; j < Slots.GetSize(); ++j)
		{
			mm::Delete(GfMem_Initial, Slots[j]);
		}

		Slots.Clear();
	}
}

void* GfSlotAll::Allocate(GfAssetType InAssetType, uint32 InSize)
{
	mm::FixedVector<GfSlotBase*>& Slots = GetSlots(InAssetType);

	if (Slots.IsEmpty())
	{
		return nullptr;
	}

	uint32 SlotSize = Slots[0]->GetSlotSize();
	uint32 SlotCount = 0;

	SlotCount = InSize / SlotSize;

	if (not SlotCount or (InSize % SlotSize))
	{
		SlotCount++;
	}

	GfSlotHandle Handle = SetupSlotCountTail(InAssetType, SlotCount, 0);

	if (not Handle)
	{
		return nullptr;
	}

	return GetSlot(Handle, 0)->GetBuffer();
}

void GfSlotAll::Deallocate(void* InAddress)
{
	for (uint32 i = 0; i < mm::CountOf(AssetTypeSlots); ++i)
	{
		mm::FixedVector<GfSlotBase*>& Slots = AssetTypeSlots[i];

		if (Slots.IsEmpty())
		{
			continue;
		}

		void* FirstAddress = Slots[0]->GetBuffer();
		void* LastAddress = Slots[Slots.GetSize() - 1]->GetBuffer();

		if (InAddress >= FirstAddress and InAddress <= LastAddress)
		{
			for (int32 j = Slots.GetSize() - 1; j >= 0; --j)
			{
				GfSlotBase* Slot = Slots[j];

				if (Slot->GetBuffer() == InAddress)
				{
					ReleaseSlot(Slot->GetHandle());

					return;
				}
			}
		}
	}
}

GfSlotHandle GfSlotAll::SetupSlotSize(GfAssetType InAssetType, uint32 InSize, uint32 InPriority)
{
	mm::FixedVector<GfSlotBase*>& Slots = GetSlots(InAssetType);

	if (Slots.IsEmpty())
	{
		return GfSlotHandle();
	}

	uint32 SlotSize = Slots[0]->GetSlotSize();
	uint32 SlotCount = 0;

	SlotCount = InSize / SlotSize;

	if (not SlotCount or (InSize % SlotSize))
	{
		SlotCount++;
	}

	return SetupSlotCount(InAssetType, SlotCount, InPriority);
}

GfSlotHandle GfSlotAll::SetupSlotCount(GfAssetType InAssetType, uint32 InCount, uint32 InPriority)
{
	mm::FixedVector<GfSlotBase*>& Slots = GetSlots(InAssetType);

	for (int32 i = 0; i <= (int32)Slots.GetSize() - (int32)InCount; ++i)
	{
		bool bRangeFree = true;

		for (uint32 j = 0; j < InCount; ++j)
		{
			if (Slots[i + j]->GetHandle())
			{
				bRangeFree = false;

				break;
			}
		}

		if (not bRangeFree)
		{
			continue;
		}

		GfSlotHandle Handle;

		Handle.Index = i;
		Handle.AssetType = InAssetType;
		Handle.Counter = HandleCounter.Next();

		for (uint32 j = 0; j < InCount; ++j)
		{
			Slots[i + j]->SetHandle(Handle, InPriority);

			if (j > 0)
			{
				Slots[i + j]->SetParentSlot(Slots[i]);
			}
		}

		Slots[i]->SetSlotCount(InCount);

		return Handle;
	}

	return GfSlotHandle();
}

GfSlotHandle GfSlotAll::SetupSlotCountTail(GfAssetType InAssetType, uint32 InCount, uint32 InPriority)
{
	mm::FixedVector<GfSlotBase*>& Slots = GetSlots(InAssetType);

	for (int32 i = Slots.GetSize() - InCount; i >= 0; --i)
	{
		bool bRangeFree = true;

		for (uint32 j = 0; j < InCount; ++j)
		{
			if (Slots[i + j]->GetHandle())
			{
				bRangeFree = false;

				break;
			}
		}

		if (not bRangeFree)
		{
			continue;
		}

		GfSlotHandle Handle;

		Handle.Index = i;
		Handle.AssetType = InAssetType;
		Handle.Counter = HandleCounter.Next();

		for (uint32 j = 0; j < InCount; ++j)
		{
			Slots[i + j]->SetHandle(Handle, InPriority);

			if (j > 0)
			{
				Slots[i + j]->SetParentSlot(Slots[i]);
			}
		}

		Slots[i]->SetSlotCount(InCount);

		return Handle;
	}

	return GfSlotHandle();
}

void GfSlotAll::ReleaseSlot(GfSlotHandle InHandle)
{
	GfSlotBase* Slot = GetSlot(InHandle);
	uint32 Count = Slot->GetSlotCount();

	for (uint32 i = 1; i < Count; ++i)
	{
		GetSlot(InHandle, i)->ReleaseSlot();
	}

	Slot->ReleaseSlot();
}

GfSlotBase* GfSlotAll::GetSlot(GfSlotHandle InHandle, uint32 InIndex)
{
	return GetSlots((GfAssetType)InHandle.AssetType)[InHandle.Index + InIndex];
}

uint32 GfSlotAll::GetBlockSize(GfAssetType InAssetType)
{
	if (InAssetType == GfAssetType_None)
	{
		return 0x8000;
	}

	return GetSlots(InAssetType)[0]->GetBlockSize();
}

uint32 GfSlotAll::GetSlotSize(GfAssetType InAssetType)
{
	mm::FixedVector<GfSlotBase*>& Slots = GetSlots(InAssetType);

	return Slots[0]->GetSlotSize();
}

uint32 GfSlotAll::GetSlotCount(GfAssetType InAssetType)
{
	mm::FixedVector<GfSlotBase*>& Slots = GetSlots(InAssetType);
	uint32 SlotCount = 0;

	for (GfSlotBase* Slot : Slots)
	{
		if (not Slot->IsChildSlot())
		{
			SlotCount++;
		}
	}

	return SlotCount;
}

uint32 GfSlotAll::GetSlotCount(GfAssetType InAssetType, uint32 InSize)
{
	mm::FixedVector<GfSlotBase*>& Slots = GetSlots(InAssetType);

	if (Slots.IsEmpty())
	{
		return 0;
	}

	uint32 SlotSize = Slots[0]->GetSlotSize();
	uint32 SlotCount = InSize / SlotSize;

	if (SlotCount == 0 or InSize % SlotSize != 0)
	{
		SlotCount++;
	}

	return SlotCount;
}

mm::FixedVector<GfSlotBase*>& GfSlotAll::GetSlots(GfAssetType InAssetType)
{
	return AssetTypeSlots[InAssetType];
}

bool GfSlotAll::IsExistData(GfSlotHandle InHandle)
{
	if (not InHandle)
	{
		return false;
	}

	GfSlotBase* Slot = GetSlot(InHandle);

	if (Slot->IsExistData())
	{
		return true;
	}

	uint32 Count = Slot->GetSlotCount();

	for (uint32 i = 1; i < Count; ++i)
	{
		if (GetSlot(InHandle, i)->IsExistData())
		{
			return true;
		}
	}

	return false;
}
