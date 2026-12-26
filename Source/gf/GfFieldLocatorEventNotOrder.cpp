#include "GfFieldLocatorEventNotOrder.h"

#include "gmk/Manager.h"

GfFieldLocatorEventNotOrder* GfFieldLocatorEventNotOrder::Create(gmk::ObjEvent* InEventObj)
{
	return mm::New<GfFieldLocatorEventNotOrder>(MM_TAG_ALLOC(GfMem_Program), InEventObj);
}

GfFieldLocatorEventNotOrder::GfFieldLocatorEventNotOrder(gmk::ObjEvent* InEventObj)
{
	MapId = gmk::Manager::Get().GetSetMapId(InEventObj->GetSet()->GetId());
	IconId = InEventObj->GetIconId();
	GmkAcc.Create(InEventObj);
}

GfFieldLocatorEventNotOrder::~GfFieldLocatorEventNotOrder()
{
}

void GfFieldLocatorEventNotOrder::Update()
{
	PositionCount = 0;

	if (GmkAcc.IsValid())
	{
		gmk::ObjEvent* GmkEventObj = GmkAcc.GetObj<gmk::ObjEvent>();

		if (GmkEventObj->IsPop())
		{
			PositionCount = 1;
			Position = GmkEventObj->GetPosition();
		}
	}
}

uint32 GfFieldLocatorEventNotOrder::GetPositionCount() const
{
	if (GmkAcc.IsValid())
	{
		return PositionCount;
	}
	else
	{
		return 0;
	}
}

mm::Vec3 GfFieldLocatorEventNotOrder::GetPosition(uint32 InIndex) const
{
	return Position;
}
