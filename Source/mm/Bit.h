#pragma once

#include "mm.h"

MM_NAMESPACE(mm)
MM_NAMESPACE(Bit)

template <C_IntegerOrEnum TType>
MM_FORCEINLINE constexpr TType SwapEndian(TType InValue)
{
	return std::byteswap<T_Integral<TType>>(InValue);
}

MM_FORCEINLINE constexpr float SwapEndian(float InValue)
{
	return std::bit_cast<float>(SwapEndian(std::bit_cast<uint32>(InValue)));
}

MM_FORCEINLINE constexpr double SwapEndian(double InValue)
{
	return std::bit_cast<double>(SwapEndian(std::bit_cast<uint64>(InValue)));
}

template <C_IntegerOrEnum TType>
MM_FORCEINLINE constexpr int32 Width(TType InValue)
{
	return std::bit_width<T_Integral<TType>>(InValue);
}

template <C_IntegerOrEnum TType>
MM_FORCEINLINE constexpr int32 Ctz(TType InValue)
{
	return std::countr_zero<T_Integral<TType>>(InValue);
}

template <C_IntegerOrEnum TType>
MM_FORCEINLINE constexpr int32 Clz(TType InValue)
{
	return std::countl_zero<T_Integral<TType>>(InValue);
}

template <C_IntegerOrEnum TType>
MM_FORCEINLINE constexpr int32 Popcnt(TType InValue)
{
	return std::popcount<T_Integral<TType>>(InValue);
}

template <C_IntegerOrEnum TType>
MM_FORCEINLINE constexpr TType Rotr(TType InValue, int32 InRotation)
{
	return std::rotr<T_Integral<TType>>(InValue, InRotation);
}

template <C_IntegerOrEnum TType>
MM_FORCEINLINE constexpr TType Rotl(TType InValue, int32 InRotation)
{
	return std::rotl<T_Integral<TType>>(InValue, InRotation);
}

template <C_IntegerOrEnum TFlagsType>
MM_FORCEINLINE void Set(TFlagsType& InFlags, uint8 InIndex, bool bValue)
{
	MM_ASSERT(InIndex < (sizeof(TFlagsType) * 8));

	mm::Flag::Set(InFlags, TFlagsType(1) << InIndex, bValue);
}

template <C_IntegerOrEnum TFlagsType>
MM_FORCEINLINE bool Toggle(TFlagsType& InFlags, uint8 InIndex)
{
	MM_ASSERT(InIndex < (sizeof(TFlagsType) * 8));

	return mm::Flag::Toggle(InFlags, TFlagsType(1) << InIndex);
}

template <C_IntegerOrEnum TFlagsType>
MM_FORCEINLINE void Set(TFlagsType& InFlags, uint8 InIndex)
{
	Set(InFlags, InIndex, true);
}

template <C_IntegerOrEnum TFlagsType>
MM_FORCEINLINE void Clear(TFlagsType& InFlags, uint8 InIndex)
{
	Set(InFlags, InIndex, false);
}

template <C_IntegerOrEnum TFlagsType>
MM_NODISCARD MM_FORCEINLINE bool Test(TFlagsType InFlags, uint8 InIndex)
{
	MM_ASSERT(InIndex < (sizeof(TFlagsType) * 8));

	return mm::Flag::Test(InFlags, TFlagsType(1) << InIndex);
}

template <C_Integer TWordType>
MM_FORCEINLINE constexpr uint32 GetWordBits()
{
	return sizeof(TWordType) * 8;
}

template <C_Integer TWordType>
MM_FORCEINLINE constexpr uint32 GetWordCount(uint32 InCapacity)
{
	constexpr uint32 WordBits = GetWordBits<TWordType>();

	return (InCapacity + WordBits - 1) / WordBits;
}

template <C_Integer TWordType>
MM_FORCEINLINE void Set(TWordType* InWords, uint32 InIndex)
{
	constexpr uint32 WordBits = GetWordBits<TWordType>();

	uint32 WordIndex = InIndex / WordBits;
	uint32 BitIndex = InIndex % WordBits;

	InWords[WordIndex] |= (TWordType(1) << BitIndex);
}

