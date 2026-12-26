#include "GfMenuDriverList.h"

#include "GfDataDriver.h"
#include "GfDataParty.h"

#include "mm/InlineVector.h"

GfMenuDriverList* GfMenuDriverList::Create(const mm::CallInfo& InCallInfo)
{
	return mm::New<GfMenuDriverList>(mm::AllocHandle(GfMem_Program, InCallInfo));
}

GfMenuDriverList::GfMenuDriverList()
	: ui::ListInfo<GfMenuDriverInfo>(GfMem_Program)
{
}

GfMenuDriverList::~GfMenuDriverList()
{
}

void GfMenuDriverList::SetupFromParty(const GfMenuDriverListPartyParams& InParams)
{
	GfDriverIdList DriverIds;

	switch (InParams.Type)
	{
		case GfMenuDriverListPartyType_Active:
		{
			GfDataDriver::GetListPartyForm(DriverIds);

			break;
		}
		case GfMenuDriverListPartyType_Reserve:
		{
			GfDataDriver::GetListReserve(DriverIds);

			break;
		}
		case GfMenuDriverListPartyType_All:
		{
			GfDataDriver::GetListPartyAll(DriverIds);

			break;
		}
	}

	if (not DriverIds.IsEmpty())
	{
		Initialize(GfMem_Program, InParams);

		for (uint32 DriverId : DriverIds)
		{
			GfMenuDriverInfo DriverInfo;

			DriverInfo.Id = DriverId;

			AddContents(DriverInfo);
		}
	}
}

uint32 GfMenuDriverList::GetSelectId() const
{
	return GetId(NO_INDEX, false);
}

uint32 GfMenuDriverList::GetId(uint32 InIndex, bool bInPageRelative) const
{
	return GetContents(InIndex, bInPageRelative).Id;
}

uint32 GfMenuDriverList::FindId(uint32 InId) const
{
	for (uint32 i = 0; i < GetSize(); ++i)
	{
		if (GetId(i) == InId)
		{
			return i;
		}
	}

	return NO_INDEX;
}
