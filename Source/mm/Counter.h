#pragma once

#include "mm.h"

MM_NAMESPACE(mm)

template <typename TType>
class Counter : public mm::NoCopy
{
public:
	Counter()
	{
	}

	void Initialize(TType InMin, TType InMax)
	{
		Value = InMin;
		Min = InMin;
		Max = InMax;
	}

	void Reset()
	{
		Value = Min;
	}

	TType Next()
	{
		TType NextValue = Value;

		Value++;

		if (Value < Min or Value > Max)
		{
			Value = Min;
		}

		return NextValue;
	}

	TType GetMin() const
	{
		return Min;
	}

	TType GetMax() const
	{
		return Max;
	}

private:
	TType Value = 1;
	TType Min = 1;
	TType Max = V_Max<TType>;
};

template <typename TType, TType TMin, TType TMax>
class FixedCounter : public mm::NoCopy
{
public:
	void Reset()
	{
		Value = TMin;
	}

	TType Next()
	{
		TType NextValue = Value;

		Value++;

		if (Value < TMin or Value > TMax)
		{
			Value = TMin;
		}

		return NextValue;
	}

	TType GetMin() const
	{
		return TMin;
	}

	TType GetMax() const
	{
		return TMax;
	}

private:
	TType Value = TMin;
};

MM_NAMESPACE_END()
