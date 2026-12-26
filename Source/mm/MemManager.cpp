#include "MemManager.h"

#include "BlockAllocator.h"
#include "CallStackManager.h"
#include "DlAllocator.h"
#include "IAllocator.h"
#include "IMemAllocator.h"
#include "InlinePool.h"
#include "InlineString.h"
#include "InlineVector.h"
#include "IntrusiveList.h"
#include "Lock.h"
#include "MemCommon.h"
#include "NullAllocator.h"
#include "PlatformWindows.h"
#include "RWLock.h"

struct MemSectionInfo
{
	MM_INTRUSIVE_LIST_OBJ(MemSectionInfo);
	mm::IMemAllocator* Allocator;
	void* Address;
	uint64 Size;
	uint32 Index;
	mm::MemSectionFlags Flags;
	mutable mm::Lock Lock;
	MemSectionInfo* ParentSection;
	mm::IntrusiveList<MemSectionInfo> Sections;
#if MM_MEM_DEBUG
	uint32 Tag;
	mm::Str128 Name;
	::DWORD ThreadId = 0;
#endif
};

static void LockSection(const MemSectionInfo* InSectionInfo)
{
	if (InSectionInfo->Flags & mm::MemSectionFlag_Multithread)
	{
		InSectionInfo->Lock.Enter();
	}
}

static void UnlockSection(const MemSectionInfo* InSectionInfo)
{
	if (InSectionInfo->Flags & mm::MemSectionFlag_Multithread)
	{
		InSectionInfo->Lock.Leave();
	}
}

static constexpr uint32 SECTIONS_MAX = 512;

static inline MemSectionInfo* SectionInfos[SECTIONS_MAX] = {};
static inline mm::RWLock SectionLock;
static inline void* RootAllocatorBuffer;
static inline mm::DlAllocator RootAllocator;
static inline uint16 SectionCounters[SECTIONS_MAX] = {};
static inline uint32 SectionCount = 0;
static inline mm::IntrusiveList<MemSectionInfo> RootSections;
static inline mm::InlinePool<MemSectionInfo, 512, 0> SectionInfoPool;

#if MM_MEM_DEBUG
static inline uint32 DefaultMemoryTag = 0;

static bool ShouldSkipDumpSection(const MemSectionInfo* InSectionInfo, uint32 InTag)
{
	if (not InTag)
	{
		return false;
	}

	if (InSectionInfo->Tag == InTag)
	{
		return false;
	}

	struct InspectContext
	{
		uint32 Count = 0;
	} Context;

	auto InspectFunction = [](const mm::MemAllocInfo& InAllocInfo, void* InContext)
	{
		InspectContext* Context = mm::Cast<InspectContext>(InContext);

		Context->Count++;
	};

	InSectionInfo->Allocator->IMemAllocator_Inspect(InspectFunction, &Context, InTag);

	if (not Context.Count)
	{
		return true;
	}

	for (const MemSectionInfo* SectionInfo : InSectionInfo->Sections)
	{
		if (not ShouldSkipDumpSection(SectionInfo, InTag))
		{
			return false;
		}
	}

	return true;
}

static const char* StripDirectory(const char* InPath)
{
	const char* FileName = InPath;
	const char* Cursor = InPath;

	while (true)
	{
		if (*Cursor == '\0')
		{
			break;
		}
		else if (*Cursor == '\\')
		{
			FileName = Cursor + 1;
		}

		Cursor++;
	}

	return FileName;
}

