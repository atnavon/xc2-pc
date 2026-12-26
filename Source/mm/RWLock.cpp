#include "RWLock.h"

#include "PlatformWindows.h"

mm::RWLock::RWLock()
{
	static_assert(sizeof(SRWLock) == sizeof(::SRWLOCK));

	::InitializeSRWLock(mm::PtrCast<::SRWLOCK>(SRWLock));
}

mm::RWLock::~RWLock()
{
}

void mm::RWLock::EnterRead()
{
	::AcquireSRWLockShared(mm::PtrCast<::SRWLOCK>(SRWLock));
}

void mm::RWLock::LeaveRead()
{
	::ReleaseSRWLockShared(mm::PtrCast<::SRWLOCK>(SRWLock));
}

void mm::RWLock::EnterWrite()
{
	::AcquireSRWLockExclusive(mm::PtrCast<::SRWLOCK>(SRWLock));
}

void mm::RWLock::LeaveWrite()
{
	::ReleaseSRWLockExclusive(mm::PtrCast<::SRWLOCK>(SRWLock));
}
