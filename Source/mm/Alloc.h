#pragma once

#include "mm.h"

#include <typeinfo>

MM_NAMESPACE(mm)

struct MemHandle
{
	union
	{
		uint64 Value;
		mm::IAllocator* Allocator;
		struct
		{
			uint16 Index;
			uint16 Counter;
			uint32 Upper;
		};
	};

	MemHandle()
		: Value(0)
	{
	}

	MemHandle(mm::IAllocator* InAllocator)
		: Allocator(InAllocator)
	{
	}

	MM_FORCEINLINE bool operator ==(MemHandle InOther) const
	{
		return Value == InOther.Value;
	}

	MM_FORCEINLINE bool operator !=(MemHandle InOther) const
	{
		return Value != InOther.Value;
	}

	MM_FORCEINLINE explicit operator bool() const
	{
		return Value != 0;
	}
};

enum MemSectionFlags : uint8
{
	MemSectionFlag_None = 0x0,
	MemSectionFlag_Multithread = 0x1,
	MemSectionFlag_BlockAllocator = 0x2,
	MemSectionFlag_UnmanagedBuffer = 0x4,
	MemSectionFlag_BestEffort = 0x8,
};

void CallStackDump();
mm::CallStack* CallStackAlloc();
void CallStackFree(mm::CallStack* InCallStack);
void CallStackDump(mm::CallStack* InCallStack);

struct CallInfo
{
#if MM_MEM_DEBUG
	const char* Function = nullptr;
	const char* File = nullptr;
	int32 Line = 0;
#if MM_MEM_DEBUG_CALLSTACK
	mm::CallStack* CallStack = nullptr;
#endif
	const char* Label = nullptr;
#endif
};

struct TypeInfo
{
#if MM_MEM_DEBUG
	const char* Name = nullptr;
	uint32 Count = 0;
#endif
};

struct AllocHandle
{
	mm::MemHandle MemHandle;
	mm::CallInfo CallInfo;
};

#if MM_MEM_DEBUG
#if MM_MEM_DEBUG_CALLSTACK
#define MM_TAG_CALL(...) mm::CallInfo({ __FUNCTION__, __FILE__, __LINE__, mm::CallStackAlloc(), __VA_ARGS__ })
#else
#define MM_TAG_CALL(...) mm::CallInfo({ __FUNCTION__, __FILE__, __LINE__, __VA_ARGS__ })
#endif
#define MM_TAG_TYPE(type, count) mm::TypeInfo({ typeid(type).name(), count })
#else
#define MM_TAG_CALL(...) mm::CallInfo()
#define MM_TAG_TYPE(type, count) mm::TypeInfo()
#endif
#define MM_TAG_ALLOC(mem_handle, ...) mm::AllocHandle({ mem_handle, MM_TAG_CALL(__VA_ARGS__) })

void* Allocate(mm::MemHandle InMemHandle, uint64 InSize, uint32 InAlignment, const mm::CallInfo& InCallInfo, const mm::TypeInfo& InTypeInfo);
void Deallocate(mm::MemHandle InMemHandle, void* InPtr);

mm::MemHandle CreateMemSection(mm::MemHandle InMemHandle, uint64 InSize, const char* InName, mm::MemSectionFlags InFlags);
mm::MemHandle CreateMemSection(mm::MemHandle InMemHandle, uint64 InSize, uint32 InAlignment, const char* InName, mm::MemSectionFlags InFlags);
void DeleteMemSection(mm::MemHandle InMemHandle);
void SafeDeleteMemSection(mm::MemHandle& InOutMemHandle);

template <typename TType, typename... TArgs>
MM_FORCEINLINE TType* Construct(TType* InPtr, TArgs&&... InArgs)
{
	return new (InPtr) TType(mm::Forward<TArgs>(InArgs)...);
}

template <typename TType, typename... TArgs>
MM_FORCEINLINE TType* ConstructN(TType* InPtr, uint32 InCount, TArgs&&... InArgs)
{
	for (uint32 i = 0; i < InCount; ++i)
	{
		new (InPtr + i) TType(mm::Forward<TArgs>(InArgs)...);
	}

	return InPtr;
}

template <typename TType>
MM_FORCEINLINE void Destruct(TType* InPtr)
{
	if constexpr (not C_POD<TType> and not C_Void<TType>)
	{
		if (InPtr)
		{
			InPtr->~TType();
		}
	}
}

template <typename TType>
MM_FORCEINLINE void SafeDestruct(TType*& InOutPtr)
{
	if (InOutPtr)
	{
		mm::Destruct(InOutPtr);

		InOutPtr = nullptr;
	}
}

template <typename TType>
MM_FORCEINLINE void DestructN(TType* InPtr, uint32 InCount)
{
	for (uint32 i = 0; i < InCount; ++i)
	{
		InPtr[i].~TType();
	}
}

template <typename TType>
MM_FORCEINLINE void SafeDestructN(TType*& InOutPtr, uint32 InCount)
{
	if (InOutPtr)
	{
		MM_ASSERT(InCount);

		mm::DestructN(InOutPtr, InCount);

		InOutPtr = nullptr;
	}
}

MM_FORCEINLINE void* Malloc(const mm::AllocHandle& InAllocHandle, uint64 InSize, uint32 InAlignment = MM_DEFAULT_ALIGNMENT)
{
	return Allocate(InAllocHandle.MemHandle, InSize, InAlignment, InAllocHandle.CallInfo, {});
}

