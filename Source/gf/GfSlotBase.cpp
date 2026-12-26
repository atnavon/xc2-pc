#include "GfSlotBase.h"

#include "mm/Lock.h"

static mm::Lock SlotLock;

GfSlotBase::GfSlotBase(const char* InName, GfSlotAllocator* InAllocator, uint32 InSize, bool bInDebug)
{
	SlotSize = InSize;
	bDebug = bInDebug;

	Allocator.Setup(InName, InAllocator, InSize, MM_DEFAULT_ALIGNMENT, bInDebug);
}

GfSlotBase::~GfSlotBase()
{
	MM_SCOPED_LOCK(SlotLock);

	Allocator.Cleanup();
}

void* GfSlotBase::IAllocator_Allocate(uint64 InSize, uint32 InAlignment, const mm::CallInfo& InCallInfo, const mm::TypeInfo& InTypeInfo)
{
	MM_SCOPED_LOCK(SlotLock);

	return Allocator.IAllocator_Allocate(InSize, InAlignment, InCallInfo, InTypeInfo);
}

void GfSlotBase::IAllocator_Deallocate(void* InAddress)
{
	MM_SCOPED_LOCK(SlotLock);

	return Allocator.IAllocator_Deallocate(InAddress);
}

void GfSlotBase::ReleaseSlot()
{
	MM_SCOPED_LOCK(SlotLock);

	Handle = GfSlotHandle();
	ParentSlot = nullptr;
	SlotCount = 1;
	Allocator.Resize(SlotSize);
}

void GfSlotBase::SetSlotCount(uint32 InCount)
{
	MM_SCOPED_LOCK(SlotLock);

	if (not Allocator.GetAllocCount())
	{
		SlotCount = InCount;

		Allocator.Resize(SlotSize * InCount);
	}
}

void GfSlotBase::SetParentSlot(GfSlotBase* InSlot)
{
	MM_SCOPED_LOCK(SlotLock);

	ParentSlot = InSlot;
}

void GfSlotBase::SetHandle(GfSlotHandle InHandle, uint32 InPriority)
{
	MM_SCOPED_LOCK(SlotLock);

	Handle = InHandle;
	Priority = InPriority;
}

GfSlotHandle GfSlotBase::GetHandle() const
{
	MM_SCOPED_LOCK(SlotLock);

	return Handle;
}

uint32 GfSlotBase::GetBlockSize() const
{
	MM_SCOPED_LOCK(SlotLock);

	return Allocator.GetBlockSize();
}

uint32 GfSlotBase::GetSlotSize() const
{
	MM_SCOPED_LOCK(SlotLock);

	return SlotSize;
}

uint32 GfSlotBase::GetSlotCount() const
{
	MM_SCOPED_LOCK(SlotLock);

	return SlotCount;
}

void* GfSlotBase::GetBuffer() const
{
	MM_SCOPED_LOCK(SlotLock);

	return Allocator.GetBuffer();
}

bool GfSlotBase::IsExistData() const
{
	MM_SCOPED_LOCK(SlotLock);

	return Allocator.GetAllocCount() != 0;
}

bool GfSlotBase::IsChildSlot() const
{
	MM_SCOPED_LOCK(SlotLock);

	return ParentSlot != nullptr;
}
