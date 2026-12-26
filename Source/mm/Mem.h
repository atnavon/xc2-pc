#pragma once

#include "mm.h"

MM_NAMESPACE(mm)
MM_NAMESPACE(Mem)

MM_FORCEINLINE bool Equals(const void* InPtr1, const void* InPtr2, uint64 InSize)
{
	return not ::memcmp(InPtr1, InPtr2, InSize);
}

template <C_POD TType, uint32 TCount>
MM_FORCEINLINE bool Equals(const TType(&InPtr1)[TCount], const TType(&InPtr2)[TCount])
{
	return not ::memcmp(InPtr1, InPtr2, TCount * sizeof(TType));
}

template <C_POD TType>
MM_FORCEINLINE bool EqualsN(const TType* InPtr1, const TType* InPtr2, uint32 InCount)
{
	return not ::memcmp(InPtr1, InPtr2, InCount * sizeof(TType));
}

MM_FORCEINLINE void Zero(void* InPtr, uint64 InSize)
{
	::memset(InPtr, 0, InSize);
}

template <C_POD TType, uint32 TCount>
MM_FORCEINLINE void Zero(TType(&InPtr)[TCount])
{
	::memset(InPtr, 0, TCount * sizeof(TType));
}

template <C_POD TType>
MM_FORCEINLINE void ZeroN(TType* InPtr, uint32 InCount)
{
	::memset(InPtr, 0, InCount * sizeof(TType));
}

MM_FORCEINLINE void Set(void* InPtr, uint8 InValue, uint64 InSize)
{
	::memset(InPtr, InValue, InSize);
}

template <typename TType, uint32 TCount>
MM_FORCEINLINE void Set(TType(&InPtr)[TCount], const TType& InValue)
{
	for (uint32 i = 0; i < TCount; ++i)
	{
		InPtr[i] = InValue;
	}
}

template <typename TType>
MM_FORCEINLINE void SetN(TType* InPtr, const TType& InValue, uint32 InCount)
{
	for (uint32 i = 0; i < InCount; ++i)
	{
		InPtr[i] = InValue;
	}
}

MM_FORCEINLINE void Copy(void* InDst, const void* InSrc, uint64 InSize)
{
	::memcpy(InDst, InSrc, InSize);
}

template <C_POD TType, uint32 TCount>
MM_FORCEINLINE void Copy(TType(&InDst)[TCount], const TType(&InSrc)[TCount])
{
	::memcpy(InDst, InSrc, TCount * sizeof(TType));
}

template <C_POD TType>
MM_FORCEINLINE void CopyN(TType* InDst, const TType* InSrc, uint32 InCount)
{
	::memcpy(InDst, InSrc, InCount * sizeof(TType));
}

MM_FORCEINLINE void Move(void* InDst, const void* InSrc, uint64 InSize)
{
	::memmove(InDst, InSrc, InSize);
}

template <C_POD TType, uint32 TCount>
MM_FORCEINLINE void Move(TType(&InDst)[TCount], const TType(&InSrc)[TCount])
{
	::memmove(InDst, InSrc, TCount * sizeof(TType));
}

template <C_POD TType>
MM_FORCEINLINE void MoveN(TType* InDst, const TType* InSrc, uint32 InCount)
{
	::memmove(InDst, InSrc, InCount * sizeof(TType));
}

MM_FORCEINLINE bool Update(void* InDst, const void* InSrc, uint64 InSize)
{
	if (not ::memcmp(InDst, InSrc, InSize))
	{
		return false;
	}

	::memcpy(InDst, InSrc, InSize);

	return true;
}

template <typename TType, typename TType2>
MM_FORCEINLINE bool Update(TType& InDst, const TType2& InSrc)
{
	if (InDst == static_cast<TType>(InSrc))
	{
		return false;
	}

	InDst = static_cast<TType>(InSrc);

	return true;
}

template <C_POD TType>
MM_FORCEINLINE bool UpdateN(TType* InDst, const TType* InSrc, uint32 InCount)
{
	if (not ::memcmp(InDst, InSrc, InCount * sizeof(TType)))
	{
		return false;
	}

	::memcpy(InDst, InSrc, InCount * sizeof(TType));

	return true;
}

MM_FORCEINLINE const void* Offset(const void* InBase, int64 InOffset)
{
	return static_cast<const uint8*>(InBase) + InOffset;
}

MM_FORCEINLINE void* Offset(void* InBase, int64 InOffset)
{
	return static_cast<uint8*>(InBase) + InOffset;
}

MM_FORCEINLINE const void* Stride(const void* InBase, uint32 InStride, uint32 InIndex)
{
	return static_cast<const uint8*>(InBase) + InIndex * InStride;
}

MM_FORCEINLINE void* Stride(void* InBase, uint32 InStride, uint32 InIndex)
{
	return static_cast<uint8*>(InBase) + InIndex * InStride;
}

template <typename TType>
MM_FORCEINLINE const TType* Stride(const void* InBase, uint32 InStride, uint32 InIndex)
{
	return static_cast<const TType*>(Stride(InBase, InStride, InIndex));
}

template <typename TType>
MM_FORCEINLINE TType* Stride(void* InBase, uint32 InStride, uint32 InIndex)
{
	return static_cast<TType*>(Stride(InBase, InStride, InIndex));
}

MM_FORCEINLINE const void* OffsetStride(const void* InBase, int64 InOffset, uint32 InStride, uint32 InIndex)
{
	return static_cast<const uint8*>(InBase) + InOffset + InIndex * InStride;
}

MM_FORCEINLINE void* OffsetStride(void* InBase, int64 InOffset, uint32 InStride, uint32 InIndex)
{
	return static_cast<uint8*>(InBase) + InOffset + InIndex * InStride;
}

template <typename TType>
MM_FORCEINLINE const TType* OffsetStride(const void* InBase, int64 InOffset, uint32 InStride, uint32 InIndex)
{
	return static_cast<const TType*>(OffsetStride(InBase, InOffset, InStride, InIndex));
}

template <typename TType>
MM_FORCEINLINE TType* OffsetStride(void* InBase, int64 InOffset, uint32 InStride, uint32 InIndex)
{
	return static_cast<TType*>(OffsetStride(InBase, InOffset, InStride, InIndex));
}

template <typename TType>
MM_FORCEINLINE const TType* Offset(const void* InBase, int64 InOffset)
{
	return static_cast<const TType*>(Offset(InBase, InOffset));
}

template <typename TType>
MM_FORCEINLINE TType* Offset(void* InBase, int64 InOffset)
{
	return static_cast<TType*>(Offset(InBase, InOffset));
}

template <typename TType>
MM_FORCEINLINE const TType* Offset(const void* InBase, int64 InOffset, uint32 InIndex)
{
	return &Offset<TType>(InBase, InOffset)[InIndex];
}

template <typename TType>
MM_FORCEINLINE TType* Offset(void* InBase, int64 InOffset, uint32 InIndex)
{
	return &Offset<TType>(InBase, InOffset)[InIndex];
}

MM_FORCEINLINE uint64 OffsetOf(const void* InBase, const void* InValue)
{
	return uint64(static_cast<const uint8*>(InValue) - static_cast<const uint8*>(InBase));
}

MM_NAMESPACE_END()
MM_NAMESPACE_END()
