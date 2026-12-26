#include "GfMenuMissionList.h"

#include "GfDataMercenaries.h"

#include "mm/InlineVector.h"

GfMenuMissionList* GfMenuMissionList::Create(const mm::CallInfo& InCallInfo)
{
	return mm::New<GfMenuMissionList>(mm::AllocHandle(GfMem_Program, InCallInfo));
}

GfMenuMissionList::GfMenuMissionList()
	: ui::ListInfo<GfMenuMissionInfo>(GfMem_Program)
{
}

GfMenuMissionList::~GfMenuMissionList()
{
}

void GfMenuMissionList::SetupFromZone(const GfMenuMissionListZoneParams& InParams)
{
	mm::InlineVector<uint16, 500> MissionIds;

	GfDataMercenaries::GetZoneMission(MissionIds, InParams.ZoneId);

	Initialize(GfMem_Program, InParams);

	if (not IsValid())
	{
		return;
	}

	for (uint32 MissionId : MissionIds)
	{
		GfMenuMissionInfo MissionInfo;

		MissionInfo.Id = MissionId;

		AddContents(MissionInfo);
	}
}