static mm::Str32 FormatSize(double InSize)
{
	const char* Units[] =
	{
		"B",
		"KB",
		"MB",
		"GB",
	};

	uint32 UnitIndex = NO_INDEX;

	for (uint32 i = 0; i < mm::CountOf(Units); ++i)
	{
		UnitIndex = i;

		if (InSize < 1024.0)
		{
			break;
		}
		else
		{
			InSize /= 1024.0;
		}
	}

	mm::Str32 Size;

	if (UnitIndex > 1)
	{
		Size.AppendFormat("%.1f", InSize);

		while (Size.EndsWith('0'))
		{
			Size.Remove(Size.GetLength() - 1, 1);
		}

		if (Size.EndsWith('.'))
		{
			Size.Remove(Size.GetLength() - 1, 1);
		}
	}
	else
	{
		Size.AppendFormat("%d", mm::Math::Round(InSize));
	}

	Size.Append(Units[UnitIndex]);

	return Size;
}

static void QueryChildFreeSizeRecursive(const MemSectionInfo* InSectionInfo, uint64& OutFreeSize)
{
	for (const MemSectionInfo* SectionInfo : InSectionInfo->Sections)
	{
		mm::MemInfo MemInfo;

		SectionInfo->Allocator->IMemAllocator_MemInfo(MemInfo);

		OutFreeSize += MemInfo.TotalSize - MemInfo.UsedSize;

		QueryChildFreeSizeRecursive(SectionInfo, OutFreeSize);
	}
}

static void DumpSection(const MemSectionInfo* InSectionInfo, uint32 InTag, uint32 InDepth, bool bInDumpAllocs)
{
	if (ShouldSkipDumpSection(InSectionInfo, InTag))
	{
		return;
	}

	mm::MemInfo MemInfo;

	InSectionInfo->Allocator->IMemAllocator_MemInfo(MemInfo);

	uint64 ChildFreeSize = 0;

	QueryChildFreeSizeRecursive(InSectionInfo, ChildFreeSize);

	if (bInDumpAllocs)
	{
		mm::Log::Info("MemManager", "%*s\033[31m%s \033[36m%s\033[31m/\033[36m%s\033[0m",
			InDepth * 4,
			"",
			InSectionInfo->Name,
			FormatSize(MemInfo.UsedSize - ChildFreeSize),
			FormatSize(MemInfo.TotalSize));
	}
	else
	{
		const char BarStr[] = "||||||||||";
		uint32 TotalBarCount = mm::CountOf(BarStr) - 1;
		uint32 UsedBarCount = mm::Math::Ceil(mm::Math::FDiv(MemInfo.UsedSize - ChildFreeSize, MemInfo.TotalSize) * TotalBarCount);
		uint32 FreeBarCount = TotalBarCount - UsedBarCount;

		mm::Log::Info("MemManager", "\033[31m%.*s\033[32m%.*s \033[0m%*s%s \033[36m%s\033[0m/\033[36m%s\033[0m",
			UsedBarCount,
			BarStr,
			FreeBarCount,
			BarStr,
			InDepth * 4,
			"",
			InSectionInfo->Name,
			FormatSize(MemInfo.UsedSize - ChildFreeSize),
			FormatSize(MemInfo.TotalSize));
	}

	if (bInDumpAllocs)
	{
		struct AllocInfo
		{
			uint64 Size = 0;
			uint32 Count = 0;
			uint32 Index = 0;
			mm::CallInfo CallInfo;
			mm::TypeInfo TypeInfo;
		};

		static mm::InlineVector<AllocInfo, UINT16_MAX> Allocs;

		Allocs.Clear();

		auto InspectFunction = [](const mm::MemAllocInfo& InAllocInfo, void* InContext)
		{
			AllocInfo* Alloc = nullptr;

			if (InAllocInfo.CallInfo.Label)
			{
				for (AllocInfo& IterAlloc : Allocs)
				{
					if (IterAlloc.CallInfo.Label and mm::String::Equals(IterAlloc.CallInfo.Label, InAllocInfo.CallInfo.Label))
					{
						Alloc = &IterAlloc;

						Alloc->Size += InAllocInfo.Size;
						Alloc->Count += mm::Math::Max(InAllocInfo.TypeInfo.Count, 1);

						break;
					}
				}
			}
			else
			{
				for (AllocInfo& IterAlloc : Allocs)
				{
					if (IterAlloc.CallInfo.File == InAllocInfo.CallInfo.File and IterAlloc.CallInfo.Line == InAllocInfo.CallInfo.Line)
					{
						Alloc = &IterAlloc;

						Alloc->Size += InAllocInfo.Size;
						Alloc->Count += mm::Math::Max(InAllocInfo.TypeInfo.Count, 1);

						break;
					}
				}
			}

			if (not Alloc)
			{
				Alloc = &Allocs.Add();

				Alloc->Index = Allocs.GetSize();
				Alloc->Size = InAllocInfo.Size;
				Alloc->Count = 1;
				Alloc->CallInfo = InAllocInfo.CallInfo;
				Alloc->TypeInfo = InAllocInfo.TypeInfo;
			}
		};

		InSectionInfo->Allocator->IMemAllocator_Inspect(InspectFunction, nullptr, InTag);

		Allocs.Sort([](const AllocInfo& AllocInfo1, const AllocInfo& AllocInfo2)
		{
			if (AllocInfo1.Size > AllocInfo2.Size)
			{
				return true;
			}
			else if (AllocInfo1.Size < AllocInfo2.Size)
			{
				return false;
			}

			return AllocInfo1.Index < AllocInfo2.Index;
		});

		for (const AllocInfo& Alloc : Allocs)
		{
			mm::Str256 Format;

			Format.AppendFormat("%*s\033[36m%s", (InDepth + 1) * 4, "", FormatSize(Alloc.Size));

			if (Alloc.TypeInfo.Name)
			{
				Format.AppendFormat(" \033[33m%s", Alloc.TypeInfo.Name);
			}

			if (Alloc.CallInfo.Label)
			{
				Format.AppendFormat(" \033[33m[%s]", Alloc.CallInfo.Label);
			}
			else if (Alloc.Count > 1)
			{
				Format.AppendFormat(" \033[33m(%d)", Alloc.Count);
			}

			mm::Log::Info("MemManager", "%s \033[0m%s \033[90m(%s:%d)\033[0m",
				Format,
				Alloc.CallInfo.Function,
				StripDirectory(Alloc.CallInfo.File),
				Alloc.CallInfo.Line);

#if MM_MEM_DEBUG_CALLSTACK
			mm::CallStackManager::Dump(Alloc.CallInfo.CallStack);
#endif
		}
	}

	for (const MemSectionInfo* SectionInfo : InSectionInfo->Sections)
	{
		DumpSection(SectionInfo, InTag, InDepth + 1, bInDumpAllocs);
	}
}

