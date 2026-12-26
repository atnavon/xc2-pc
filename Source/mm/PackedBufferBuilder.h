#pragma once

#include "mm.h"

MM_NAMESPACE(mm)

template <typename T>
struct PackedBufferBuilderRes
{
};

class PackedBufferBuilder : public mm::NoCopy
{
public:
	~PackedBufferBuilder()
	{
		MM_ASSERT(not bPreparing);
		MM_ASSERT(Cursor == BufferSize);
	}

	template <typename TType, uint32 TAlignment = alignof(TType)>
	MM_FORCEINLINE void Reserve(uint32 InCount = 1)
	{
		ReserveRaw(InCount * sizeof(TType), TAlignment);
	}

	template <typename TType, typename... TArgs>
	MM_FORCEINLINE TType* Add(TArgs&&... InArgs)
	{
		void* Address = AddRaw(sizeof(TType), alignof(TType));

		return new (Address) TType(mm::Forward<TArgs>(InArgs)...);
	}

	template <typename TType, uint32 TAlignment = alignof(TType)>
	MM_FORCEINLINE TType* AddUninitialized()
	{
		void* Address = AddRaw(sizeof(TType), TAlignment);

		return mm::Cast<TType>(Address);
	}

	template <typename TType, typename... TArgs>
	MM_FORCEINLINE TType* AddMany(uint32 InCount, TArgs&&... InArgs)
	{
		void* Address = AddRaw(InCount * sizeof(TType), alignof(TType));
		TType* Items = mm::Cast<TType>(Address);

		for (uint32 i = 0; i < InCount; ++i)
		{
			new (Items + i) TType(mm::Forward<TArgs>(InArgs)...);
		}

		return Items;
	}

	template <typename TType, C_Invocable<void, TType*, uint32> TFunction, typename... TArgs>
	MM_FORCEINLINE TType* AddManyFunc(uint32 InCount, const TFunction& InFunction, TArgs&&... InArgs)
	{
		void* Address = AddRaw(InCount * sizeof(TType), alignof(TType));
		TType* Items = mm::Cast<TType>(Address);

		for (uint32 i = 0; i < InCount; ++i)
		{
			new (Items + i) TType(mm::Forward<TArgs>(InArgs)...);

			InFunction(Items + i, i);
		}

		return Items;
	}

	template <typename TType, uint32 TAlignment = alignof(TType)>
	MM_FORCEINLINE TType* AddManyUninitialized(uint32 InCount)
	{
		void* Address = AddRaw(InCount * sizeof(TType), TAlignment);

		return mm::Cast<TType>(Address);
	}

	template <typename TType, C_Invocable<void, TType*, uint32> TFunction>
	MM_FORCEINLINE TType* AddManyUninitializedFunc(uint32 InCount, const TFunction& InFunction)
	{
		void* Address = AddRaw(InCount * sizeof(TType), alignof(TType));
		TType* Items = mm::Cast<TType>(Address);

		for (uint32 i = 0; i < InCount; ++i)
		{
			InFunction(Items + i, i);
		}

		return Items;
	}

	MM_FORCEINLINE void ReserveRaw(uint32 InSize, uint32 InAlignment = MM_DEFAULT_ALIGNMENT)
	{
		MM_ASSERT(bPreparing);

		if (InSize == 0)
		{
			return;
		}

		MM_ASSERT(not Buffer);

		uint32 Offset = mm::Math::AlignUp(Cursor, InAlignment);

		Cursor = Offset + InSize;
		Alignment = mm::Math::Max(Alignment, InAlignment);
	}

	MM_FORCEINLINE void* AddRaw(uint32 InSize, uint32 InAlignment = MM_DEFAULT_ALIGNMENT)
	{
		MM_ASSERT(not bPreparing);

		if (InSize == 0)
		{
			return nullptr;
		}

		MM_ASSERT(Buffer);

		uint32 Offset = mm::Math::AlignUp(Cursor, InAlignment);

		Cursor = Offset + InSize;

		return Buffer + Offset;
	}

	MM_FORCEINLINE void* AddRemaining(uint32 InAlignment = MM_DEFAULT_ALIGNMENT)
	{
		MM_ASSERT(not bPreparing);
		MM_ASSERT(Buffer);

		uint32 Offset = mm::Math::AlignUp(Cursor, InAlignment);

		if (Offset >= BufferSize)
		{
			return nullptr;
		}

		Cursor = BufferSize;

		return Buffer + Offset;
	}

	MM_FORCEINLINE bool IsPreparing() const
	{
		return bPreparing;
	}

	MM_FORCEINLINE uint32 GetSize() const
	{
		return Cursor;
	}

	MM_FORCEINLINE uint32 GetAlignment() const
	{
		return Alignment;
	}

	MM_FORCEINLINE void* Allocate(const mm::AllocHandle& InAllocHandle)
	{
		MM_ASSERT(bPreparing);
		MM_ASSERT(not Buffer);

		bPreparing = false;
		BufferSize = Cursor;
		Cursor = 0;

		if (BufferSize)
		{
			Buffer = mm::Cast<uint8>(mm::Malloc(InAllocHandle, BufferSize, Alignment));
		}
		else
		{
			Buffer = nullptr;
		}

		return Buffer;
	}

	MM_FORCEINLINE void SetBuffer(void* InBuffer)
	{
		MM_ASSERT(bPreparing);
		MM_ASSERT(not Buffer);

		bPreparing = false;
		BufferSize = Cursor;
		Cursor = 0;

		if (BufferSize)
		{
			Buffer = mm::Cast<uint8>(InBuffer);
		}
		else
		{
			Buffer = nullptr;
		}
	}

private:
	uint32 Cursor = 0;
	uint32 Alignment = 0;
	uint32 BufferSize = 0;
	bool bPreparing = true;
	uint8* Buffer = nullptr;
};

MM_NAMESPACE_END()
