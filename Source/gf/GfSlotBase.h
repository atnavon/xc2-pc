#pragma once

#include "gf.h"

#include "GfSlotAllocator.h"

MM_NAMESPACE(gf)

class GfSlotBase : public mm::NoCopy, public mm::IAllocator
{
public:
	explicit GfSlotBase(const char* InName, GfSlotAllocator* InAllocator, uint32 InSize, bool bInDebug);
	virtual ~GfSlotBase() override;
	virtual void* IAllocator_Allocate(uint64 InSize, uint32 InAlignment, const mm::CallInfo& InCallInfo, const mm::TypeInfo& InTypeInfo) override;
	virtual void IAllocator_Deallocate(void* InAddress) override;
	void ReleaseSlot();
	void SetSlotCount(uint32 InCount);
	void SetParentSlot(GfSlotBase* InSlot);
	void SetHandle(GfSlotHandle InHandle, uint32 InPriority);
	GfSlotHandle GetHandle() const;
	uint32 GetBlockSize() const;
	uint32 GetSlotSize() const;
	uint32 GetSlotCount() const;
	void* GetBuffer() const;
	bool IsExistData() const;
	bool IsChildSlot() const;

private:
	GfSlotHandle Handle;
	uint32 SlotSize = 0;
	uint32 SlotCount = 1;
	uint32 Priority = 0;
	bool bDebug = false;
	GfSlotAllocator Allocator;
	GfSlotBase* ParentSlot = nullptr;
};

MM_NAMESPACE_END()
