#pragma once

#include "gf.h"

#include "mm/IAllocator.h"
#include "mm/InlineList.h"
#include "mm/InlineString.h"

MM_NAMESPACE(gf)

class GfSlotAllocator : public mm::NoCopy, public mm::IAllocator
{
public:
	GfSlotAllocator();
	virtual ~GfSlotAllocator() override;
	virtual void* IAllocator_Allocate(uint64 InSize, uint32 InAlignment, const mm::CallInfo& InCallInfo, const mm::TypeInfo& InTypeInfo) override;
	virtual void IAllocator_Deallocate(void* InAddress) override;
	void Setup(const char* InName, mm::MemHandle InMemHandle, uint32 InSize, uint32 InAlignment, bool bInDebug);
	void Cleanup();
	void Resize(uint32 InSize);
	uint32 GetBlockSize() const;
	uint32 GetAllocCount() const;
	void* GetBuffer() const;

private:
	mm::MemHandle MemHandle;
	uint32 AllocCount = 0;
	uint32 BlockMax = 0;
	uint32 BlockSize = 0;
	uint32 BufferSize = 0;
	void* Buffer = nullptr;
	uint32* BlockCounts = nullptr;
	mm::InlineList<uint32, 64> FreeBlockIndices;
	bool bDebug = true;
	mm::Str64 Name;
};

MM_NAMESPACE_END()