static void TagSection(MemSectionInfo* InSectionInfo, uint32 InTag)
{
	InSectionInfo->Tag = InTag;

	for (MemSectionInfo* SectionInfo : InSectionInfo->Sections)
	{
		TagSection(SectionInfo, InTag);
	}
}
#endif

static MemSectionInfo* HandleToSection(mm::MemHandle InMemHandle, bool bInRequireValid)
{
	if (not InMemHandle)
	{
		MM_ASSERT(not bInRequireValid);

		return nullptr;
	}

	MM_ASSERT(InMemHandle.Index < SECTIONS_MAX);

	if (SectionCounters[InMemHandle.Index] != InMemHandle.Counter)
	{
		MM_ASSERT(not bInRequireValid);

		return nullptr;
	}

	MemSectionInfo* SectionInfo = SectionInfos[InMemHandle.Index];

	MM_ASSERT(SectionInfo);

	return SectionInfo;
}

static mm::MemHandle SectionToHandle(MemSectionInfo* InSection, bool bInRequireValid)
{
	if (not InSection)
	{
		MM_ASSERT(not bInRequireValid);

		return nullptr;
	}

	mm::MemHandle Handle;

	Handle.Index = InSection->Index;
	Handle.Counter = SectionCounters[InSection->Index];

	return Handle;
}

