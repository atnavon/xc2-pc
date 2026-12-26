#pragma once

#include "mm.h"

#include "Algorithm.h"

MM_NAMESPACE(mm)

#define MM_ENUM_BITMAP(enum_type, bitmap_type) using bitmap_type = mm::EnumBitmap<enum_type, enum_type##_COUNT>;

MM_FORWARD_TEMPLATE template <typename TEnumType, TEnumType TCapacity>
class EnumBitmap
{
	using WordType = T_Cond<TCapacity <= 8, uint8, T_Cond<TCapacity <= 16, uint16, T_Cond<TCapacity <= 32, uint32, uint64>>>;

	template <bool TConst>
	class Iterator
	{
	public:
		using BitmapType = T_Cond<TConst, const EnumBitmap, EnumBitmap>;

		explicit Iterator(BitmapType& InBitmap, uint32 InIndex)
			: Owner(InBitmap)
			, Index(InIndex)
		{
		}

		MM_FORCEINLINE bool operator !=(const Iterator& InOther) const
		{
			return Index != InOther.Index;
		}

		MM_FORCEINLINE void operator ++()
		{
			Index = mm::Bit::FindNext(Owner.Words, TCapacity, Index);
		}

		MM_FORCEINLINE TEnumType operator *()
		{
			return (TEnumType)Index;
		}

		MM_FORCEINLINE explicit operator bool() const
		{
			return Index < TCapacity;
		}

		MM_FORCEINLINE operator Iterator<true>() const requires (not TConst)
		{
			return Iterator<true>(Owner, Index);
		}

		MM_FORCEINLINE void RemoveCurrent() requires (not TConst)
		{
			Owner.Clear((TEnumType)Index);
		}

	private:
		BitmapType& Owner;
		uint32 Index;

		friend class EnumBitmap;
	};

public:
	static EnumBitmap All()
	{
		EnumBitmap Bitmap;

		Bitmap.Set();

		return Bitmap;
	}

	static EnumBitmap FromRawValue(WordType InValue) requires (mm::Bit::GetWordCount<WordType>(TCapacity) == 1)
	{
		EnumBitmap Bitmap;

		Bitmap.Words[0] = InValue;

		return Bitmap;
	}

	EnumBitmap()
	{
	}

	template<typename... TEnumTypes> requires (C_Same<TEnumType, TEnumTypes> and ...)
	EnumBitmap(TEnumTypes... InValues)
	{
		(Set(InValues), ...);
	}

	~EnumBitmap()
	{
	}

	MM_COLLECTION_ITER_BOILERPLATE(mm::Bit::FindFirst(Words, TCapacity), mm::Bit::FindLast(Words, TCapacity), TCapacity)

	MM_FORCEINLINE bool Set(TEnumType InValue, bool bInValue)
	{
		if (bInValue)
		{
			return Set(InValue);
		}
		else
		{
			return Clear(InValue);
		}
	}

	MM_FORCEINLINE bool Set(TEnumType InValue)
	{
		MM_ASSERT(InValue < TCapacity);

		bool bWasSet = Test(InValue);

		mm::Bit::Set(Words, InValue);

		return not bWasSet;
	}

	MM_FORCEINLINE void Set(const EnumBitmap& InOther)
	{
		for (uint32 i = 0; i < mm::CountOf(Words); ++i)
		{
			Words[i] |= InOther.Words[i];
		}
	}

	MM_FORCEINLINE bool Clear(TEnumType InValue)
	{
		MM_ASSERT(InValue < TCapacity);

		bool bWasSet = Test(InValue);

		mm::Bit::Clear(Words, InValue);

		return bWasSet;
	}

	MM_FORCEINLINE void Clear(const EnumBitmap& InOther)
	{
		for (uint32 i = 0; i < mm::CountOf(Words); ++i)
		{
			Words[i] &= ~InOther.Words[i];
		}
	}

	MM_FORCEINLINE void Toggle(TEnumType InValue)
	{
		mm::Bit::Toggle(Words, InValue);
	}

	MM_NODISCARD MM_FORCEINLINE bool Test(TEnumType InValue) const
	{
		MM_ASSERT(InValue < TCapacity);

		return mm::Bit::Test(Words, InValue);
	}

	MM_NODISCARD MM_FORCEINLINE bool TestAny() const
	{
		return mm::Bit::TestAny(Words, TCapacity);
	}

	MM_NODISCARD MM_FORCEINLINE bool TestAny(const EnumBitmap& InOther) const
	{
		for (uint32 i = 0; i < mm::CountOf(Words); ++i)
		{
			if (Words[i] & InOther.Words[i])
			{
				return true;
			}
		}

		return false;
	}

	template <typename... TEnumTypes>
	MM_NODISCARD MM_FORCEINLINE bool TestAny(TEnumType InValue, TEnumTypes... InValues) const requires (C_Same<TEnumType, TEnumTypes> and ...)
	{
		return mm::Bit::Test(Words, InValue) or (mm::Bit::Test(Words, InValues) or ...);
	}

	template <typename... TEnumTypes>
	MM_NODISCARD MM_FORCEINLINE bool TestAll(TEnumType InValue, TEnumTypes... InValues) const requires (C_Same<TEnumType, TEnumTypes> and ...)
	{
		return mm::Bit::Test(Words, InValue) and (mm::Bit::Test(Words, InValues) and ...);
	}

	MM_NODISCARD MM_FORCEINLINE bool TestAll(const EnumBitmap& InOther) const
	{
		for (uint32 i = 0; i < mm::CountOf(Words); ++i)
		{
			if ((Words[i] & InOther.Words[i]) != InOther.Words[i])
			{
				return false;
			}
		}

		return true;
	}

	void Set()
	{
		mm::Bit::SetAll(Words, TCapacity);
	}

	void Clear()
	{
		mm::Bit::ClearAll(Words, TCapacity);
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

	MM_NODISCARD EnumBitmap Union(const EnumBitmap& InOther) const requires (mm::Bit::GetWordCount<WordType>(TCapacity) == 1)
	{
		return FromRawValue(Words[0] | InOther.Words[0]);
	}

	MM_NODISCARD EnumBitmap Intersection(const EnumBitmap& InOther) const requires (mm::Bit::GetWordCount<WordType>(TCapacity) == 1)
	{
		return FromRawValue(Words[0] & InOther.Words[0]);
	}

	MM_NODISCARD EnumBitmap Except(const EnumBitmap& InOther) const requires (mm::Bit::GetWordCount<WordType>(TCapacity) == 1)
	{
		return FromRawValue(Words[0] & ~InOther.Words[0]);
	}

	MM_NODISCARD bool operator ==(const EnumBitmap& InOther) const requires (mm::Bit::GetWordCount<WordType>(TCapacity) == 1)
	{
		return Words[0] == InOther.Words[0];
	}

	MM_NODISCARD bool operator !=(const EnumBitmap& InOther) const requires (mm::Bit::GetWordCount<WordType>(TCapacity) == 1)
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
