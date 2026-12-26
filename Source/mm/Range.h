#pragma once

#include "mm.h"

MM_NAMESPACE(mm)

MM_FORWARD_TEMPLATE template <typename TType>
class Range
{
	class Iterator
	{
	public:
		using ItemType = TType;

		explicit Iterator(TType InValue, TType InEndValue)
			: Value(InValue)
			, EndValue(InEndValue)
		{
		}

		MM_FORCEINLINE bool operator !=(const Iterator& InOther) const
		{
			return Value != InOther.Value;
		}

		MM_FORCEINLINE void operator ++()
		{
			Value++;
		}

		MM_FORCEINLINE ItemType operator *()
		{
			return Value;
		}

		MM_FORCEINLINE explicit operator bool() const
		{
			return Value < EndValue;
		}

	private:
		TType Value;
		TType EndValue;
	};

public:
	explicit Range(TType InEndValue)
		: StartValue((TType)0)
		, EndValue(InEndValue)
	{
	}

	explicit Range(TType InStartValue, TType InEndValue)
		: StartValue(InStartValue)
		, EndValue(InEndValue)
	{
	}

	Iterator begin()
	{
		return Iterator(StartValue, EndValue);
	}

	Iterator end()
	{
		return Iterator(EndValue, EndValue);
	}

private:
	TType StartValue;
	TType EndValue;
};

MM_NAMESPACE_END()
