#include "BinaryRefObj.h"

mm::BinaryRefObj::BinaryRefObj()
{
	MM_ASSERT(RefCount == 0);
}

mm::BinaryRefObj::BinaryRefObj(mm::MemHandle InMemHandle)
{
	MemHandle = InMemHandle;
	Type = UINT16_MAX;
	RefCount = 0;
}

mm::BinaryRefObj::~BinaryRefObj()
{
	MM_ASSERT(Type == UINT16_MAX or RefCount == 0);
}

void mm::BinaryRefObj::AddRef() const
{
	if (not Type)
	{
		return;
	}

#if MM_DEBUG
	if (Type != UINT16_MAX)
	{
		mm::Log::Warning("RefObj", "ADDREF %d (%d)", Type - 1, RefCount);
		mm::CallStackDump();
	}
#endif

	RefCount++;
}

void mm::BinaryRefObj::Release() const
{
	if (not Type)
	{
		return;
	}

#if MM_DEBUG
	if (Type != UINT16_MAX)
	{
		mm::Log::Warning("RefObj", "RELEASE %d (%d)", Type - 1, RefCount);
		mm::CallStackDump();
	}
#endif

	--RefCount;

	if (RefCount <= 0)
	{
		MM_ASSERT(MemHandle);

		mm::Delete(MemHandle, this);
	}
}

int16 mm::BinaryRefObj::GetRefCount() const
{
	return RefCount;
}

void mm::BinaryRefObj::SetTrackId(uint32 InId)
{
#if MM_DEBUG
	if (InId)
	{
		Type = InId + 1;
	}
	else
	{
		Type = UINT16_MAX;
	}
#endif
}
