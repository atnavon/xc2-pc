#include "GfGameTalk.h"

#include "GfBdat_EVT_list.h"
#include "GfBdat_EVT_listList.h"

#include "bdat/Sheet.h"

#include "event/Manager.h"

#include "fw/BdatManager.h"

void GfGameTalk::Play(const GfTalkParams& InParams)
{
	for (uint32 IterListId : EVT_listList)
	{
		const bdat::Sheet* EventSheet = fw::BdatManager::GetSheet(EVT_listList_listSeat(IterListId));

		if (EventSheet->IsValidRowId(InParams.EventId))
		{
			mm::Str64 EventName = EVT_list_evtName(InParams.EventId, EventSheet);

			if (not EventName.IsEmpty())
			{
				if (EVT_list_linkID(InParams.EventId, EventSheet))
				{
					EventName.Append("_link");
				}

				event::Manager::Get().Play(EventName, InParams.NpcObjHandle, InParams.NpcId, InParams.NpcTurnType, 0, 0);

				break;
			}
		}
	}
}

void GfGameTalk::End()
{
	event::Manager::Get().End();
}

bool GfGameTalk::IsPlaying()
{
	return event::Manager::Get().IsPlay();
}

GfGameTalk::GfGameTalk()
{
}

GfGameTalk::~GfGameTalk()
{
}
