#pragma once

#include "mm.h"

#include "Rand.h"

MM_NAMESPACE(mm)
MM_NAMESPACE(Algo)

template <typename TItemType, uint32 TCount, C_Equatable<TItemType> TValueType>
static uint32 IndexOf(TItemType(&InArray)[TCount], const TValueType& InItem)
{
	for (uint32 i = 0; i < TCount; ++i)
	{
		if (InArray[i] == InItem)
		{
			return i;
		}
	}

	return NO_INDEX;
}

template <C_ConstIterator TIterator, C_Equatable<T_Dereference<TIterator>> TValueType>
static uint32 IndexOf(TIterator StartIter, TIterator EndIter, const TValueType& InItem)
{
	uint32 Index = 0;

	for (auto Iter = StartIter; Iter != EndIter; ++Iter)
	{
		if (*Iter == InItem)
		{
			return Index;
		}

		Index++;
	}

	return NO_INDEX;
}

template <typename TItemType, uint32 TCount, C_Invocable<bool, TItemType> TFunction>
static uint32 IndexOfWhere(TItemType(&InArray)[TCount], const TFunction& InFunction)
{
	for (uint32 i = 0; i < TCount; ++i)
	{
		if (InFunction(InArray[i]))
		{
			return i;
		}
	}

	return NO_INDEX;
}

template <C_ConstIterator TIterator, C_Invocable<bool, T_Dereference<TIterator>> TFunction>
static uint32 IndexOfWhere(TIterator StartIter, TIterator EndIter, const TFunction& InFunction)
{
	uint32 Index = 0;

	for (auto Iter = StartIter; Iter != EndIter; ++Iter)
	{
		if (InFunction(*Iter))
		{
			return Index;
		}

		Index++;
	}

	return NO_INDEX;
}

template <C_ConstIterator TIterator, C_Equatable<T_Dereference<TIterator>> TValueType>
static TIterator Find(TIterator StartIter, TIterator EndIter, const TValueType& InItem)
{
	for (auto Iter = StartIter; Iter != EndIter; ++Iter)
	{
		if (*Iter == InItem)
		{
			return Iter;
		}
	}

	return EndIter;
}

template <C_ConstIterator TIterator, C_Invocable<bool, T_Dereference<TIterator>> TFunction>
static TIterator FindWhere(TIterator StartIter, TIterator EndIter, const TFunction& InFunction)
{
	for (auto Iter = StartIter; Iter != EndIter; ++Iter)
	{
		if (InFunction(*Iter))
		{
			return Iter;
		}
	}

	return EndIter;
}

template <typename TItemType, uint32 TCount, C_Equatable<TItemType> TValueType>
static TItemType* TryFind(TItemType(&InArray)[TCount], const TValueType& InItem)
{
	for (uint32 i = 0; i < TCount; ++i)
	{
		if (InArray[i] == InItem)
		{
			return &InArray[i];
		}
	}

	return nullptr;
}

template <C_ConstIterator TIterator, C_Equatable<T_Dereference<TIterator>> TValueType>
static T_Dereference<TIterator>* TryFind(TIterator StartIter, TIterator EndIter, const TValueType& InItem)
{
	for (auto Iter = StartIter; Iter != EndIter; ++Iter)
	{
		if (*Iter == InItem)
		{
			return &(*Iter);
		}
	}

	return nullptr;
}

template <typename TItemType, uint32 TCount, C_Invocable<bool, const TItemType&> TFunction>
static TItemType* TryFindWhere(TItemType(&InArray)[TCount], const TFunction& InFunction)
{
	for (uint32 i = 0; i < TCount; ++i)
	{
		if (InFunction(InArray[i]))
		{
			return &InArray[i];
		}
	}

	return nullptr;
}

template <C_ConstIterator TIterator, C_Invocable<bool, T_Dereference<TIterator>> TFunction>
static T_Dereference<TIterator>* TryFindWhere(TIterator StartIter, TIterator EndIter, const TFunction& InFunction)
{
	for (auto Iter = StartIter; Iter != EndIter; ++Iter)
	{
		if (InFunction(*Iter))
		{
			return &(*Iter);
		}
	}

	return nullptr;
}

