#include "GfGameTalk.h"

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
			mm::Str64 EventName = EventSheet->GetString("evtName", InParams.EventId);

			if (not EventName.IsEmpty())
			{
				if (EventSheet->GetUInt16("linkID", InParams.EventId))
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
