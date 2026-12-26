#include "SpinLock.h"

#include "Atomic.h"
#include "Threading.h"

mm::SpinLock::SpinLock()
{
}

mm::SpinLock::~SpinLock()
{
}

void mm::SpinLock::Enter()
{
	while (true)
	{
		if (mm::AtomicCompareExchange(Value, 0, 1) == 0)
		{
			return;
		}

		while (Value != 0)
		{
			mm::Threading::Spin();
		}
	}
}

bool mm::SpinLock::TryEnter()
{
	return mm::AtomicExchange(Value, 1) == 0;
}

void mm::SpinLock::Leave()
{
	mm::AtomicExchange(Value, 0);
}

bool mm::SpinLock::IsLocked() const
{
	return Value != 0;
}