static void* AllocateImpl(MemSectionInfo* InSectionInfo, uint64 InSize, uint32 InAlignment, const mm::CallInfo& InCallInfo, const mm::TypeInfo& InTypeInfo)
{
	InAlignment = mm::Math::Max(InAlignment, MM_DEFAULT_ALIGNMENT);

#if MM_MEM_DEBUG
	if (not (InSectionInfo->Flags & mm::MemSectionFlag_Multithread))
	{
		if (not InSectionInfo->ThreadId)
		{
			InSectionInfo->ThreadId = ::GetCurrentThreadId();
		}
		else
		{
			MM_ASSERT(InSectionInfo->ThreadId == ::GetCurrentThreadId());
		}
	}
#endif

	void* Address = InSectionInfo->Allocator->IMemAllocator_Allocate(InSize, InAlignment, InCallInfo, InTypeInfo);

	if (not Address)
	{
		if (not (InSectionInfo->Flags & mm::MemSectionFlag_BestEffort))
		{
#if MM_MEM_DEBUG
			DumpSection(InSectionInfo, 0, 0, true);
#endif

			MM_UNREACHABLE();
		}
	}

	return Address;
}

static void DeallocateImpl(MemSectionInfo* InSectionInfo, void* InAddress)
{
	if (not InAddress)
	{
		return;
	}

	InSectionInfo->Allocator->IMemAllocator_Free(InAddress);
}

static MemSectionInfo* CreateSectionImpl(MemSectionInfo* InParentSectionInfo, mm::IMemAllocator* InAllocator, void* InAddr, uint64 InSize, const char* InName, mm::MemSectionFlags InFlags)
{
	if (SectionCount == SECTIONS_MAX)
	{
		return nullptr;
	}

	mm::IMemAllocator* Allocator;

	if (InAllocator)
	{
		Allocator = InAllocator;
	}
	else
	{
		if (InFlags & mm::MemSectionFlag_BlockAllocator)
		{
			Allocator = new (RootAllocator.IMemAllocator_Allocate(sizeof(mm::BlockAllocator), alignof(mm::BlockAllocator), MM_TAG_CALL(), {})) mm::BlockAllocator();
		}
		else
		{
			Allocator = new (RootAllocator.IMemAllocator_Allocate(sizeof(mm::DlAllocator), alignof(mm::DlAllocator), MM_TAG_CALL(), {})) mm::DlAllocator();
		}
	}

	Allocator->IMemAllocator_Create(InAddr, InSize);

	MemSectionInfo* SectionInfo = SectionInfoPool.Allocate();

	SectionInfo->Allocator = Allocator;
	SectionInfo->Address = InAddr;
	SectionInfo->Size = InSize;
	SectionInfo->Flags = InFlags;
#if MM_MEM_DEBUG
	SectionInfo->Tag = DefaultMemoryTag;
	SectionInfo->Name = InName;
	SectionInfo->ThreadId = 0;
#endif

	if (InParentSectionInfo)
	{
		SectionInfo->ParentSection = InParentSectionInfo;

		InParentSectionInfo->Sections.Add(SectionInfo);
	}
	else
	{
		SectionInfo->ParentSection = nullptr;

		RootSections.Add(SectionInfo);
	}

	for (uint32 i = 0; i < SECTIONS_MAX; ++i)
	{
		if (not SectionInfos[i])
		{
			SectionInfos[i] = SectionInfo;
			SectionCounters[i]++;
			SectionCount++;

			SectionInfo->Index = i;

			break;
		}
	}

	return SectionInfo;
}

