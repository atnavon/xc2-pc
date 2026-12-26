#include "ListMob.h"

#include "Util.h"

gmk::ListMob::ListMob(uint32 InFrameUpdateCount)
	: ObjList(InFrameUpdateCount)
{
}

gmk::ListMob::~ListMob()
{
}

void gmk::ListMob::OnResetUpdateIndex()
{
	ResetUpdateIndexCount++;

	if (ResetUpdateIndexCount >= 2)
	{
		ResetUpdateIndexCount = 0;

		gmk::Util::ResetMobPopDistanceSqr();
	}
}
