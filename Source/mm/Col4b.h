#pragma once

#include "mm.h"

#include "Col4.h"

MM_NAMESPACE(mm)

struct Col4b
{
	union
	{
		struct
		{
			uint8 R;
			uint8 G;
			uint8 B;
			uint8 A;
		};
		uint32 RGBA;
	};

	MM_FORCEINLINE Col4b()
	{
	}

	MM_FORCEINLINE Col4b(uint32 InValue)
		: RGBA(InValue)
	{
	}

	MM_FORCEINLINE explicit Col4b(const mm::Col4& InColor)
		: R((uint8)(InColor.R * 255.0f))
		, G((uint8)(InColor.G * 255.0f))
		, B((uint8)(InColor.B * 255.0f))
		, A((uint8)(InColor.A * 255.0f))
	{
	}

	MM_FORCEINLINE explicit operator mm::Col4() const
	{
		return mm::Col4(R / 255.0f, G / 255.0f, B / 255.0f, A / 255.0f);
	}
};

MM_NAMESPACE_END()