static void DeleteSectionImpl(MemSectionInfo* InSectionInfo)
{
#if MM_MEM_DEBUG
	mm::MemInfo MemInfo;

	InSectionInfo->Allocator->IMemAllocator_MemInfo(MemInfo);

	if (not InSectionInfo->Sections.IsEmpty() or MemInfo.AllocCount)
	{
		DumpSection(InSectionInfo, 0, 0, true);

		MM_UNREACHABLE();
	}
#endif

	if (InSectionInfo->ParentSection)
	{
		InSectionInfo->ParentSection->Sections.Remove(InSectionInfo);
	}
	else
	{
		RootSections.Remove(InSectionInfo);
	}

	InSectionInfo->Allocator->IMemAllocator_Destroy();

	mm::Destruct(InSectionInfo->Allocator);

	RootAllocator.IMemAllocator_Free(InSectionInfo->Allocator);

	InSectionInfo->Allocator = nullptr;

	if (InSectionInfo->Address and InSectionInfo->ParentSection and not (InSectionInfo->Flags & mm::MemSectionFlag_UnmanagedBuffer))
	{
		InSectionInfo->ParentSection->Allocator->IMemAllocator_Free(InSectionInfo->Address);
	}

	SectionInfos[InSectionInfo->Index] = nullptr;
	SectionInfoPool.Free(InSectionInfo);
	SectionCount--;
}

void mm::MemManager::Initialize()
{
	uint32 RootAllocatorSize = 0x2A0000;

	RootAllocatorBuffer = ::malloc(RootAllocatorSize);

	RootAllocator.IMemAllocator_Create(RootAllocatorBuffer, RootAllocatorSize);
}

void mm::MemManager::Finalize()
{
	RootAllocator.IMemAllocator_Destroy();

	::free(RootAllocatorBuffer);
}

mm::MemHandle mm::MemManager::CreateSection(mm::MemHandle InMemHandle, void* InAddr, uint64 InSize, const char* InName, mm::MemSectionFlags InFlags)
{
	return CreateSection(InMemHandle, InAddr, InSize, nullptr, InName, InFlags);
}

mm::MemHandle mm::MemManager::CreateSection(mm::MemHandle InMemHandle, void* InAddr, uint64 InSize, mm::IMemAllocator* InAllocator, const char* InName, mm::MemSectionFlags InFlags)
{
	MM_SCOPED_WRITE_LOCK(SectionLock);

	MemSectionInfo* ParentSectionInfo = HandleToSection(InMemHandle, false);

	if (ParentSectionInfo)
	{
		MM_ASSERT(ParentSectionInfo->Allocator->IMemAllocator_Contains(InAddr));
	}

	MemSectionInfo* SectionInfo = CreateSectionImpl(ParentSectionInfo, InAllocator, InAddr, InSize, InName, InFlags | mm::MemSectionFlag_UnmanagedBuffer);

	return SectionToHandle(SectionInfo, true);
}

mm::MemHandle mm::MemManager::CreateSection(mm::MemHandle InMemHandle, uint64 InSize, uint32 InAlignment, const char* InName, mm::MemSectionFlags InFlags)
{
	MM_ASSERT(not InMemHandle.Upper);
	MM_SCOPED_WRITE_LOCK(SectionLock);

	MemSectionInfo* ParentSectionInfo = HandleToSection(InMemHandle, true);

	if (not ParentSectionInfo)
	{
		return nullptr;
	}

	mm::IMemAllocator* Allocator = nullptr;
	void* Address = ParentSectionInfo->Allocator->IMemAllocator_Allocate(InSize, InAlignment, MM_TAG_CALL(), MM_TAG_TYPE(void, 0));

	if (not Address)
	{
#if MM_MEM_DEBUG
		DumpSection(ParentSectionInfo, 0, 0, true);
#endif

		MM_UNREACHABLE();
	}

	MemSectionInfo* SectionInfo = CreateSectionImpl(ParentSectionInfo, Allocator, Address, InSize, InName, InFlags);

	return SectionToHandle(SectionInfo, true);
}

void mm::MemManager::DeleteSection(mm::MemHandle InMemHandle)
{
	MM_ASSERT(not InMemHandle.Upper);
	MM_SCOPED_WRITE_LOCK(SectionLock);

	MemSectionInfo* SectionInfo = HandleToSection(InMemHandle, true);

	MM_ASSERT(SectionInfo);

	if (not SectionInfo)
	{
		return;
	}

	DeleteSectionImpl(SectionInfo);
}

