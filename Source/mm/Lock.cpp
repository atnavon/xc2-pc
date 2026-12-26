#include "Lock.h"

#include "PlatformWindows.h"

mm::Lock::Lock()
{
	static_assert(sizeof(CriticalSection) == sizeof(::CRITICAL_SECTION));

	MM_ASSERT(::InitializeCriticalSectionAndSpinCount(mm::PtrCast<::CRITICAL_SECTION>(CriticalSection), 1));
}

mm::Lock::~Lock()
{
	::DeleteCriticalSection(mm::PtrCast<::CRITICAL_SECTION>(CriticalSection));
}

void mm::Lock::Enter()
{
	::EnterCriticalSection(mm::PtrCast<::CRITICAL_SECTION>(CriticalSection));
}

bool mm::Lock::TryEnter()
{
	return ::TryEnterCriticalSection(mm::PtrCast<::CRITICAL_SECTION>(CriticalSection));
}

void mm::Lock::Leave()
{
	::LeaveCriticalSection(mm::PtrCast<::CRITICAL_SECTION>(CriticalSection));
}

bool mm::Lock::IsEnter() const
{
	return mm::PtrCast<::CRITICAL_SECTION>(CriticalSection)->RecursionCount > 0 and mm::PtrCast<::CRITICAL_SECTION>(CriticalSection)->OwningThread == (::HANDLE)(uint64)::GetCurrentThreadId();
}

mm::ConditionLock::ConditionLock()
{
	static_assert(sizeof(ConditionVariable) == sizeof(::CONDITION_VARIABLE));

	::InitializeConditionVariable(mm::PtrCast<::CONDITION_VARIABLE>(ConditionVariable));
}

mm::ConditionLock::~ConditionLock()
{
}

bool mm::ConditionLock::Sleep()
{
	return ::SleepConditionVariableCS(mm::PtrCast<::CONDITION_VARIABLE>(ConditionVariable), mm::PtrCast<::CRITICAL_SECTION>(CriticalSection), INFINITE);
}

bool mm::ConditionLock::Sleep(float InTimeoutSec)
{
	return ::SleepConditionVariableCS(mm::PtrCast<::CONDITION_VARIABLE>(ConditionVariable), mm::PtrCast<::CRITICAL_SECTION>(CriticalSection), mm::Math::Round(InTimeoutSec * 1000));
}

void mm::ConditionLock::Wake()
{
	::WakeConditionVariable(mm::PtrCast<::CONDITION_VARIABLE>(ConditionVariable));
}

void mm::ConditionLock::WakeAll()
{
	::WakeAllConditionVariable(mm::PtrCast<::CONDITION_VARIABLE>(ConditionVariable));
}
