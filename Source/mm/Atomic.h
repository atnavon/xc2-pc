#pragma once

#include "mm.h"

MM_NAMESPACE(mm)

template <C_Scalar TType>
MM_FORCEINLINE T_NoVolatile<TType> AtomicLoad(volatile TType& InValue)
{
	if constexpr (sizeof(TType) == 1)
	{
		return mm::BitCast<T_NoVolatile<TType>>(_InterlockedCompareExchange8((char*)&InValue, 0, 0));
	}
	else if constexpr (sizeof(TType) == 2)
	{
		return mm::BitCast<T_NoVolatile<TType>>(_InterlockedCompareExchange16((short*)&InValue, 0, 0));
	}
	else if constexpr (sizeof(TType) == 4)
	{
		return mm::BitCast<T_NoVolatile<TType>>(_InterlockedCompareExchange((long*)&InValue, 0, 0));
	}
	else if constexpr (sizeof(TType) == 8)
	{
		return mm::BitCast<T_NoVolatile<TType>>(_InterlockedCompareExchange64((long long*)&InValue, 0, 0));
	}
	else
	{
		static_assert(false);
	}
}

template <C_Scalar TType, C_Scalar TStore>
MM_FORCEINLINE T_NoVolatile<TType> AtomicExchange(volatile TType& InValue, TStore InExchange)
{
	if constexpr (sizeof(TType) == 1)
	{
		return mm::BitCast<T_NoVolatile<TType>>(_InterlockedExchange8((char*)&InValue, InExchange));
	}
	else if constexpr (sizeof(TType) == 2)
	{
		return mm::BitCast<T_NoVolatile<TType>>(_InterlockedExchange16((short*)&InValue, InExchange));
	}
	else if constexpr (sizeof(TType) == 4)
	{
		return mm::BitCast<T_NoVolatile<TType>>(_InterlockedExchange((long*)&InValue, InExchange));
	}
	else if constexpr (sizeof(TType) == 8)
	{
		return mm::BitCast<T_NoVolatile<TType>>(_InterlockedExchange64((long long*)&InValue, InExchange));
	}
	else
	{
		static_assert(false);
	}
}

template <C_Scalar TType, C_Scalar TExchange>
MM_FORCEINLINE T_NoVolatile<TType> AtomicCompareExchange(TType& InValue, TExchange InCompare, TExchange InExchange)
{
	if constexpr (sizeof(TType) == 1)
	{
		return mm::BitCast<T_NoVolatile<TType>>(_InterlockedCompareExchange8((char*)&InValue, InExchange, InCompare));
	}
	else if constexpr (sizeof(TType) == 2)
	{
		return mm::BitCast<T_NoVolatile<TType>>(_InterlockedCompareExchange16((short*)&InValue, InExchange, InCompare));
	}
	else if constexpr (sizeof(TType) == 4)
	{
		return mm::BitCast<T_NoVolatile<TType>>(_InterlockedCompareExchange((long*)&InValue, InExchange, InCompare));
	}
	else if constexpr (sizeof(TType) == 8)
	{
		return mm::BitCast<T_NoVolatile<TType>>(_InterlockedCompareExchange64((long long*)&InValue, InExchange, InCompare));
	}
	else
	{
		static_assert(false);
	}
}

template <C_Scalar TType, C_Scalar TOr>
MM_FORCEINLINE T_NoVolatile<TType> AtomicOr(TType& InValue, TOr InOr)
{
	if constexpr (sizeof(TType) == 1)
	{
		return mm::BitCast<T_NoVolatile<TType>>(_InterlockedOr8((char*)&InValue, InOr));
	}
	else if constexpr (sizeof(TType) == 2)
	{
		return mm::BitCast<T_NoVolatile<TType>>(_InterlockedOr16((short*)&InValue, InOr));
	}
	else if constexpr (sizeof(TType) == 4)
	{
		return mm::BitCast<T_NoVolatile<TType>>(_InterlockedOr((long*)&InValue, InOr));
	}
	else if constexpr (sizeof(TType) == 8)
	{
		return mm::BitCast<T_NoVolatile<TType>>(_InterlockedOr64((long long*)&InValue, InOr));
	}
	else
	{
		static_assert(false);
	}
}

