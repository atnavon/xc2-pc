#pragma once

#include "fw.h"

#include "mm/Counter.h"
#include "mm/FixedArray.h"

MM_NAMESPACE(fw)

struct PointerMapEntry
{
	void* Pointer;
	uint32 Handle;
};

struct PointerMapIterator
{
	uint32 Index = NO_INDEX;
};

class PointerMap : public mm::NoCopy
{
public:
	PointerMap();
	~PointerMap();
	void Initialize(mm::MemHandle InMemHandle, uint32 InCapacity);
	void Finalize();
	void SetHandleBitCount(uint32 InBitCount);
	uint32 Add(const void* InPointer);
	void Remove(uint32 InHandle);
	uint32 GetSize() const;
	uint32 GetHandle(const void* InPointer);
	void* GetValue(uint32 InHandle) const;
	bool IsValid(uint32 InHandle) const;
	void* Iter(fw::PointerMapIterator& InOutIterator) const;
	bool IsFull() const;

	template <typename TType>
	TType* GetValue(uint32 InHandle) const
	{
		return mm::Cast<TType>(GetValue(InHandle));
	}

	template <typename TType>
	TType* Iter(fw::PointerMapIterator& InOutIterator) const
	{
		return mm::Cast<TType>(Iter(InOutIterator));
	}

private:
	mm::FixedArray<fw::PointerMapEntry> Entries;
	uint32 EntryCount = 0;
	mm::Counter<uint32> HandleCounter;
};

MM_NAMESPACE_END()
