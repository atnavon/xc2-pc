#include "Semaphore.h"

#include "Atomic.h"
#include "PlatformWindows.h"

mm::Semaphore::Semaphore()
{
}

mm::Semaphore::~Semaphore()
{
}

void mm::Semaphore::Wait()
{
	uint32 WaitCount;

	do
	{
		WaitCount = Count;

		while (WaitCount == 0)
		{
			::WaitOnAddress(&Count, &WaitCount, sizeof(WaitCount), INFINITE);

			WaitCount = Count;
		}
	}
	while (mm::AtomicCompareExchange(Count, WaitCount, WaitCount - 1) != WaitCount);
}

bool mm::Semaphore::Wait(float InTimeoutSec)
{
	uint64 LastTime = mm::Time::GetNowTicks();
	uint32 Timeout = mm::Math::Round(InTimeoutSec * 1000);
	uint32 WaitCount;

	do
	{
		WaitCount = Count;

		while (WaitCount == 0)
		{
			if (not ::WaitOnAddress(&Count, &WaitCount, sizeof(WaitCount), Timeout))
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

			WaitCount = Count;
		}
	}
	while (mm::AtomicCompareExchange(Count, WaitCount, WaitCount - 1) != WaitCount);

	return true;
}

void mm::Semaphore::Notify(uint32 InCount)
{
	mm::AtomicAdd(Count, InCount);

	if (InCount == 1)
	{
		::WakeByAddressSingle(&Count);
	}
	else
	{
		::WakeByAddressAll(&Count);
	}
}
