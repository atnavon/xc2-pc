#pragma once

#include "mm.h"

#include "PackedBufferBuilder.h"

MM_NAMESPACE(mm)

MM_FORWARD_TEMPLATE template <typename TWordType>
class Bitmap : public mm::NoCopy
{
public:
	static void Reserve(mm::PackedBufferBuilder& InBufferBuilder, uint32 InItemCount)
	{
		InBufferBuilder.Reserve<TWordType>(mm::Bit::GetWordCount<TWordType>(InItemCount));
	}

	Bitmap()
	{
	}

	~Bitmap()
	{
		Finalize();
	}

	void Initialize(void* InBuffer, uint32 InCapacity)
	{
		Finalize();

		Capacity = InCapacity;
		Words = mm::Cast<TWordType>(InBuffer);

		Clear();
	}

	void Initialize(mm::MemHandle InMemHandle, uint32 InItemCount)
	{
		Finalize();

		MemHandle = InMemHandle;
		Capacity = InItemCount;
		Words = mm::CallocN<TWordType>(MM_TAG_ALLOC(InMemHandle), mm::Bit::GetWordCount<TWordType>(Capacity));
	}

	void Initialize(mm::PackedBufferBuilder& InBufferBuilder, uint32 InItemCount)
	{
		Finalize();

		Capacity = InItemCount;
		Words = InBufferBuilder.AddManyUninitialized<TWordType>(mm::Bit::GetWordCount<TWordType>(Capacity));

		Clear();
	}

	void Finalize()
	{
		if (MemHandle)
		{
			mm::Free(MemHandle, Words);
		}

		Words = nullptr;
		Capacity = 0;
		MemHandle = nullptr;
	}

	MM_FORCEINLINE void Set(uint32 InItemIndex, bool bInValue)
	{
		if (bInValue)
		{
			Set(InItemIndex);
		}
		else
		{
			Clear(InItemIndex);
		}
	}

	MM_FORCEINLINE void Set(uint32 InItemIndex)
	{
		MM_ASSERT(InItemIndex < Capacity);

		mm::Bit::Set(Words, InItemIndex);
	}

	MM_FORCEINLINE void Clear(uint32 InItemIndex)
	{
		MM_ASSERT(InItemIndex < Capacity);

		mm::Bit::Clear(Words, InItemIndex);
	}

	MM_NODISCARD MM_FORCEINLINE bool Test(uint32 InItemIndex) const
	{
		MM_ASSERT(InItemIndex < Capacity);

		return mm::Bit::Test(Words, InItemIndex);
	}

	MM_NODISCARD MM_FORCEINLINE bool TestAny() const
	{
		return mm::Bit::TestAny(Words, Capacity);
	}

	bool FindNextFree(uint32& OutItemIndex, uint32 InStartWordIndex = 0)
	{
		return mm::Bit::FindNextFree(Words, Capacity, OutItemIndex, InStartWordIndex);
	}

	void Set()
	{
		mm::Bit::SetAll(Words, Capacity);
	}

	void Clear()
	{
		mm::Bit::ClearAll(Words, Capacity);
	}

	void SetMany(uint32 InStart, uint32 InCount)
	{
		mm::Bit::SetMany<TWordType>(Words, InStart, InCount);
	}

	void ClearMany(uint32 InStart, uint32 InCount)
	{
		mm::Bit::ClearMany<TWordType>(Words, InStart, InCount);
	}

	MM_NODISCARD uint32 GetSize()
	{
		uint32 Size = 0;

		for (uint32 i = 0; i < mm::Bit::GetWordCount<TWordType>(Capacity); ++i)
		{
			Size += mm::Bit::Popcnt(Words[i]);
		}

		return Size;
	}

	MM_FORCEINLINE uint32 GetCapacity() const
	{
		return Capacity;
	}

private:
	TWordType* Words = nullptr;
	uint32 Capacity = 0;
	mm::MemHandle MemHandle;
};

MM_FORWARD_DECL(using Bitmap8 = Bitmap<uint8>);
MM_FORWARD_DECL(using Bitmap16 = Bitmap<uint16>);
MM_FORWARD_DECL(using Bitmap32 = Bitmap<uint32>);
MM_FORWARD_DECL(using Bitmap64 = Bitmap<uint64>);

MM_NAMESPACE_END()
