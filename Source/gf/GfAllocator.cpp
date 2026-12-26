#include "GfAllocator.h"

#include "GfAssetManager.h"
#include "GfSlotMapping.h"

GfAllocator::GfAllocator()
{
}

GfAllocator::~GfAllocator()
{
}

void* GfAllocator::IAllocator_Allocate(uint64 InSize, uint32 InAlignment, const mm::CallInfo& InCallInfo, const mm::TypeInfo& InTypeInfo)
{
	if (InSize > 0x20000)
	{
		if (GfSlotMapping* SlotMapping = GfAssetManager::GetSlotMapping())
		{
			if (void* Ptr = SlotMapping->Allocate(InSize))
			{
				return Ptr;
			}
		}
	}

	return mm::Allocate(GfMem_Program, InSize, InAlignment, InCallInfo, InTypeInfo);
}

void GfAllocator::IAllocator_Deallocate(void* InAddress)
{
	if (GfSlotMapping* SlotMapping = GfAssetManager::GetSlotMapping())
	{
		if (SlotMapping->Deallocate(InAddress))
		{
			return;
		}
	}

	mm::Deallocate(GfMem_Program, InAddress);
}