template <C_Integer TWordType>
MM_FORCEINLINE void Clear(TWordType* InWords, uint32 InIndex)
{
	constexpr uint32 WordBits = GetWordBits<TWordType>();

	uint32 WordIndex = InIndex / WordBits;
	uint32 BitIndex = InIndex % WordBits;

	InWords[WordIndex] &= ~(TWordType(1) << BitIndex);
}

template <C_Integer TWordType>
MM_FORCEINLINE void Toggle(TWordType* InWords, uint32 InIndex)
{
	constexpr uint32 WordBits = GetWordBits<TWordType>();

	uint32 WordIndex = InIndex / WordBits;
	uint32 BitIndex = InIndex % WordBits;

	InWords[WordIndex] ^= (TWordType(1) << BitIndex);
}

template <C_Integer TWordType>
MM_NODISCARD MM_FORCEINLINE bool Test(TWordType* InWords, uint32 InIndex)
{
	constexpr uint32 WordBits = GetWordBits<TWordType>();

	uint32 WordIndex = InIndex / WordBits;
	uint32 BitIndex = InIndex % WordBits;

	return InWords[WordIndex] & (TWordType(1) << BitIndex);
}

template <C_Integer TWordType>
MM_FORCEINLINE bool TestAny(TWordType* InWords, uint32 InCapacity)
{
	for (uint32 i = 0; i < GetWordCount<TWordType>(InCapacity); ++i)
	{
		if (InWords[i])
		{
			return true;
		}
	}

	return false;
}

template <C_IntegerOrEnum TType>
MM_FORCEINLINE constexpr TType Mask(uint32 InSize)
{
	if (InSize == GetWordBits<TType>())
	{
		return ~TType(0);
	}
	else
	{
		return (TType(1) << InSize) - 1;
	}
}

template <C_Integer TWordType>
void SetMany(TWordType* InWords, uint32 InIndex, uint32 InCount)
{
	if (InCount == 0)
	{
		return;
	}

	constexpr uint32 WordBits = GetWordBits<TWordType>();

	uint32 FirstWordIndex = InIndex / WordBits;
	uint32 FirstBitIndex = InIndex % WordBits;
	uint32 LastWordIndex = (InIndex + InCount - 1) / WordBits;
	uint32 LastBitIndex = (InIndex + InCount - 1) % WordBits;
	TWordType FirstMask = TWordType(~Mask<TWordType>(FirstBitIndex));
	TWordType LastMask = Mask<TWordType>(LastBitIndex + 1);

	if (FirstWordIndex == LastWordIndex)
	{
		InWords[FirstWordIndex] |= FirstMask & LastMask;
	}
	else
	{
		InWords[FirstWordIndex] |= FirstMask;
		InWords[LastWordIndex] |= LastMask;

		if (uint32 FullWordCount = LastWordIndex - FirstWordIndex - 1)
		{
			mm::Mem::SetN(InWords + FirstWordIndex + 1, TWordType(~TWordType(0)), FullWordCount);
		}
	}
}

template <C_Integer TWordType>
void ClearMany(TWordType* InWords, uint32 InIndex, uint32 InCount)
{
	if (InCount == 0)
	{
		return;
	}

	constexpr uint32 WordBits = GetWordBits<TWordType>();

	uint32 FirstWordIndex = InIndex / WordBits;
	uint32 FirstBitIndex = InIndex % WordBits;
	uint32 LastWordIndex = (InIndex + InCount - 1) / WordBits;
	uint32 LastBitIndex = (InIndex + InCount - 1) % WordBits;
	TWordType FirstMask = TWordType(~Mask<TWordType>(FirstBitIndex));
	TWordType LastMask = Mask<TWordType>(LastBitIndex + 1);

	if (FirstWordIndex == LastWordIndex)
	{
		InWords[FirstWordIndex] &= TWordType(~(FirstMask & LastMask));
	}
	else
	{
		InWords[FirstWordIndex] &= TWordType(~FirstMask);
		InWords[LastWordIndex] &= TWordType(~LastMask);

		if (uint32 FullWordCount = LastWordIndex - FirstWordIndex - 1)
		{
			mm::Mem::ZeroN(InWords + FirstWordIndex + 1, FullWordCount);
		}
	}
}