template <C_Scalar TType, C_Scalar TAnd>
MM_FORCEINLINE T_NoVolatile<TType> AtomicAnd(TType& InValue, TAnd InAnd)
{
	if constexpr (sizeof(TType) == 1)
	{
		return mm::BitCast<T_NoVolatile<TType>>(_InterlockedAnd8((char*)&InValue, InAnd));
	}
	else if constexpr (sizeof(TType) == 2)
	{
		return mm::BitCast<T_NoVolatile<TType>>(_InterlockedAnd16((short*)&InValue, InAnd));
	}
	else if constexpr (sizeof(TType) == 4)
	{
		return mm::BitCast<T_NoVolatile<TType>>(_InterlockedAnd((long*)&InValue, InAnd));
	}
	else if constexpr (sizeof(TType) == 8)
	{
		return mm::BitCast<T_NoVolatile<TType>>(_InterlockedAnd64((long long*)&InValue, InAnd));
	}
	else
	{
		static_assert(false);
	}
}

template <C_Scalar TType, C_Scalar TAnd>
MM_FORCEINLINE T_NoVolatile<TType> AtomicXor(TType& InValue, TAnd InAnd)
{
	if constexpr (sizeof(TType) == 1)
	{
		return mm::BitCast<T_NoVolatile<TType>>(_InterlockedXor8((char*)&InValue, InAnd));
	}
	else if constexpr (sizeof(TType) == 2)
	{
		return mm::BitCast<T_NoVolatile<TType>>(_InterlockedXor16((short*)&InValue, InAnd));
	}
	else if constexpr (sizeof(TType) == 4)
	{
		return mm::BitCast<T_NoVolatile<TType>>(_InterlockedXor((long*)&InValue, InAnd));
	}
	else if constexpr (sizeof(TType) == 8)
	{
		return mm::BitCast<T_NoVolatile<TType>>(_InterlockedXor64((long long*)&InValue, InAnd));
	}
	else
	{
		static_assert(false);
	}
}

template <C_Scalar TType, C_Scalar TAdd>
MM_FORCEINLINE T_NoVolatile<TType> AtomicAdd(TType& InValue, TAdd InAdd)
{
	if constexpr (sizeof(TType) == 1)
	{
		return mm::BitCast<T_NoVolatile<TType>>(_InterlockedExchangeAdd8((char*)&InValue, InAdd));
	}
	else if constexpr (sizeof(TType) == 2)
	{
		return mm::BitCast<T_NoVolatile<TType>>(_InterlockedExchangeAdd16((short*)&InValue, InAdd));
	}
	else if constexpr (sizeof(TType) == 4)
	{
		return mm::BitCast<T_NoVolatile<TType>>(_InterlockedExchangeAdd((long*)&InValue, InAdd));
	}
	else if constexpr (sizeof(TType) == 8)
	{
		return mm::BitCast<T_NoVolatile<TType>>(_InterlockedExchangeAdd64((long long*)&InValue, InAdd));
	}
	else
	{
		static_assert(false);
	}
}

template <C_Scalar TType>
class Atomic : public mm::NoCopy
{
public:
	Atomic()
	{
	}

	Atomic(TType InValue)
		: Value(InValue)
	{
	}

	MM_FORCEINLINE TType Exchange(TType InValue)
	{
		return mm::AtomicExchange(Value, InValue);
	}

	MM_FORCEINLINE TType CompareExchange(TType InCompare, TType InExchange)
	{
		return mm::AtomicCompareExchange(Value, InCompare, InExchange);
	}

	MM_FORCEINLINE TType Or(TType InValue)
	{
		return mm::AtomicOr(Value, InValue) | InValue;
	}

	MM_FORCEINLINE TType And(TType InValue)
	{
		return mm::AtomicAnd(Value, InValue) & InValue;
	}

	MM_FORCEINLINE TType Xor(TType InValue)
	{
		return mm::AtomicXor(Value, InValue) ^ InValue;
	}

	MM_FORCEINLINE TType Increment()
	{
		return mm::AtomicAdd(Value, 1) + 1;
	}

	MM_FORCEINLINE TType Decrement()
	{
		return mm::AtomicAdd(Value, -1) - 1;
	}

	MM_FORCEINLINE void operator =(TType InValue)
	{
		mm::AtomicExchange(Value, InValue);
	}

	MM_FORCEINLINE operator TType() const
	{
		return mm::AtomicLoad(Value);
	}

private:
	mutable TType Value = {};
};

MM_NAMESPACE_END()
