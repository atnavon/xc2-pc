#include "ListEnemy.h"

gmk::ListEnemy::ListEnemy(uint32 InFrameUpdateCount)
	: ObjList(InFrameUpdateCount)
	, TriggerList(UINT32_MAX)
{
}

gmk::ListEnemy::~ListEnemy()
{
}

void gmk::ListEnemy::Dispose()
{
	TriggerList.Dispose();

	ObjList::Dispose();
}

void gmk::ListEnemy::Update(float InDeltaTime)
{
	TriggerList.Update(InDeltaTime);

	ObjList::Update(InDeltaTime);
}

void gmk::ListEnemy::UpdateImmediate()
{
	ObjList::UpdateImmediate();

	TriggerList.UpdateImmediate();
}

void gmk::ListEnemy::CreateObjs(void* InBinData)
{
	ObjList::CreateObjs(InBinData);

	if (not IsEmpty())
	{
		TriggerList.Create(Params);
	}
}

void gmk::ListEnemy::SetFrameUpdateCount(uint32 InCount)
{
	ObjList::SetFrameUpdateCount(InCount);

	TriggerList.SetFrameUpdateCount(InCount);
}
