#include "ListRoutedEnemy.h"

gmk::ListRoutedEnemy::ListRoutedEnemy(uint32 InFrameUpdateCount)
	: ObjList(InFrameUpdateCount)
	, TriggerList(UINT32_MAX)
{
}

gmk::ListRoutedEnemy::~ListRoutedEnemy()
{
}

void gmk::ListRoutedEnemy::Dispose()
{
	TriggerList.Dispose();

	ObjList::Dispose();
}

void gmk::ListRoutedEnemy::Update(float InDeltaTime)
{
	TriggerList.Update(InDeltaTime);

	ObjList::Update(InDeltaTime);
}

void gmk::ListRoutedEnemy::UpdateImmediate()
{
	ObjList::UpdateImmediate();

	TriggerList.UpdateImmediate();
}

void gmk::ListRoutedEnemy::CreateObjs(void* InBinData)
{
	ObjList::CreateObjs(InBinData);

	if (not IsEmpty())
	{
		TriggerList.Create(Params);
	}
}

void gmk::ListRoutedEnemy::SetFrameUpdateCount(uint32 InCount)
{
	ObjList::SetFrameUpdateCount(InCount);

	TriggerList.SetFrameUpdateCount(InCount);
}
