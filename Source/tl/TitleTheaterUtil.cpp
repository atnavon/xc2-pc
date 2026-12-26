#include "TitleTheaterUtil.h"

#include "TitleMain.h"

#include "gf/GfDataEvent.h"
#include "gf/GfQuestUtil.h"
#include "gf/GfSaveData.h"

bool tl::TitleTheaterUtil::IsDefaultWeaponEvent(uint32 InEventId)
{
	switch (InEventId)
	{
		case 20946:
		case 20990:
		case 20994:
		case 21000:
		case 21057:
		case 21067:
		case 21077:
		case 21078:
		case 21079:
		case 21090:
		case 21142:
		case 21143:
			return true;
	}

	return false;
}

bool tl::TitleTheaterUtil::IsNeedCheckSavedEvent(uint32 InEventId)
{
	if (not tl::TitleMain::GetPtr())
	{
		return false;
	}

	switch (InEventId)
	{
		case 10200:
		case 10201:
			return true;
	}

	return false;
}

bool tl::TitleTheaterUtil::IsOpenSavedEvent(uint32 InEventId)
{
	if (not IsNeedCheckSavedEvent(InEventId))
	{
		return false;
	}

	return GfDataEvent::IsSavedEvent(InEventId, tl::TitleMain::Get().GetSaveBuffer()->Game);
}

void tl::TitleTheaterUtil::SetEventPlayFlagByOrderedQuest(GfGameData& InOutGameData)
{
	struct EventQuestInfo
	{
		uint16 EventId;
		uint16 QuestId;
		bool bComplete;
	};

	EventQuestInfo EventInfos[] =
	{
		{ 20724, 5002, false },
		{ 21076, 5267, false },
		{ 21088, 5272, false },
		{ 21142, 5316, false },
		{ 21044, 5239, false },
		{ 21165, 5329, false },
		{ 21067, 5260, false },
		{ 21208, 5342, false },
		{ 21210, 5343, true },
		{ 20821, 5071, false },
		{ 20840, 5083, false },
		{ 21115, 5291, false },
		{ 21156, 5322, false },
		{ 20796, 5063, true },
		{ 20937, 5155, false },
		{ 20719, 2581, true },
		{ 21015, 5230, true },
		{ 20967, 5165, true },
		{ 20979, 5173, true },
	};

	for (uint32 i = 0; i < mm::CountOf(EventInfos); ++i)
	{
		GfQuestState State = GfQuestUtil::GetState(InOutGameData, GfQuestUtil::MakeHandle(EventInfos[i].QuestId));

		if (EventInfos[i].bComplete)
		{
			if (State < GfQuestState_CompleteA)
			{
				continue;
			}
		}
		else if (State == GfQuestState_NotOrder)
		{
			continue;
		}

		GfDataEvent::SetWatchedEventFlag(InOutGameData, EventInfos[i].EventId);
	}
}
