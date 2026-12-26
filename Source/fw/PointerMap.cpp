#include "PointerMap.h"

fw::PointerMap::PointerMap()
{
}

fw::PointerMap::~PointerMap()
{
	Finalize();
}

void fw::PointerMap::Initialize(mm::MemHandle InMemHandle, uint32 InCapacity)
{
	Entries.Initialize(InMemHandle, InCapacity);
}

void fw::PointerMap::Finalize()
{
	Entries.Finalize();
	EntryCount = 0;
}

void fw::PointerMap::SetHandleBitCount(uint32 InBitCount)
{
	HandleCounter.Initialize(1, (1ULL << InBitCount) - 1);
}

uint32 fw::PointerMap::Add(const void* InPointer)
{
	int32 Index = NO_INDEX;
	uint32 Handle = 0;

	for (uint32 i = 0; i < Entries.GetSize(); ++i)
	{
		Handle = HandleCounter.Next();

		if (not Entries[Handle % Entries.GetSize()].Pointer)
		{
			Index = Handle % Entries.GetSize();

			break;
		}
	}

	if (Index == NO_INDEX)
	{
		return 0;
	}

	fw::PointerMapEntry& Entry = Entries[Index];

	Entry.Pointer = const_cast<void*>(InPointer);
	Entry.Handle = Handle;

	EntryCount++;

	return Handle;
}

void fw::PointerMap::Remove(uint32 InHandle)
{
	if (not Entries.GetSize())
	{
		return;
	}

	uint32 Index = (InHandle & HandleCounter.GetMax()) % Entries.GetSize();
	fw::PointerMapEntry& Entry = Entries[Index];

	if (Entry.Pointer and Entry.Handle == InHandle)
	{
		Entry.Pointer = nullptr;
		Entry.Handle = 0;
		--EntryCount;
	}
	else
	{
		mm::Log::Warning("Framework", "Invalid pointer map handle %x", InHandle);
	}
}

uint32 fw::PointerMap::GetSize() const
{
	return EntryCount;
}

uint32 fw::PointerMap::GetHandle(const void* InPointer)
{
	if (not InPointer)
	{
		return 0;
	}

	for (uint32 i = 0; i < Entries.GetSize(); ++i)
	{
		const fw::PointerMapEntry& Entry = Entries[i];

		if (Entry.Pointer == InPointer)
		{
			return Entry.Handle;
		}
	}

	return 0;
}

void* fw::PointerMap::GetValue(uint32 InHandle) const
{
	if (not InHandle)
	{
		return nullptr;
	}

	if (not Entries.GetSize())
	{
		return nullptr;
	}

	uint32 Index = (InHandle & HandleCounter.GetMax()) % Entries.GetSize();
	const fw::PointerMapEntry& Entry = Entries[Index];

	if (Entry.Handle == InHandle)
	{
		return Entry.Pointer;
	}
	else
	{
		return nullptr;
	}
}

bool fw::PointerMap::IsValid(uint32 InHandle) const
{
	if (not InHandle)
	{
		return false;
	}

	if (not Entries.GetSize())
	{
		return false;
	}

	uint32 Index = (InHandle & HandleCounter.GetMax()) % Entries.GetSize();
	const fw::PointerMapEntry& Entry = Entries[Index];

	return Entry.Handle == InHandle;
}

void* fw::PointerMap::Iter(fw::PointerMapIterator& InOutIterator) const
{
	for (uint32 i = InOutIterator.Index + 1; i < Entries.GetSize(); ++i)
	{
		if (Entries[i].Handle and Entries[i].Pointer)
		{
			InOutIterator.Index = i;

			return Entries[i].Pointer;
		}
	}

	return nullptr;
}

bool fw::PointerMap::IsFull() const
{
	return Entries.GetSize() == EntryCount;
}
