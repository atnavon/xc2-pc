#include "Time.h"

#include "PlatformWindows.h"

#include <ctime>

static double PerfFrequency;

void mm::Time::Initialize()
{
	::LARGE_INTEGER PerfFreq;

	::QueryPerformanceFrequency(&PerfFreq);

	PerfFrequency = double(PerfFreq.QuadPart);
}

uint64 mm::Time::GetNowTicks()
{
	::LARGE_INTEGER PerfCount;

	::QueryPerformanceCounter(&PerfCount);

	return PerfCount.QuadPart;
}

double mm::Time::GetNowSec()
{
	return TicksToSec(GetNowTicks());
}

uint64 mm::Time::GetElapsedTicks(uint64 InStartClock)
{
	::LARGE_INTEGER PerfCount;

	::QueryPerformanceCounter(&PerfCount);

	return PerfCount.QuadPart - InStartClock;
}

double mm::Time::GetElapsedSec(uint64 InStartClock)
{
	::LARGE_INTEGER PerfCount;

	::QueryPerformanceCounter(&PerfCount);

	return TicksToSec(PerfCount.QuadPart - InStartClock);
}

double mm::Time::GetElapsedMsec(uint64 InStartClock)
{
	::LARGE_INTEGER PerfCount;

	::QueryPerformanceCounter(&PerfCount);

	return TicksToMsec(PerfCount.QuadPart - InStartClock);
}

double mm::Time::TicksToSec(uint64 InClock)
{
	return double(InClock) / PerfFrequency;
}

double mm::Time::TicksToMsec(uint64 InClock)
{
	return double(InClock) * 1000 / PerfFrequency;
}

mm::DateTime mm::Time::GetNowDateTime()
{
	__time64_t Time;
	tm CalendarTime;

	_time64(&Time);
	_localtime64_s(&CalendarTime, &Time);

	mm::DateTime DateTime;

	DateTime.Year = CalendarTime.tm_year + 1900;
	DateTime.Month = CalendarTime.tm_mon + 1;
	DateTime.Day = CalendarTime.tm_mday;
	DateTime.DayOfYear = CalendarTime.tm_yday;
	DateTime.Hour = CalendarTime.tm_hour;
	DateTime.Minute = CalendarTime.tm_min;
	DateTime.Second = CalendarTime.tm_sec;
	DateTime.Millisecond = mm::Math::Trunc(mm::Math::Fmod(GetNowSec(), 1.0f) * 1000.0f);

	return DateTime;
}