template <typename TItemType, uint32 TCount, C_Equatable<TItemType> TValueType>
static bool Any(TItemType(&InArray)[TCount], const TValueType& InItem)
{
	for (uint32 i = 0; i < TCount; ++i)
	{
		if (InArray[i] == InItem)
		{
			return true;
		}
	}

	return false;
}

template <C_ConstIterator TIterator, C_Equatable<T_Dereference<TIterator>> TValueType>
static bool Any(TIterator StartIter, TIterator EndIter, const TValueType& InItem)
{
	for (auto Iter = StartIter; Iter != EndIter; ++Iter)
	{
		if (*Iter == InItem)
		{
			return true;
		}
	}

	return false;
}

template <typename TItemType, uint32 TCount, C_Invocable<bool, const TItemType&> TFunction>
static bool AnyWhere(TItemType(&InArray)[TCount], const TFunction& InFunction)
{
	for (uint32 i = 0; i < TCount; ++i)
	{
		if (InFunction(InArray[i]))
		{
			return true;
		}
	}

	return false;
}

template <C_ConstIterator TIterator, C_Invocable<bool, T_Dereference<TIterator>> TFunction>
static bool AnyWhere(TIterator StartIter, TIterator EndIter, const TFunction& InFunction)
{
	for (auto Iter = StartIter; Iter != EndIter; ++Iter)
	{
		if (InFunction(*Iter))
		{
			return true;
		}
	}

	return false;
}

template <C_ConstIterator TIterator, C_Equatable<T_Dereference<TIterator>> TValueType>
static uint32 Count(TIterator StartIter, TIterator EndIter, const TValueType& InItem)
{
	uint32 Count = 0;

	for (auto Iter = StartIter; Iter != EndIter; ++Iter)
	{
		if (*Iter == InItem)
		{
			Count++;
		}
	}

	return Count;
}

template <typename TItemType, uint32 TCount, C_Invocable<bool, const TItemType&> TFunction>
static uint32 CountWhere(TItemType(&InArray)[TCount], const TFunction& InFunction)
{
	uint32 Count = 0;

	for (uint32 i = 0; i < TCount; ++i)
	{
		if (InFunction(InArray[i]))
		{
			Count++;
		}
	}

	return Count;
}

template <C_ConstIterator TIterator, C_Invocable<bool, T_Dereference<TIterator>> TFunction>
static uint32 CountWhere(TIterator StartIter, TIterator EndIter, const TFunction& InFunction)
{
	uint32 Count = 0;

	for (auto Iter = StartIter; Iter != EndIter; ++Iter)
	{
		if (InFunction(*Iter))
		{
			Count++;
		}
	}

	return Count;
}

template <C_Iterator TIterator, C_Equatable<T_Dereference<TIterator>> TValueType>
static bool Remove(TIterator StartIter, TIterator EndIter, const TValueType& InItem)
{
	for (auto Iter = StartIter; Iter != EndIter; ++Iter)
	{
		if (*Iter == InItem)
		{
			Iter.RemoveCurrent();

			return true;
		}
	}

	return false;
}

template <C_Iterator TIterator, C_Invocable<bool, T_Dereference<TIterator>> TFunction>
static bool RemoveWhere(TIterator StartIter, TIterator EndIter, const TFunction& InFunction)
{
	for (auto Iter = StartIter; Iter != EndIter; ++Iter)
	{
		if (InFunction(*Iter))
		{
			Iter.RemoveCurrent();

			return true;
		}
	}

	return false;
}

template <C_Iterator TIterator, C_Equatable<T_Dereference<TIterator>> TValueType>
static uint32 RemoveAll(TIterator Iter, const TValueType& InItem)
{
	uint32 Count = 0;

	while (Iter)
	{
		if (*Iter == InItem)
		{
			Iter.RemoveCurrent();

			Count++;
		}

		++Iter;
	}

	return Count;
}

