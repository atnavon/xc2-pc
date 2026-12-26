#include "GfFieldLocatorReach.h"

#include "GfBdat_FLD_QuestReach.h"
#include "GfGameUtil.h"
#include "GfQuestTarget.h"

#include "gmk/Manager.h"
#include "gmk/ObjLandmark.h"

GfFieldLocatorReach* GfFieldLocatorReach::Create(GfQuestHandle InQuestHandle, uint32 InTaskId)
{
	return mm::New<GfFieldLocatorReach>(MM_TAG_ALLOC(GfMem_Program), InQuestHandle, InTaskId);
}

GfFieldLocatorReach::GfFieldLocatorReach(GfQuestHandle InQuestHandle, uint32 InTaskId)
{
	QuestHandle = InQuestHandle;

	if (InTaskId)
	{
		MapId = FLD_QuestReach_MapID(InTaskId);
		Type = (GfQuestReachType)FLD_QuestReach_Category(InTaskId);
		PlaceId = FLD_QuestReach_PlaceID(InTaskId);
		IconId = GfGameUtil::GetQuestIconId(GfQuestTarget::GetIconTypeReach(Type, PlaceId, MapId, InQuestHandle, true));

		if (IconId == NO_INDEX)
		{
			IconId = GfIconId_Scenario;
		}
	}
}

GfFieldLocatorReach::~GfFieldLocatorReach()
{
}

void GfFieldLocatorReach::Update()
{
	if (Type != GfQuestReachType_None and PlaceId)
	{
		PositionCount = 0;

		if (Type == GfQuestReachType_ArrivePlace)
		{
			if (gmk::ObjEvent* EventObj = gmk::Manager::Get().FindObjById(gmk::Type_Event, PlaceId)->As<gmk::ObjEvent>())
			{
				if (EventObj->IsPop())
				{
					PositionCount = 1;
					Position = EventObj->GetPosition();
				}
			}
		}
		else
		{
			if (gmk::ObjLandmark* LandmarkObj = gmk::Manager::Get().FindObjById(gmk::Type_Landmark, PlaceId)->As<gmk::ObjLandmark>())
			{
				if (LandmarkObj->IsPopCondMatched())
				{
					PositionCount = 1;
					Position = LandmarkObj->GetPosition();
				}
			}
		}
	}
}

uint32 GfFieldLocatorReach::GetPositionCount() const
{
	return PositionCount;
}

mm::Vec3 GfFieldLocatorReach::GetPosition(uint32 InIndex) const
{
	return Position;
}
