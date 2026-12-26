#pragma once

#include "ml.h"

MM_NAMESPACE(ml)

class Timer
{
public:
	void Start();
	void Reset();
	uint64 GetElapsedTicks() const;
	float GetElapsedSec() const;
	float GetElapsedMsec() const;

private:
	uint64 StartClock = 0;
};

MM_NAMESPACE_END()
