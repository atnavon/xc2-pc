#include "Timer.h"

void ml::Timer::Start()
{
	StartClock = mm::Time::GetNowTicks();
}

void ml::Timer::Reset()
{
	StartClock = mm::Time::GetNowTicks();
}

uint64 ml::Timer::GetElapsedTicks() const
{
	return mm::Time::GetElapsedTicks(StartClock);
}

float ml::Timer::GetElapsedSec() const
{
	return mm::Time::GetElapsedSec(StartClock);
}

float ml::Timer::GetElapsedMsec() const
{
	return mm::Time::GetElapsedMsec(StartClock);
}
