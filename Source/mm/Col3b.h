#pragma once

#include "mm.h"

#include "Col4.h"

MM_NAMESPACE(mm)

struct Col3b
{
	union
	{
		struct
		{
			uint8 R;
			uint8 G;
			uint8 B;
		};
	};

	MM_FORCEINLINE Col3b()
	{
	}

	MM_FORCEINLINE Col3b(uint8 InR, uint8 InG, uint8 InB)
		: R(InR)
		, G(InG)
		, B(InB)
	{
	}

	MM_FORCEINLINE explicit Col3b(const mm::Col3& InColor)
		: R((uint8)(InColor.R * 255.0f))
		, G((uint8)(InColor.G * 255.0f))
		, B((uint8)(InColor.B * 255.0f))
	{
	}

	MM_NODISCARD MM_FORCEINLINE explicit operator mm::Col3() const
	{
		return mm::Col3(R / 255.0f, G / 255.0f, B / 255.0f);
	}
};

MM_NAMESPACE_END()
