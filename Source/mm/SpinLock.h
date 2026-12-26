#pragma once

#include "mm.h"

MM_NAMESPACE(mm)

class SpinLock : public mm::NoCopy
{
public:
	SpinLock();
	~SpinLock();
	void Enter();
	bool TryEnter();
	void Leave();
	bool IsLocked() const;

private:
	volatile char Value = 0;
};

class ScopedSpinLock : public mm::NoCopy
{
public:
	MM_FORCEINLINE explicit ScopedSpinLock(mm::SpinLock& InLock)
		: Lock(InLock)
	{
		Lock.Enter();
	}

	MM_FORCEINLINE ~ScopedSpinLock()
	{
		Lock.Leave();
	}

private:
	mm::SpinLock& Lock;
};

#define MM_SCOPED_SPINLOCK(lock) mm::ScopedSpinLock MM_CONCAT(_ScopedSpinLock_, __COUNTER__)(lock)

MM_NAMESPACE_END()
