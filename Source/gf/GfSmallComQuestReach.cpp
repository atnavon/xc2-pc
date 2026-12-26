#include "GfSmallComQuestReach.h"

#include "GfGameEvent.h"
#include "GfGameManager.h"
#include "GfGameState.h"
#include "GfQuestTaskUtil.h"
#include "GfReqSmallComManager.h"

GfSmallComHandle GfSmallComQuestReach::CreateArriveLandmark(uint32 InId)
{
	return GfReqSmallComManager::AddRequestParallel(mm::New<GfSmallComQuestReach>(MM_TAG_ALLOC(GfMem_Program), GfQuestReachType_ArriveLandmark, InId));
}

GfSmallComHandle GfSmallComQuestReach::CreateDiscoverLandmark(uint32 InId)
{
	GfReqSmallComManager::AddRequestParallel(mm::New<GfSmallComQuestReach>(MM_TAG_ALLOC(GfMem_Program), GfQuestReachType_DiscoverLandmark, InId));

	return CreateArriveLandmark(InId);
}

GfSmallComHandle GfSmallComQuestReach::CreateArrivePlace(uint32 InId)
{
	return GfReqSmallComManager::AddRequestParallel(mm::New<GfSmallComQuestReach>(MM_TAG_ALLOC(GfMem_Program), GfQuestReachType_ArrivePlace, InId));
}

GfSmallComQuestReach::GfSmallComQuestReach(GfQuestReachType InType, uint32 InPlaceId)
	: GfSmallCom(GfSmallComType_QuestReach)
{
	Type = InType;
	PlaceId = InPlaceId;
}

bool GfSmallComQuestReach::Update(const fw::UpdateInfo& InUpdateInfo)
{
	if (Type == GfQuestReachType_ArrivePlace)
	{
		if (GfGameManager::IsInnerState(GfGameStateType_Event) and GfGameEvent::GetEventState() < GfGameEventState_Play)
		{
			return false;
		}
	}

	GfQuestTaskUtil::CompleteReachTask(Type, PlaceId);

	return true;
}