template <C_Iterator TIterator, C_Invocable<bool, T_Dereference<TIterator>> TFunction>
static uint32 RemoveAllWhere(TIterator Iter, const TFunction& InFunction)
{
	uint32 Count = 0;

	while (Iter)
	{
		if (InFunction(*Iter))
		{
			Iter.RemoveCurrent();

			Count++;
		}

		++Iter;
	}

	return Count;
}

template <C_Iterator TIterator>
static void Fill(TIterator StartIter, TIterator EndIter, const T_Dereference<TIterator>& InValue)
{
	for (auto Iter = StartIter; Iter != EndIter; ++Iter)
	{
		*Iter = InValue;
	}
}

template <typename TItemType>
static void Sort(TItemType* InStart, TItemType* InEnd)
{
	std::sort(InStart, InEnd);
}

template <typename TItemType, C_Invocable<bool, TItemType, TItemType> TFunction>
static void Sort(TItemType* InStart, TItemType* InEnd, const TFunction& InFunction)
{
	std::sort(InStart, InEnd, InFunction);
}

template <typename TItemType, C_Invocable<bool, TItemType, TItemType> TFunction>
static void StableSort(TItemType* InStart, TItemType* InEnd, const TFunction& InFunction)
{
	std::stable_sort(InStart, InEnd, InFunction);
}

template <typename TItemType, C_Invocable<int32, TItemType> TFunction>
static uint32 BinarySearch(const TItemType* InStart, const TItemType* InEnd, const TFunction& InFunction)
{
	uint32 Count = InEnd - InStart;
	uint32 Start = 0;
	uint32 Remaining = Count;

	while (Remaining > 0)
	{
		uint32 Half = Remaining / 2;
		int32 Cmp = InFunction(InStart[Start + Half]);

		if (Cmp < 0)
		{
			Start += Half + 1;
			Remaining -= Half + 1;
		}
		else if (Cmp > 0)
		{
			Remaining = Half;
		}
		else
		{
			return Start + Half;
		}
	}

	return NO_INDEX;
}

template <typename TItemType, C_Invocable<int32, TItemType> TFunction>
static TItemType* TryBinarySearch(TItemType* InStart, TItemType* InEnd, const TFunction& InFunction)
{
	uint32 Index = BinarySearch(InStart, InEnd, InFunction);

	if (Index == NO_INDEX)
	{
		return nullptr;
	}
	else
	{
		return &InStart[Index];
	}
}

template <typename TItemType, C_Invocable<bool, TItemType> TFunction>
static uint32 LowerBound(TItemType* InStart, TItemType* InEnd, const TFunction& InFunction)
{
	uint32 Count = InEnd - InStart;
	uint32 Start = 0;
	uint32 Remaining = Count;

	while (Remaining > 0)
	{
		uint32 Half = Remaining / 2;

		if (InFunction(InStart[Start + Half]))
		{
			Start += Half + 1;
			Remaining -= Half + 1;
		}
		else
		{
			Remaining = Half;
		}
	}

	if (Start == Count)
	{
		return NO_INDEX;
	}
	else
	{
		return Start;
	}
}

template <typename TItemType, C_Invocable<bool, TItemType> TFunction>
static uint32 UpperBound(TItemType* InStart, TItemType* InEnd, const TFunction& InFunction)
{
	uint32 Count = InEnd - InStart;
	uint32 Start = 0;
	uint32 Remaining = Count;

	while (Remaining > 0)
	{
		uint32 Half = Remaining / 2;

		if (InFunction(InStart[Start + Half]))
		{
			Remaining = Half;
		}
		else
		{
			Start += Half + 1;
			Remaining -= Half + 1;
		}
	}

	if (Start == Count)
	{
		return NO_INDEX;
	}
	else
	{
		return Start;
	}
}

