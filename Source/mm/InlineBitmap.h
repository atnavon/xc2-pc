#pragma once

#include "mm.h"

MM_NAMESPACE(mm)

MM_FORWARD_TEMPLATE template <uint32 TCapacity>
class InlineBitmap
{
	using WordType = T_Cond<TCapacity <= 8, uint8, T_Cond<TCapacity <= 16, uint16, T_Cond<TCapacity <= 32, uint32, uint64>>>;

public:
	static InlineBitmap FromRawValue(WordType InValue) requires (mm::Bit::GetWordCount<WordType>(TCapacity) == 1)
	{
		InlineBitmap Bitmap;

		Bitmap.Words[0] = InValue;

		return Bitmap;
	}

	InlineBitmap()
	{
	}

	~InlineBitmap()
	{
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
		MM_ASSERT(InItemIndex < TCapacity);

		mm::Bit::Set(Words, InItemIndex);
	}

	MM_FORCEINLINE void Set(const InlineBitmap& InOther)
	{
		for (uint32 i = 0; i < mm::CountOf(Words); ++i)
		{
			Words[i] |= InOther.Words[i];
		}
	}

	MM_FORCEINLINE void Clear(uint32 InItemIndex)
	{
		MM_ASSERT(InItemIndex < TCapacity);

		mm::Bit::Clear(Words, InItemIndex);
	}

	MM_FORCEINLINE void Clear(const InlineBitmap& InOther)
	{
		for (uint32 i = 0; i < mm::CountOf(Words); ++i)
		{
			Words[i] &= ~InOther.Words[i];
		}
	}

	MM_NODISCARD MM_FORCEINLINE bool Test(uint32 InItemIndex) const
	{
		MM_ASSERT(InItemIndex < TCapacity);

		return mm::Bit::Test(Words, InItemIndex);
	}

	MM_NODISCARD MM_FORCEINLINE bool TestAny() const
	{
		return mm::Bit::TestAny(Words, TCapacity);
	}

	bool FindNextFree(uint32& OutItemIndex, uint32 InStartWordIndex = 0)
	{
		return mm::Bit::FindNextFree(Words, TCapacity, OutItemIndex, InStartWordIndex);
	}

	void Set()
	{
		mm::Bit::SetAll(Words, TCapacity);
	}

	void Clear()
	{
		mm::Bit::ClearAll(Words, TCapacity);
	}

	void SetMany(uint32 InStart, uint32 InCount)
	{
		mm::Bit::SetMany<WordType>(Words, InStart, InCount);
	}

	void ClearMany(uint32 InStart, uint32 InCount)
	{
		mm::Bit::ClearMany<WordType>(Words, InStart, InCount);
	}

	MM_NODISCARD uint32 GetSize()
	{
		uint32 Size = 0;

		for (uint32 i = 0; i < mm::CountOf(Words); ++i)
		{
			Size += mm::Bit::Popcnt(Words[i]);
		}

		return Size;
	}

	MM_NODISCARD uint32 GetCapacity()
	{
		return TCapacity;
	}

	MM_NODISCARD InlineBitmap Union(const InlineBitmap& InOther) const requires (mm::Bit::GetWordCount<WordType>(TCapacity) == 1)
	{
		return FromRawValue(Words[0] | InOther.Words[0]);
	}

	MM_NODISCARD InlineBitmap Intersection(const InlineBitmap& InOther) const requires (mm::Bit::GetWordCount<WordType>(TCapacity) == 1)
	{
		return FromRawValue(Words[0] & InOther.Words[0]);
	}

	MM_NODISCARD InlineBitmap Except(const InlineBitmap& InOther) const requires (mm::Bit::GetWordCount<WordType>(TCapacity) == 1)
	{
		return FromRawValue(Words[0] & ~InOther.Words[0]);
	}

	MM_NODISCARD bool operator ==(const InlineBitmap& InOther) const requires (mm::Bit::GetWordCount<WordType>(TCapacity) == 1)
	{
		return Words[0] == InOther.Words[0];
	}

	MM_NODISCARD bool operator !=(const InlineBitmap& InOther) const requires (mm::Bit::GetWordCount<WordType>(TCapacity) == 1)
	{
		return Words[0] != InOther.Words[0];
	}

	MM_NODISCARD operator bool() const requires (mm::Bit::GetWordCount<WordType>(TCapacity) == 1)
	{
		return Words[0] != 0;
	}

private:
	WordType Words[mm::Bit::GetWordCount<WordType>(TCapacity)] = {};
};

MM_NAMESPACE_END()
