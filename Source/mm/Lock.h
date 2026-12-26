#pragma once

#include "mm.h"

MM_NAMESPACE(mm)

class Lock : public mm::NoCopy
{
public:
	Lock();
	~Lock();
	void Enter();
	bool TryEnter();
	void Leave();
	bool IsEnter() const;

protected:
	uint8 CriticalSection[40];
};

class ConditionLock : public mm::Lock
{
public:
	ConditionLock();
	~ConditionLock();
	bool Sleep();
	bool Sleep(float InTimeoutSec);
	void Wake();
	void WakeAll();

private:
	uint8 ConditionVariable[8];
};

class ScopedLock : public mm::NoCopy
{
public:
	MM_FORCEINLINE explicit ScopedLock(mm::Lock& InLock)
		: Lock(InLock)
	{
		Lock.Enter();
	}

	MM_FORCEINLINE ~ScopedLock()
	{
		Lock.Leave();
	}

private:
	mm::Lock& Lock;
};

#define MM_SCOPED_LOCK(section) mm::ScopedLock MM_CONCAT(_ScopedLock_, __COUNTER__)(section)

MM_NAMESPACE_END()
