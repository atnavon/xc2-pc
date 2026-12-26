#pragma once

#include "mm.h"

MM_NAMESPACE(mm)
MM_NAMESPACE(Flag)

template <C_IntegerOrEnum TFlagsType, C_IntegerOrEnum TFlagType>
MM_FORCEINLINE void Set(TFlagsType& InFlags, TFlagType InFlag, bool bValue)
{
	if (bValue)
	{
		InFlags |= TFlagsType(InFlag);
	}
	else
	{
		InFlags &= ~TFlagsType(InFlag);
	}
}

template <C_IntegerOrEnum TFlagsType, C_IntegerOrEnum TFlagType>
MM_FORCEINLINE bool Toggle(TFlagsType& InFlags, TFlagType InFlag)
{
	InFlags ^= TFlagsType(InFlag);

	return InFlags & TFlagsType(InFlag);
}

template <C_IntegerOrEnum TFlagsType, C_IntegerOrEnum TFlagType>
MM_FORCEINLINE void Set(TFlagsType& InFlags, TFlagType InFlag)
{
	Set(InFlags, InFlag, true);
}

template <C_IntegerOrEnum TFlagsType, C_IntegerOrEnum TFlagType>
MM_FORCEINLINE void Clear(TFlagsType& InFlags, TFlagType InFlag)
{
	Set(InFlags, InFlag, false);
}

template <C_IntegerOrEnum TFlagsType, C_IntegerOrEnum TFlagType>
MM_NODISCARD MM_FORCEINLINE bool Test(TFlagsType InFlags, TFlagType InFlag)
{
	TFlagsType Flag = TFlagsType(InFlag);

	return InFlags & Flag;
}

template <C_IntegerOrEnum TFlagsType, C_IntegerOrEnum TFlagType>
MM_NODISCARD MM_FORCEINLINE bool TestAll(TFlagsType InFlags, TFlagType InFlag)
{
	TFlagsType Flag = TFlagsType(InFlag);

	return (InFlags & Flag) == Flag;
}

template <C_IntegerOrEnum TFlagsType, C_IntegerOrEnum TFlagType>
MM_NODISCARD MM_FORCEINLINE T_Integral<TFlagsType> ExtractValue(TFlagsType InFlags, TFlagType InMask)
{
	return (InFlags & InMask) >> std::countr_zero<T_Integral<TFlagType>>(InMask);
}

MM_NAMESPACE_END()
MM_NAMESPACE_END()
