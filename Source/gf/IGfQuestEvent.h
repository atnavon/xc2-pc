#pragma once

#include "gf.h"

#include "GfQuestCommon.h"

MM_NAMESPACE(gf)

class IGfQuestEvent
{
public:
	virtual ~IGfQuestEvent() = default;

	virtual void IGfQuestEvent_OrderQuest(GfQuestHandle InQuestHandle)
	{
	}

	virtual void IGfQuestEvent_CompleteQuest(GfQuestHandle InQuestHandle, GfQuestState InState)
	{
	}

	virtual void IGfQuestEvent_CompleteChildQuest(GfQuestHandle InQuestHandle)
	{
	}

	virtual void IGfQuestEvent_ChangeCurrentQuest(GfQuestHandle InPrevQuestHandle, GfQuestHandle InNewQuestHandle)
	{
	}

	virtual void IGfQuestEvent_ChangeQuestState(GfQuestHandle InQuestHandle, GfQuestState InPrevState, GfQuestState InNextState)
	{
	}

	virtual void IGfQuestEvent_ChangeTaskState(const GfQuestTaskInfo& InTaskInfo)
	{
	}

	virtual void IGfQuestEvent_ChangeTaskCondition(const GfQuestTaskInfo& InTaskInfo)
	{
	}

	virtual void IGfQuestEvent_RefreshTaskState(GfQuestHandle InQuestHandle)
	{
	}
};

MM_NAMESPACE_END()