template <C_Invocable<uint32, uint32> TFunction>
static uint32 BallotInt(uint32 InStart, uint32 InEnd, uint32 InSum, const TFunction& InFunction)
{
	if (InSum == 0)
	{
		return NO_INDEX;
	}

	uint32 ChanceRand = mm::ThreadRand::IntExc(InSum);
	uint32 ChanceCur = 0;

	for (uint32 i = InStart; i <= InEnd; ++i)
	{
		ChanceCur += InFunction(i);

		if (ChanceCur > ChanceRand)
		{
			return i;
		}
	}

	MM_UNREACHABLE();
}

template <C_Invocable<uint32, uint32> TFunction>
static uint32 BallotInt(uint32 InStart, uint32 InEnd, const TFunction& InFunction)
{
	uint32 ChanceSum = 0;

	for (uint32 i = InStart; i <= InEnd; ++i)
	{
		ChanceSum += InFunction(i);
	}

	return BallotInt(InStart, InEnd, ChanceSum, InFunction);
}

template <typename TItemType, uint32 TCount>
static uint32 BallotInt(const TItemType(&InChances)[TCount])
{
	return BallotInt(0, TCount - 1, [&InChances](uint32 InIndex)
	{
		return InChances[InIndex];
	});
}

template <typename TItemType, uint32 TCount>
static uint32 BallotInt(const TItemType(&InChances)[TCount], uint32 InSum)
{
	return BallotInt(0, TCount - 1, InSum, [&InChances](uint32 InIndex)
	{
		return InChances[InIndex];
	});
}

template <C_Invocable<float, uint32> TFunction>
static uint32 BallotFloat(uint32 InStart, uint32 InEnd, float InSum, const TFunction& InFunction)
{
	if (InSum == 0.0f)
	{
		return NO_INDEX;
	}

	float ChanceRand = mm::ThreadRand::Float(InSum);
	float ChanceCur = 0.0f;

	for (uint32 i = InStart; i <= InEnd; ++i)
	{
		ChanceCur += InFunction(i);

		if (ChanceCur > ChanceRand)
		{
			return i;
		}
	}

	MM_UNREACHABLE();
}

template <C_Invocable<float, uint32> TFunction>
static uint32 BallotFloat(uint32 InStart, uint32 InEnd, const TFunction& InFunction)
{
	float ChanceSum = 0.0f;

	for (uint32 i = InStart; i <= InEnd; ++i)
	{
		ChanceSum += InFunction(i);
	}

	return BallotFloat(InStart, InEnd, ChanceSum, InFunction);
}

template <typename TItemType, uint32 TCount>
static uint32 BallotFloat(const TItemType(&InChances)[TCount])
{
	return BallotFloat(0, TCount - 1, [&InChances](uint32 InIndex)
	{
		return InChances[InIndex];
	});
}

template <typename TItemType, uint32 TCount>
static TItemType Rand(const TItemType(&InValues)[TCount])
{
	if (TCount == 0)
	{
		return TItemType();
	}

	return InValues[mm::ThreadRand::IntExc(TCount)];
}

template <typename TItemType>
static TItemType Rand(const TItemType* InValues, uint32 InCount)
{
	if (InCount == 0)
	{
		return TItemType();
	}

	return InValues[mm::ThreadRand::IntExc(InCount)];
}

template <typename TItemType, uint32 TCount>
static TItemType* TryRand(TItemType(&InValues)[TCount])
{
	if (TCount == 0)
	{
		return nullptr;
	}

	return &InValues[mm::ThreadRand::IntExc(TCount)];
}

template <typename TItemType>
static TItemType* TryRand(TItemType* InValues, uint32 InCount)
{
	if (InCount == 0)
	{
		return nullptr;
	}

	return &InValues[mm::ThreadRand::IntExc(InCount)];
}

MM_NAMESPACE_END()

