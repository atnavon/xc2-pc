#pragma once

#include "gf.h"

MM_NAMESPACE(gf)

struct GfRealTime
{
	union
	{
		struct
		{
			uint64 Tag : 6;
			uint64 Millisecond : 10;
			uint64 Second : 6;
			uint64 Minute : 6;
			uint64 Hour : 5;
			uint64 Day : 5;
			uint64 DayOfYear : 9;
			uint64 Month : 4;
			uint64 Year : 13;
		};
		uint64 Value = 0;
	};
};

struct GfGameTime
{
	union
	{
		struct
		{
			uint32 Second : 6;
			uint32 Minute : 6;
			uint32 Hour : 5;
			uint32 Day : 15;
		};
		uint32 Value = 0;
	};
};

struct GfElapsedTime
{
	union
	{
		struct
		{
			uint32 Second : 6;
			uint32 Minute : 6;
			uint32 Hour : 20;
		};
		uint32 Value = 0;
	};
};

MM_NAMESPACE_END()
