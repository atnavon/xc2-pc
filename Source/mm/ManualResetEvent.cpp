#include "ManualResetEvent.h"

#include "Atomic.h"
#include "PlatformWindows.h"

mm::ManualResetEvent::ManualResetEvent(bool bInInitiallySignaled)
{
	bSignaled = bInInitiallySignaled;
}

mm::ManualResetEvent::~ManualResetEvent()
{
}

void mm::ManualResetEvent::SetSignaled(bool bInSignal)
{
	if (bInSignal)
	{
		if (not mm::AtomicCompareExchange(bSignaled, false, true))
		{
			::WakeByAddressAll(&bSignaled);
		}
	}
	else
	{
		mm::AtomicExchange(bSignaled, false);
	}
}

void mm::ManualResetEvent::WaitSignal() const
{
	bool bWaiting = false;

	while (not mm::AtomicLoad(bSignaled))
	{
		::WaitOnAddress(&bSignaled, &bWaiting, sizeof(bWaiting), INFINITE);
	}
}

bool mm::ManualResetEvent::WaitSignal(float InTimeoutSec) const
{
	uint64 LastTime = mm::Time::GetNowTicks();
	uint32 Timeout = mm::Math::Round(InTimeoutSec * 1000);
	bool bWaiting = false;

	while (not mm::AtomicLoad(bSignaled))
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