#define MM_COLLECTION_ITER_BOILERPLATE(first_elem, last_elem, end_elem) \
	using IteratorType = Iterator<false>; \
	using ConstIteratorType = Iterator<true>; \
	friend IteratorType; \
	friend ConstIteratorType; \
	MM_FORCEINLINE IteratorType Front() { return IteratorType(*this, first_elem); } \
	MM_FORCEINLINE IteratorType Back() { return IteratorType(*this, last_elem); } \
	MM_FORCEINLINE IteratorType End() { return IteratorType(*this, end_elem); } \
	MM_FORCEINLINE ConstIteratorType Front() const { return ConstIteratorType(*this, first_elem); } \
	MM_FORCEINLINE ConstIteratorType Back() const { return ConstIteratorType(*this, last_elem); } \
	MM_FORCEINLINE ConstIteratorType End() const { return ConstIteratorType(*this, end_elem); } \
	MM_FORCEINLINE IteratorType begin() { return Front(); } \
	MM_FORCEINLINE IteratorType end() { return End(); } \
	MM_FORCEINLINE IteratorType Iter() { return Front(); } \
	MM_FORCEINLINE ConstIteratorType begin() const { return Front(); } \
	MM_FORCEINLINE ConstIteratorType end() const { return End(); } \
	MM_FORCEINLINE ConstIteratorType ConstIter() const { return Front(); } \

#define MM_COLLECTION_FIND_BOILERPLATE() \
	template <C_Equatable<T_Dereference<IteratorType>> TType> IteratorType Find(const TType& InItem) { return mm::Algo::Find(Front(), End(), InItem); } \
	template <C_Equatable<T_Dereference<IteratorType>> TType> ConstIteratorType Find(const TType& InItem) const { return mm::Algo::Find(Front(), End(), InItem); } \
	template <C_Invocable<bool, T_Dereference<IteratorType>> TFunction> MM_FORCEINLINE IteratorType FindWhere(const TFunction& InFunction) { return mm::Algo::FindWhere(Front(), End(), InFunction); } \
	template <C_Invocable<bool, T_Dereference<IteratorType>> TFunction> MM_FORCEINLINE ConstIteratorType FindWhere(const TFunction& InFunction) const { return mm::Algo::FindWhere(Front(), End(), InFunction); } \
	template <C_Equatable<T_Dereference<IteratorType>> TType> T_Dereference<IteratorType>* TryFind(const TType& InItem) { return mm::Algo::TryFind(Front(), End(), InItem); } \
	template <C_Equatable<T_Dereference<IteratorType>> TType> T_Dereference<ConstIteratorType>* TryFind(const TType& InItem) const { return mm::Algo::TryFind(Front(), End(), InItem); } \
	template <C_Invocable<bool, T_Dereference<IteratorType>> TFunction> MM_FORCEINLINE T_Dereference<IteratorType>* TryFindWhere(const TFunction& InFunction) { return mm::Algo::TryFindWhere(Front(), End(), InFunction); } \
	template <C_Invocable<bool, T_Dereference<IteratorType>> TFunction> MM_FORCEINLINE T_Dereference<ConstIteratorType>* TryFindWhere(const TFunction& InFunction) const { return mm::Algo::TryFindWhere(Front(), End(), InFunction); } \
	template <C_Equatable<T_Dereference<IteratorType>> TType> bool Contains(const TType& InItem) const { return mm::Algo::Any(Front(), End(), InItem); } \
	template <C_Invocable<bool, T_Dereference<IteratorType>> TFunction> MM_FORCEINLINE bool ContainsWhere(const TFunction& InFunction) const { return mm::Algo::AnyWhere(Front(), End(), InFunction); } \
	template <C_Equatable<T_Dereference<IteratorType>> TType> uint32 Count(const TType& InItem) const { return mm::Algo::Count(Front(), End(), InItem); } \
	template <C_Invocable<bool, T_Dereference<IteratorType>> TFunction> MM_FORCEINLINE uint32 CountWhere(const TFunction& InFunction) const { return mm::Algo::CountWhere(Front(), End(), InFunction); } \

#define MM_COLLECTION_INDEXOF_BOILERPLATE() \
	MM_FORCEINLINE uint32 IndexOf(T_Dereference<IteratorType> InItem) const { return mm::Algo::IndexOf(Front(), End(), InItem); } \
	template <C_Invocable<bool, T_Dereference<IteratorType>> TFunction> MM_FORCEINLINE uint32 IndexOfWhere(const TFunction& InFunction) const { return mm::Algo::IndexOfWhere(Front(), End(), InFunction); } \

