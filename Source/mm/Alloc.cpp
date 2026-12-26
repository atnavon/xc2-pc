#include "Alloc.h"

#include "CallStackManager.h"
#include "MemManager.h"

void mm::CallStackDump()
{
	mm::CallStackManager::Dump();
}

mm::CallStack* mm::CallStackAlloc()
{
	return mm::CallStackManager::Alloc(1);
}

void mm::CallStackFree(mm::CallStack* InCallStack)
{
	mm::CallStackManager::Free(InCallStack);
}

void mm::CallStackDump(mm::CallStack* InCallStack)
{
	mm::CallStackManager::Dump(InCallStack);
}

void* mm::Allocate(mm::MemHandle InMemHandle, uint64 InSize, uint32 InAlignment, const mm::CallInfo& InCallInfo, const mm::TypeInfo& InTypeInfo)
{
	return mm::MemManager::Allocate(InMemHandle, InSize, InAlignment, InCallInfo, InTypeInfo);
}

void mm::Deallocate(mm::MemHandle InMemHandle, void* InPtr)
{
	mm::MemManager::Deallocate(InMemHandle, InPtr);
}

mm::MemHandle mm::CreateMemSection(mm::MemHandle InMemHandle, uint64 InSize, const char* InName, mm::MemSectionFlags InFlags)
{
	return mm::MemManager::CreateSection(InMemHandle, InSize, MM_DEFAULT_ALIGNMENT, InName, InFlags);
}

mm::MemHandle mm::CreateMemSection(mm::MemHandle InMemHandle, uint64 InSize, uint32 InAlignment, const char* InName, mm::MemSectionFlags InFlags)
{
	return mm::MemManager::CreateSection(InMemHandle, InSize, InAlignment, InName, InFlags);
}

void mm::DeleteMemSection(mm::MemHandle InMemHandle)
{
	mm::MemManager::DeleteSection(InMemHandle);
}

void mm::SafeDeleteMemSection(mm::MemHandle& InOutMemHandle)
{
	if (InOutMemHandle)
	{
		mm::MemManager::DeleteSection(InOutMemHandle);

		InOutMemHandle = nullptr;
	}
}
