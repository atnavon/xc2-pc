#include "AutoResetEvent.h"

#include "Atomic.h"
#include "PlatformWindows.h"

mm::AutoResetEvent::AutoResetEvent(bool bInInitiallySignaled)
{
	bSignaled = bInInitiallySignaled;
}

mm::AutoResetEvent::~AutoResetEvent()
{
}

void mm::AutoResetEvent::SetSignaled(bool bInSignal)
{
	if (bInSignal)
	{
		if (not mm::AtomicCompareExchange(bSignaled, false, true))
		{
			::WakeByAddressSingle(&bSignaled);
		}
	}
	else
	{
		mm::AtomicExchange(bSignaled, false);
	}
}

void mm::AutoResetEvent::WaitSignal() const
{
	bool bWaiting = false;

	while (not mm::AtomicCompareExchange(bSignaled, true, false))
	{
		::WaitOnAddress(&bSignaled, &bWaiting, sizeof(bWaiting), INFINITE);
	}
}

bool mm::AutoResetEvent::WaitSignal(float InTimeoutSec) const
{
	uint64 LastTime = mm::Time::GetNowTicks();
	uint32 Timeout = mm::Math::Round(InTimeoutSec * 1000);
	bool bWaiting = false;

	while (not mm::AtomicCompareExchange(bSignaled, true, false))
	{
		if (not ::WaitOnAddress(&bSignaled, &bWaiting, sizeof(bWaiting), Timeout))
		{
			if (::GetLastError() == ERROR_TIMEOUT)
			{
				return false;
			}

			uint64 Time = mm::Time::GetNowTicks();
			uint64 Elapsed = mm::Time::TicksToMsec(Time - LastTime);

			if (Elapsed >= Timeout)
			{
				return false;
			}

			Timeout -= Elapsed;
			LastTime = Time;
		}
	}

	return true;
}
