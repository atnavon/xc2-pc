#include "ListSalvage.h"

#include "Set.h"

gmk::ListSalvage::ListSalvage(uint32 InFrameUpdateCount)
	: ObjList(InFrameUpdateCount)
{
}

gmk::ListSalvage::~ListSalvage()
{
}

void gmk::ListSalvage::Update(float InDeltaTime)
{
	ObjList::Update(InDeltaTime);

	SalvageSet.Update(InDeltaTime);
}

void gmk::ListSalvage::CreateObjs(void* InBinData)
{
	ObjList::CreateObjs(InBinData);

	SalvageSet.Create(Params.Set->GetParams());
}

void gmk::ListSalvage::DisposeObjs()
{
	SalvageSet.Dispose();

	ObjList::DisposeObjs();
}

gmk::SalvageSet* gmk::ListSalvage::GetSalvageSet()
{
	return &SalvageSet;
}
