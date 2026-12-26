#pragma once

#include "mm.h"

MM_NAMESPACE(mm)

class RWLock : public mm::NoCopy
{
public:
	RWLock();
	~RWLock();
	void EnterRead();
	void LeaveRead();
	void EnterWrite();
	void LeaveWrite();

private:
	uint8 SRWLock[8];
};

template <bool TRead>
class ScopedRWLock : public mm::NoCopy
{
public:
	MM_FORCEINLINE explicit ScopedRWLock(mm::RWLock& InLock)
		: Lock(InLock)
	{
		if (TRead)
		{
			Lock.EnterRead();
		}
		else
		{
			Lock.EnterWrite();
		}
	}

	MM_FORCEINLINE ~ScopedRWLock()
	{
		if (TRead)
		{
			Lock.LeaveRead();
		}
		else
		{
			Lock.LeaveWrite();
		}
	}

private:
	mm::RWLock& Lock;
};

#define MM_SCOPED_READ_LOCK(lock) mm::ScopedRWLock<true> MM_CONCAT(_ScopedReadLock_, __COUNTER__)(lock)
#define MM_SCOPED_WRITE_LOCK(lock) mm::ScopedRWLock<false> MM_CONCAT(_ScopedWriteLock_, __COUNTER__)(lock)

MM_NAMESPACE_END()