#define MM_COLLECTION_INSERT_BOILERPLATE() \
	template <C_Invocable<bool, T_Dereference<IteratorType>> TFunction, typename... TArgs> MM_FORCEINLINE T_Dereference<IteratorType>& InsertWhere(const TFunction& InFunction, TArgs&&... args) { return Insert(mm::Algo::FindWhere(Front(), End(), InFunction), mm::Forward<TArgs>(args)...); } \

#define MM_COLLECTION_REMOVE_BOILERPLATE() \
	MM_FORCEINLINE bool Remove(T_Dereference<IteratorType> InItem) { return mm::Algo::Remove(Front(), End(), InItem); } \
	template <C_Invocable<bool, T_Dereference<IteratorType>> TFunction> MM_FORCEINLINE bool RemoveWhere(const TFunction& InFunction) { return mm::Algo::RemoveWhere(Front(), End(), InFunction); } \
	MM_FORCEINLINE uint32 RemoveAll(T_Dereference<IteratorType> InItem) { return mm::Algo::RemoveAll(Iter(), InItem); } \
	template <C_Invocable<bool, T_Dereference<IteratorType>> TFunction> MM_FORCEINLINE uint32 RemoveAllWhere(const TFunction& InFunction) { return mm::Algo::RemoveAllWhere(Iter(), InFunction); } \

#define MM_COLLECTION_BINARYSEARCH_BOILERPLATE(first_elem, end_elem) \
	template <C_Invocable<int32, T_Dereference<IteratorType>> TFunction> MM_FORCEINLINE uint32 BinarySearch(const TFunction& InFunction) const { return mm::Algo::BinarySearch(first_elem, end_elem, InFunction); } \
	template <C_Invocable<int32, T_Dereference<IteratorType>> TFunction> MM_FORCEINLINE T_Dereference<IteratorType>* TryBinarySearch(const TFunction& InFunction) { return mm::Algo::TryBinarySearch(first_elem, end_elem, InFunction); } \
	template <C_Invocable<int32, T_Dereference<IteratorType>> TFunction> MM_FORCEINLINE T_Dereference<ConstIteratorType>* TryBinarySearch(const TFunction& InFunction) const { return mm::Algo::TryBinarySearch(first_elem, end_elem, InFunction); } \
	template <C_Invocable<bool, T_Dereference<IteratorType>> TFunction> MM_FORCEINLINE uint32 LowerBound(const TFunction& InFunction) const { return mm::Algo::LowerBound(first_elem, end_elem, InFunction); } \
	template <C_Invocable<bool, T_Dereference<IteratorType>> TFunction> MM_FORCEINLINE uint32 UpperBound(const TFunction& InFunction) const { return mm::Algo::UpperBound(first_elem, end_elem, InFunction); } \

#define MM_COLLECTION_SORT_BOILERPLATE(first_elem, last_elem) \
	MM_FORCEINLINE void Sort() { mm::Algo::Sort(first_elem, last_elem); } \
	template <C_Invocable<bool, T_Dereference<IteratorType>, T_Dereference<IteratorType>> TFunction> MM_FORCEINLINE void Sort(const TFunction& InFunction) { mm::Algo::Sort(first_elem, last_elem, InFunction); } \
	template <C_Invocable<bool, T_Dereference<IteratorType>, T_Dereference<IteratorType>> TFunction> MM_FORCEINLINE void StableSort(const TFunction& InFunction) { mm::Algo::StableSort(first_elem, last_elem, InFunction); } \

#define MM_COLLECTION_RAND_BOILERPLATE(data, count) \
	MM_FORCEINLINE T_Dereference<IteratorType> Rand() { return mm::Algo::Rand(data, count); } \
	MM_FORCEINLINE T_Dereference<IteratorType>* TryRand() { return mm::Algo::TryRand(data, count); } \
	MM_FORCEINLINE T_Dereference<ConstIteratorType>* TryRand() const { return mm::Algo::TryRand(data, count); } \

MM_NAMESPACE_END()
