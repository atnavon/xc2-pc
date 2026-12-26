#include "GfMenuZoneMapList.h"

GfMenuZoneMapList* GfMenuZoneMapList::Create(const mm::CallInfo& InCallInfo)
{
	return mm::New<GfMenuZoneMapList>(mm::AllocHandle(GfMem_Program, InCallInfo));
}

GfMenuZoneMapList::GfMenuZoneMapList()
	: ui::ListInfo<GfMenuZoneMapInfo>(GfMem_Program)
{
}

void GfMenuZoneMapList::SortByPriority()
{
	Sort([](const GfMenuZoneMapInfo& InItem1, const GfMenuZoneMapInfo& InItem2)
	{
		if (InItem1.Priority == InItem2.Priority)
		{
			return InItem1.Id < InItem2.Id;
		}
		else
		{
			return InItem1.Priority < InItem2.Priority;
		}
	});
}

void GfMenuZoneMapList::SetGroupMode(bool bInEnable)
{
	bGroupMode = bInEnable;
}

bool GfMenuZoneMapList::IsGroupMode() const
{
	return bGroupMode;
}

uint32 GfMenuZoneMapList::GetSelectId() const
{
	return GetId(NO_INDEX, false);
}

uint32 GfMenuZoneMapList::GetId(uint32 InIndex, bool bInPageRelative) const
{
	return GetContents(InIndex, bInPageRelative).Id;
}