template <C_Integer TWordType>
bool TestMany(TWordType* InWords, uint32 InIndex, uint32 InCount)
{
	if (InCount == 0)
	{
		return false;
	}

	constexpr uint32 WordBits = GetWordBits<TWordType>();

	uint32 FirstWordIndex = InIndex / WordBits;
	uint32 FirstBitIndex = InIndex % WordBits;
	uint32 LastWordIndex = (InIndex + InCount - 1) / WordBits;
	uint32 LastBitIndex = (InIndex + InCount - 1) % WordBits;
	TWordType FirstMask = TWordType(~Mask<TWordType>(FirstBitIndex));
	TWordType LastMask = Mask<TWordType>(LastBitIndex + 1);

	if (FirstWordIndex == LastWordIndex)
	{
		return (InWords[FirstWordIndex] & FirstMask & LastMask) != 0;
	}

	if ((InWords[FirstWordIndex] & FirstMask) or (InWords[LastWordIndex] & LastMask))
	{
		return true;
	}

	for (uint32 i = FirstWordIndex + 1; i < LastWordIndex; ++i)
	{
		if (InWords[i])
		{
			return true;
		}
	}

	return false;
}

template <C_Integer TWordType>
MM_FORCEINLINE void SetAll(TWordType* InWords, uint32 InCapacity)
{
	SetMany(InWords, 0, InCapacity);
}

template <C_Integer TWordType>
MM_FORCEINLINE void ClearAll(TWordType* InWords, uint32 InCapacity)
{
	mm::Mem::ZeroN(InWords, GetWordCount<TWordType>(InCapacity));
}

template <C_Integer TWordType>
MM_FORCEINLINE uint32 FindFirst(TWordType* InWords, uint32 InCapacity)
{
	constexpr uint32 WordBits = GetWordBits<TWordType>();

	for (uint32 i = 0; i < GetWordCount<TWordType>(InCapacity); ++i)
	{
		if (InWords[i])
		{
			return (i * WordBits) + Ctz(InWords[i]);
		}
	}

	return InCapacity;
}

template <C_Integer TWordType>
MM_FORCEINLINE uint32 FindLast(TWordType* InWords, uint32 InCapacity)
{
	constexpr uint32 WordBits = GetWordBits<TWordType>();

	for (uint32 i = GetWordCount<TWordType>(InCapacity); i--; )
	{
		if (InWords[i])
		{
			return (i * WordBits) + WordBits - Clz(InWords[i]) - 1;
		}
	}

	return InCapacity;
}

template <C_Integer TWordType>
MM_FORCEINLINE uint32 FindNext(TWordType* InWords, uint32 InCapacity, uint32 InIndex)
{
	constexpr uint32 WordBits = GetWordBits<TWordType>();

	uint32 WordIndex = InIndex / WordBits;
	uint32 BitIndex = InIndex % WordBits;

	if (BitIndex < WordBits - 1)
	{
		if (TWordType MaskedWord = InWords[WordIndex] & ~Mask<TWordType>(BitIndex + 1))
		{
			return (WordIndex * WordBits) + Ctz(MaskedWord);
		}
	}

	for (uint32 i = WordIndex + 1; i < GetWordCount<TWordType>(InCapacity); ++i)
	{
		if (InWords[i])
		{
			return (i * WordBits) + Ctz(InWords[i]);
		}
	}

	return InCapacity;
}

template <C_Integer TWordType>
bool FindNextFree(TWordType* InWords, uint32 InCapacity, uint32& OutItemIndex, uint32 InStartWordIndex = 0)
{
	constexpr uint32 WordBits = GetWordBits<TWordType>();
	uint32 WordIndex;
	uint32 BitIndex;

	for (uint32 i = InStartWordIndex; i < GetWordCount<TWordType>(InCapacity); ++i)
	{
		if (InWords[i] != ~TWordType(0))
		{
			WordIndex = i;
			BitIndex = Ctz(~InWords[i]);
			OutItemIndex = WordIndex * WordBits + BitIndex;

			if (OutItemIndex >= InCapacity)
			{
				return false;
			}

			return true;
		}
	}

	return false;
}

MM_NAMESPACE_END()
MM_NAMESPACE_END()
