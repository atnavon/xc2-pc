#pragma once

#include "mm.h"

#include "MemCommon.h"

MM_NAMESPACE(mm)

class MemManager : public mm::NoInstance
{
public:
	static void Initialize();
	static void Finalize();
	static mm::MemHandle CreateSection(mm::MemHandle InMemHandle, void* InAddr, uint64 InSize, const char* InName, mm::MemSectionFlags InFlags);
	static mm::MemHandle CreateSection(mm::MemHandle InMemHandle, void* InAddr, uint64 InSize, mm::IMemAllocator* InAllocator, const char* InName, mm::MemSectionFlags InFlags);
	static mm::MemHandle CreateSection(mm::MemHandle InMemHandle, uint64 InSize, uint32 InAlignment, const char* InName, mm::MemSectionFlags InFlags);
	static void DeleteSection(mm::MemHandle InMemHandle);
	static void* Allocate(mm::MemHandle InMemHandle, uint64 InSize, uint32 InAlignment, const mm::CallInfo& InCallInfo, const mm::TypeInfo& InTypeInfo);
	static void Deallocate(mm::MemHandle InMemHandle, void* InPtr);
	static bool GetMemInfo(mm::MemHandle InMemHandle, mm::MemInfo& OutInfo);
#if MM_MEM_DEBUG
	static void DumpMemoryState(uint32 InTag, bool bInDumpAllocs);
	static void DumpMemoryState(mm::MemHandle InMemHandle, uint32 InTag, bool bInDumpAllocs);
	static uint32 GetDefaultMemoryTag();
	static void SetDefaultMemoryTag(uint32 InTag);
	static void TagMemory(uint32 InTag);
	static void TagMemory(mm::MemHandle InMemHandle, uint32 InTag);
#endif
};

MM_NAMESPACE_END()
