#include "GfMenuTelopOrder.h"

#include "ui/Manager.h"

void GfMenuTelopOrder::PostUpdate(const fw::UpdateInfo& InUpdateInfo)
{
	if (not This)
	{
		return;
	}

	if (This->ActiveType != GfTelopOrderType_None)
	{
		return;
	}

	if (This->Items.IsEmpty())
	{
		return;
	}

	GfMenuTelopOrderItem Item = This->Items.PopFront();

	ui::Manager::Get().RequestObjEvent(Item.ObjHandle, Item.ObjEvent);

	This->ActiveType = Item.Type;
}

void GfMenuTelopOrder::Start(GfTelopOrderType InType, ui::ObjHandle InObjHandle, const ui::ObjEvent& InObjEvent)
{
	GfMenuTelopOrderItem& NewItem = This->Items.InsertWhere([InType](const GfMenuTelopOrderItem& IterItem)
	{
		return InType < IterItem.Type;
	});

	NewItem.Type = InType;
	NewItem.ObjHandle = InObjHandle;
	NewItem.ObjEvent = InObjEvent;
}

void GfMenuTelopOrder::Finish(GfTelopOrderType InType)
{
	if (This->ActiveType == InType)
	{
		This->ActiveType = GfTelopOrderType_None;
	}
}

GfMenuTelopOrder::GfMenuTelopOrder()
{
}

GfMenuTelopOrder::~GfMenuTelopOrder()
{
}
