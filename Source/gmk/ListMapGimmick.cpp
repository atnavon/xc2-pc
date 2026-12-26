#include "ListMapGimmick.h"

gmk::ListMapGimmick::ListMapGimmick(uint32 InFrameUpdateCount)
	: ObjList(InFrameUpdateCount)
	, TriggerList(UINT32_MAX)
{
}

gmk::ListMapGimmick::~ListMapGimmick()
{
}

void gmk::ListMapGimmick::Dispose()
{
	TriggerList.Dispose();

	ObjList::Dispose();
}

void gmk::ListMapGimmick::Update(float InDeltaTime)
{
	TriggerList.Update(InDeltaTime);

	ObjList::Update(InDeltaTime);
}

void gmk::ListMapGimmick::UpdateImmediate()
{
	ObjList::UpdateImmediate();

	TriggerList.UpdateImmediate();
}

void gmk::ListMapGimmick::CreateObjs(void* InBinData)
{
	ObjList::CreateObjs(InBinData);

	if (not IsEmpty())
	{
		TriggerList.Create(Params);
	}
}

void gmk::ListMapGimmick::SetFrameUpdateCount(uint32 InCount)
{
	ObjList::SetFrameUpdateCount(InCount);

	TriggerList.SetFrameUpdateCount(InCount);
}
