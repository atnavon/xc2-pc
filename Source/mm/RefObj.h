#pragma once

#include "mm.h"

#include "Atomic.h"

MM_NAMESPACE(mm)

class RefObj : public mm::NoCopy
{
public:
	explicit RefObj(mm::MemHandle InMemHandle)
		: MemHandle(InMemHandle)
	{
	}

	virtual ~RefObj()
	{
		MM_ASSERT(RefCount == 0);
	}

	MM_FORCEINLINE uint32 AddRef() const
	{
#if MM_DEBUG
		if (TrackId)
		{
			mm::Log::Warning("RefObj", "ADDREF %d (%d)", TrackId, GetRefCount());
			mm::CallStackDump();
		}
#endif

		return RefCount.Increment();
	}

	MM_FORCEINLINE uint32 Release() const
	{
		MM_ASSERT(RefCount > 0);

#if MM_DEBUG
		if (TrackId)
		{
			mm::Log::Warning("RefObj", "RELEASE %d (%d)", TrackId, GetRefCount());
			mm::CallStackDump();
		}
#endif

		uint32 NewRefCount = RefCount.Decrement();

		if (not NewRefCount)
		{
			MM_ASSERT(MemHandle);

			mm::Delete(MemHandle, this);
		}

		return NewRefCount;
	}

	MM_FORCEINLINE uint32 GetRefCount() const
	{
		return RefCount;
	}

#if MM_DEBUG
	MM_FORCEINLINE void SetTrackId(uint32 InId)
	{
		TrackId = InId;
	}
#endif

private:
	mutable mm::Atomic<uint32> RefCount = 1;
#if MM_DEBUG
	uint32 TrackId = 0;
#endif
	mm::MemHandle MemHandle;
};

MM_NAMESPACE_END()
