#include "QuestManager.h"

#include "FrameManager.h"
#include "SkipManager.h"

#include "gf/GfQuestCommon.h"
#include "gf/GfQuestEvent.h"

event::QuestManager::QuestManager()
{
}

event::QuestManager::~QuestManager()
{
}

void event::QuestManager::IManager_OnMessage(event::MessageType InType)
{
	switch (InType)
	{
		case event::MessageType_InitLast:
		case event::MessageType_ClearFirst:
		{
			Clear();

			break;
		}
	}
}

void event::QuestManager::Clear()
{
	Flags.Clear();
}

bool event::QuestManager::Start(uint32 InQuestId, bool& bOutResult)
{
	if (not Flags.Test(event::QuestManagerFlag_Active))
	{
		GfQuestEvent::StartQuest(InQuestId);

		Flags.Set(event::QuestManagerFlag_Active);
	}

	if (GfQuestEvent::IsActive())
	{
		event::SkipManager::Get().SetSkip(false);
		event::SkipManager::Get().SetSkipVolume(false);
		event::FrameManager::Get().Pause(event::FramePauseType_Quest, true);

		return false;
	}
	else
	{
		event::FrameManager::Get().Pause(event::FramePauseType_Quest, false);

		Clear();

		bOutResult = GetState(InQuestId) != GfQuestState_NotOrder;

		return true;
	}
}

bool event::QuestManager::Complete(uint32 InQuestId, uint32 InTaskIndex)
{
	if (not Flags.Test(event::QuestManagerFlag_Active))
	{
		GfQuestEvent::CompleteQuest(InQuestId, InTaskIndex);

		Flags.Set(event::QuestManagerFlag_Active);
	}

	if (GfQuestEvent::IsActive())
	{
		event::SkipManager::Get().SetSkip(false);
		event::SkipManager::Get().SetSkipVolume(false);
		event::FrameManager::Get().Pause(event::FramePauseType_Quest, true);

		return false;
	}
	else
	{
		event::FrameManager::Get().Pause(event::FramePauseType_Quest, false);

		Clear();

		return true;
	}
}

bool event::QuestManager::Disp(uint32 InQuestId, bool bInResult)
{
	if (not Flags.Test(event::QuestManagerFlag_Active))
	{
		if (bInResult)
		{
			GfQuestEvent::OpenResult(InQuestId);
		}
		else
		{
			GfQuestEvent::OpenEntry(InQuestId);
		}

		Flags.Set(event::QuestManagerFlag_Active);
	}

	if (GfQuestEvent::IsActive())
	{
		event::SkipManager::Get().SetSkip(false);
		event::SkipManager::Get().SetSkipVolume(false);
		event::FrameManager::Get().Pause(event::FramePauseType_Quest, true);

		return false;
	}
	else
	{
		event::FrameManager::Get().Pause(event::FramePauseType_Quest, false);

		Clear();

		return true;
	}
}

GfQuestState event::QuestManager::GetState(uint32 InQuestId) const
{
	return GfQuestEvent::GetQuestState(InQuestId);
}

bool event::QuestManager::IsActive() const
{
	return Flags.Test(event::QuestManagerFlag_Active);
}
