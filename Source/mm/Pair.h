#pragma once

#include "mm.h"

MM_NAMESPACE(mm)

MM_FORWARD_TEMPLATE template <typename TKeyType, typename TValueType>
struct Pair
{
	TKeyType Key;
	TValueType Value;

	Pair()
	{
	}

	Pair(const TKeyType& InKey, const TValueType& InValue)
		: Key(InKey)
		, Value(InValue)
	{
	}

	MM_FORCEINLINE bool operator ==(const Pair& InOther) const
	{
		return Key == InOther.Key and Value == InOther.Value;
	}
};

MM_NAMESPACE_END()
