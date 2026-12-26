#include "ColiObjUserData.h"

fw::ColiObjUserData::ColiObjUserData()
{
}

fw::ColiObjUserData::~ColiObjUserData()
{
}

void fw::ColiObjUserData::SetHandle(uint32 InHandle)
{
	Handle = InHandle;
}

uint32 fw::ColiObjUserData::GetHandle() const
{
	return Handle;
}
