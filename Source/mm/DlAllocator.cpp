#include "DlAllocator.h"

#include "dlmalloc.h"
#include "MemCommon.h"

#ifdef __SANITIZE_ADDRESS__
#include <sanitizer/asan_interface.h>
#endif

#if MM_MEM_DEBUG
static mm::DlAllocHeader* GetAllocHeader(void* InAddress, void* InBuffer, uint64 InBufferSize)
{
	if (InAddress < InBuffer or InAddress >= mm::Mem::Offset(InBuffer, InBufferSize))
	{
		return nullptr;
	}

	uint64 HeaderOffset = mspace_usable_size(InAddress) - sizeof(mm::DlAllocHeader*);
	mm::DlAllocHeader* Header = *mm::Mem::Offset<mm::DlAllocHeader*>(InAddress, HeaderOffset);

	MM_ASSERT(Header->Address == InAddress);

	return Header;
}
#endif

void mm::DlAllocator::IMemAllocator_Create(void* InBuffer, uint64 InSize)
{
	Buffer = InBuffer;
	TotalSize = InSize;
	Mspace = create_mspace_with_base(InBuffer, InSize, 0);

	mspace_set_footprint_limit(Mspace, InSize);

#ifdef __SANITIZE_ADDRESS__
	__asan_poison_memory_region(InBuffer, InSize);
#endif
}

void mm::DlAllocator::IMemAllocator_Destroy()
{
#if MM_MEM_DEBUG
	for (auto Iter = HeaderPool.Iter(); Iter; ++Iter)
	{
		mm::DlAllocHeader* Header = *Iter;

		Iter.RemoveCurrent();

		::free(Header);
	}
#endif

#ifdef __SANITIZE_ADDRESS__
	__asan_unpoison_memory_region(Buffer, TotalSize);
#endif

	destroy_mspace(Mspace);

	Buffer = nullptr;
	TotalSize = 0;
}

void* mm::DlAllocator::IMemAllocator_Allocate(uint64 InSize, uint64 InAlignment, const mm::CallInfo& InCallInfo, const mm::TypeInfo& InTypeInfo)
{
#if MM_MEM_DEBUG
	void* Addr = mspace_memalign(Mspace, InAlignment, InSize + sizeof(mm::DlAllocHeader*));

	if (not Addr)
	{
		return nullptr;
	}

#ifdef __SANITIZE_ADDRESS__
	__asan_unpoison_memory_region(Addr, InSize);
#endif

	mm::DlAllocHeader* Header = HeaderPool.PopFront();

	if (not Header)
	{
		Header = new (::malloc(sizeof(mm::DlAllocHeader))) mm::DlAllocHeader();
	}

	Header->Size = InSize;
	Header->Address = Addr;
	Header->CallInfo = InCallInfo;
	Header->TypeInfo = InTypeInfo;
	Header->Tag = 0;

	if (InCallInfo.Label)
	{
		uint32 Length = mm::String::Length(InCallInfo.Label);

		Header->CallInfo.Label = (char*)::malloc(Length + 1);

		mm::String::Copy((char*)Header->CallInfo.Label, Length + 1, InCallInfo.Label, Length);
	}

	uint64 HeaderOffset = mspace_usable_size(Addr) - sizeof(mm::DlAllocHeader*);

#ifdef __SANITIZE_ADDRESS__
	__asan_unpoison_memory_region(mm::Mem::Offset(Addr, HeaderOffset), sizeof(mm::DlAllocHeader*));
#endif

	*mm::Mem::Offset<mm::DlAllocHeader*>(Addr, HeaderOffset) = Header;

	Allocs.Add(Header);
#else
	void* Addr = mspace_memalign(Mspace, InAlignment, InSize);

	if (not Addr)
	{
		return nullptr;
	}

#ifdef __SANITIZE_ADDRESS__
	__asan_unpoison_memory_region(Addr, InSize);
#endif

	AllocCount++;
#endif

	return Addr;
}

void mm::DlAllocator::IMemAllocator_Free(void* InAddress)
{
#if MM_MEM_DEBUG
	mm::DlAllocHeader* Header = GetAllocHeader(InAddress, Buffer, TotalSize);

	MM_ASSERT(Header);

	Header->Address = nullptr;

	if (Header->CallInfo.Label)
	{
		::free((char*)Header->CallInfo.Label);
	}

#if MM_MEM_DEBUG_CALLSTACK
	if (Header->CallInfo.CallStack)
	{
		mm::CallStackFree(Header->CallInfo.CallStack);
	}
#endif

	uint64 HeaderOffset = mspace_usable_size(InAddress) - sizeof(mm::DlAllocHeader*);

	*mm::Mem::Offset<mm::DlAllocHeader*>(InAddress, HeaderOffset) = nullptr;

#ifndef __SANITIZE_ADDRESS__
	mm::Mem::Set(InAddress, 0xCC, Header->Size);
#endif

	Allocs.Remove(Header);

	if (HeaderPool.GetSize() >= 100)
	{
		::free(Header);
	}
	else
	{
		HeaderPool.Add(Header);
	}
#else
	--AllocCount;
#endif

#ifdef __SANITIZE_ADDRESS__
	__asan_poison_memory_region(InAddress, mspace_usable_size(InAddress));
#endif

	mspace_free(Mspace, InAddress);
}

void mm::DlAllocator::IMemAllocator_MemInfo(mm::MemInfo& OutInfo)
{
	mallinfo Mallinfo = mspace_mallinfo(Mspace);

	OutInfo.TotalSize = TotalSize;
	OutInfo.UsedSize = Mallinfo.uordblks;
#if MM_MEM_DEBUG
	OutInfo.AllocCount = Allocs.GetSize();
#else
	OutInfo.AllocCount = AllocCount;
#endif
	OutInfo.MaxContiguous = Mallinfo.fsmblks;
}

bool mm::DlAllocator::IMemAllocator_Contains(void* InAddress)
{
	return InAddress >= Buffer and InAddress < mm::Mem::Offset(Buffer, TotalSize);
}

#if MM_MEM_DEBUG
bool mm::DlAllocator::IMemAllocator_AllocInfo(void* InAddress, mm::MemAllocInfo& OutInfo)
{
	mm::DlAllocHeader* Header = GetAllocHeader(InAddress, Buffer, TotalSize);

	if (not Header)
	{
		return false;
	}

	OutInfo.Address = InAddress;
	OutInfo.Size = Header->Size;
	OutInfo.Tag = Header->Tag;
	OutInfo.CallInfo = Header->CallInfo;
	OutInfo.TypeInfo = Header->TypeInfo;

	return true;
}

void mm::DlAllocator::IMemAllocator_Tag(void* InAddress, uint32 InTag)
{
	mm::DlAllocHeader* Header = GetAllocHeader(InAddress, Buffer, TotalSize);

	if (not Header)
	{
		return;
	}

	Header->Tag = InTag;
}

void mm::DlAllocator::IMemAllocator_Inspect(mm::MemInspectCallback InCallback, void* InUserData, uint32 InTag)
{
	for (mm::DlAllocHeader* Alloc : Allocs)
	{
		if (not InTag or Alloc->Tag == InTag)
		{
			mm::MemAllocInfo AllocInfo;

			AllocInfo.Address = Alloc->Address;
			AllocInfo.Size = Alloc->Size;
			AllocInfo.Tag = Alloc->Tag;
			AllocInfo.CallInfo = Alloc->CallInfo;
			AllocInfo.TypeInfo = Alloc->TypeInfo;

			InCallback(AllocInfo, InUserData);
		}
	}
}
#endif
