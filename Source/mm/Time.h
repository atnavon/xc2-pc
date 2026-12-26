#pragma once

#include "mm.h"

MM_NAMESPACE(mm)

struct DateTime
{
	union
	{
		struct
		{
			uint64 Millisecond : 14;
			uint64 Second : 6;
			uint64 Minute : 6;
			uint64 Hour : 6;
			uint64 Day : 5;
			uint64 DayOfYear : 9;
			uint64 Month : 4;
			uint64 Year : 14;
		};
		uint64 Value = 0;
	};
};

MM_NAMESPACE(Time)

void Initialize();
uint64 GetNowTicks();
double GetNowSec();
uint64 GetElapsedTicks(uint64 InStartClock);
double GetElapsedSec(uint64 InStartClock);
double GetElapsedMsec(uint64 InStartClock);
double TicksToSec(uint64 InClock);
double TicksToMsec(uint64 InClock);
mm::DateTime GetNowDateTime();

MM_NAMESPACE_END()
MM_NAMESPACE_END()