template <typename TType>
MM_FORCEINLINE TType* Malloc(const mm::AllocHandle& InAllocHandle)
{
	return (TType*)Allocate(InAllocHandle.MemHandle, sizeof(TType), alignof(TType), InAllocHandle.CallInfo, MM_TAG_TYPE(TType, 1));
}

template <typename TType>
MM_FORCEINLINE TType* MallocN(const mm::AllocHandle& InAllocHandle, uint32 InCount)
{
	if (not InCount)
	{
		return nullptr;
	}

	return (TType*)Allocate(InAllocHandle.MemHandle, InCount * sizeof(TType), alignof(TType), InAllocHandle.CallInfo, MM_TAG_TYPE(TType, InCount));
}

MM_FORCEINLINE void* Calloc(const mm::AllocHandle& InAllocHandle, uint64 InSize, uint32 InAlignment = MM_DEFAULT_ALIGNMENT)
{
	void* Ptr = Allocate(InAllocHandle.MemHandle, InSize, InAlignment, InAllocHandle.CallInfo, {});

	::memset(Ptr, 0, InSize);

	return Ptr;
}

template <typename TType>
MM_FORCEINLINE TType* Calloc(const mm::AllocHandle& InAllocHandle)
{
	TType* Ptr = (TType*)Allocate(InAllocHandle.MemHandle, sizeof(TType), alignof(TType), InAllocHandle.CallInfo, MM_TAG_TYPE(TType, 1));

	::memset(Ptr, 0, sizeof(TType));

	return Ptr;
}

template <typename TType>
MM_FORCEINLINE TType* CallocN(const mm::AllocHandle& InAllocHandle, uint32 InCount)
{
	if (not InCount)
	{
		return nullptr;
	}

	TType* Ptr = (TType*)Allocate(InAllocHandle.MemHandle, InCount * sizeof(TType), alignof(TType), InAllocHandle.CallInfo, MM_TAG_TYPE(TType, InCount));

	::memset(Ptr, 0, InCount * sizeof(TType));

	return Ptr;
}

template <typename TType>
MM_FORCEINLINE void Free(mm::MemHandle InMemHandle, TType* InPtr)
{
	if (InPtr)
	{
		mm::Deallocate(InMemHandle, (void*)InPtr);
	}
}

template <typename TType>
MM_FORCEINLINE void SafeFree(mm::MemHandle InMemHandle, TType*& InOutPtr)
{
	if (InOutPtr)
	{
		mm::Free(InMemHandle, InOutPtr);

		InOutPtr = nullptr;
	}
}

template <typename TType, typename... TArgs>
MM_FORCEINLINE TType* New(const mm::AllocHandle& InAllocHandle, TArgs&&... InArgs)
{
	TType* Ptr = (TType*)Allocate(InAllocHandle.MemHandle, sizeof(TType), alignof(TType), InAllocHandle.CallInfo, MM_TAG_TYPE(TType, 1));

	mm::Construct(Ptr, mm::Forward<TArgs>(InArgs)...);

	return Ptr;
}

template <typename TType, typename... TArgs>
MM_FORCEINLINE TType* NewN(const mm::AllocHandle& InAllocHandle, uint32 InCount, TArgs&&... InArgs)
{
	if (not InCount)
	{
		return nullptr;
	}

	TType* Ptr = (TType*)Allocate(InAllocHandle.MemHandle, InCount * sizeof(TType), alignof(TType), InAllocHandle.CallInfo, MM_TAG_TYPE(TType, InCount));

	mm::ConstructN(Ptr, InCount, mm::Forward<TArgs>(InArgs)...);

	return Ptr;
}

template <typename TType>
MM_FORCEINLINE void Delete(mm::MemHandle InMemHandle, TType* InPtr)
{
	if (InPtr)
	{
		mm::Destruct(InPtr);
		mm::Deallocate(InMemHandle, (void*)InPtr);
	}
}

template <typename TType>
MM_FORCEINLINE void SafeDelete(mm::MemHandle InMemHandle, TType*& InOutPtr)
{
	if (InOutPtr)
	{
		mm::Delete(InMemHandle, InOutPtr);

		InOutPtr = nullptr;
	}
}

template <typename TType>
MM_FORCEINLINE void DeleteN(mm::MemHandle InMemHandle, TType* InPtr, uint32 InCount)
{
	if (InPtr)
	{
		MM_ASSERT(InCount);

		mm::DestructN(InPtr, InCount);
		mm::Deallocate(InMemHandle, (void*)InPtr);
	}
}

template <typename TType>
MM_FORCEINLINE void SafeDeleteN(mm::MemHandle InMemHandle, TType*& InOutPtr, uint32 InCount)
{
	if (InOutPtr)
	{
		mm::DeleteN(InMemHandle, InOutPtr, InCount);

		InOutPtr = nullptr;
	}
}

template <typename TType>
MM_FORCEINLINE void Release(TType* InPtr)
{
	if (InPtr)
	{
		InPtr->Release();
	}
}

template <typename TType>
MM_FORCEINLINE void SafeRelease(TType*& InOutPtr)
{
	if (InOutPtr)
	{
		InOutPtr->Release();
		InOutPtr = nullptr;
	}
}

template <typename TType>
MM_FORCEINLINE void Release(const mm::Ref<TType>& InRef) = delete;

template <typename TType>
MM_FORCEINLINE void SafeRelease(mm::Ref<TType>& InOutRef)
{
	InOutRef = nullptr;
}

MM_NAMESPACE_END()