void* mm::MemManager::Allocate(mm::MemHandle InMemHandle, uint64 InSize, uint32 InAlignment, const mm::CallInfo& InCallInfo, const mm::TypeInfo& InTypeInfo)
{
	if (InMemHandle.Upper)
	{
		return InMemHandle.Allocator->IAllocator_Allocate(InSize, InAlignment, InCallInfo, InTypeInfo);
	}

	MM_SCOPED_READ_LOCK(SectionLock);

	MemSectionInfo* SectionInfo = HandleToSection(InMemHandle, true);

	MM_ASSERT(SectionInfo);

	if (not SectionInfo)
	{
		return nullptr;
	}

	LockSection(SectionInfo);

	void* Address = AllocateImpl(SectionInfo, InSize, InAlignment, InCallInfo, InTypeInfo);

	UnlockSection(SectionInfo);

	return Address;
}

void mm::MemManager::Deallocate(mm::MemHandle InMemHandle, void* InPtr)
{
	if (InMemHandle.Upper)
	{
		InMemHandle.Allocator->IAllocator_Deallocate(InPtr);

		return;
	}

	if (not InPtr)
	{
		return;
	}

	MM_SCOPED_READ_LOCK(SectionLock);

	MemSectionInfo* SectionInfo = HandleToSection(InMemHandle, true);

	MM_ASSERT(SectionInfo);

	if (not SectionInfo)
	{
		return;
	}

	LockSection(SectionInfo);
	DeallocateImpl(SectionInfo, InPtr);
	UnlockSection(SectionInfo);
}

bool mm::MemManager::GetMemInfo(mm::MemHandle InMemHandle, mm::MemInfo& OutInfo)
{
	if (InMemHandle.Upper)
	{
		return false;
	}

	MM_SCOPED_READ_LOCK(SectionLock);

	MemSectionInfo* SectionInfo = HandleToSection(InMemHandle, true);

	MM_ASSERT(SectionInfo);

	if (not SectionInfo)
	{
		return false;
	}

	LockSection(SectionInfo);

	SectionInfo->Allocator->IMemAllocator_MemInfo(OutInfo);

	UnlockSection(SectionInfo);

	return true;
}

#if MM_MEM_DEBUG
void mm::MemManager::DumpMemoryState(uint32 InTag, bool bInDumpAllocs)
{
	mm::Log::Info("MemManager", "MEMORY DUMP [%x]", InTag);

	MM_SCOPED_WRITE_LOCK(SectionLock);

	for (const MemSectionInfo* SectionInfo : RootSections)
	{
		DumpSection(SectionInfo, InTag, 0, bInDumpAllocs);
	}
}

void mm::MemManager::DumpMemoryState(mm::MemHandle InMemHandle, uint32 InTag, bool bInDumpAllocs)
{
	mm::Log::Info("MemManager", "MEMORY DUMP [%x]", InTag);

	MM_SCOPED_WRITE_LOCK(SectionLock);

	DumpSection(HandleToSection(InMemHandle, true), InTag, 0, bInDumpAllocs);
}

uint32 mm::MemManager::GetDefaultMemoryTag()
{
	return DefaultMemoryTag;
}

void mm::MemManager::SetDefaultMemoryTag(uint32 InTag)
{
	DefaultMemoryTag = InTag;
}

void mm::MemManager::TagMemory(uint32 InTag)
{
	MM_SCOPED_WRITE_LOCK(SectionLock);

	for (MemSectionInfo* SectionInfo : RootSections)
	{
		TagSection(SectionInfo, InTag);
	}
}

void mm::MemManager::TagMemory(mm::MemHandle InMemHandle, uint32 InTag)
{
	MM_SCOPED_WRITE_LOCK(SectionLock);

	TagSection(HandleToSection(InMemHandle, true), InTag);
}
#endif
