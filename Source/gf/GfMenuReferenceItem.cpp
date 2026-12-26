#include "GfMenuReferenceItem.h"

GfMenuReferenceItem* GfMenuReferenceItem::Create(const mm::CallInfo& InCallInfo)
{
	return mm::New<GfMenuReferenceItem>(mm::AllocHandle(GfMem_Program, InCallInfo));
}

GfMenuReferenceItem::GfMenuReferenceItem()
	: mm::RefObj(GfMem_Program)
{
}

void GfMenuReferenceItem::SetItemInfo(const GfMenuItemInfo& InItemInfo)
{
	ItemInfo = InItemInfo;
}

const GfMenuItemInfo& GfMenuReferenceItem::GetItemInfo() const
{
	return ItemInfo;
}
