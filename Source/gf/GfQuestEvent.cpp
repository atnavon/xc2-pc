#include "GfQuestEvent.h"

#include "GfDataQuest.h"
#include "GfPlayFactory.h"
#include "GfQuestManager.h"
#include "GfQuestTaskUtil.h"
#include "GfQuestUtil.h"

void GfQuestEvent::OpenEntry(uint32 InQuestId)
{
	This->bEntryUI = GfPlayFactory::CreateQuestOrder(GfQuestUtil::MakeHandle(InQuestId), true);
}

void GfQuestEvent::OpenResult(uint32 InQuestId)
{
	This->bResultUI = GfPlayFactory::CreateQuestComplete(GfQuestUtil::MakeHandle(InQuestId));
}

void GfQuestEvent::ClearUI()
{
	This->bEntryUI = false;
	This->bResultUI = false;
}

void GfQuestEvent::StartQuest(uint32 InQuestId)
{
	GfQuestHandle QuestHandle = GfQuestUtil::MakeHandle(InQuestId);

	if (GfQuestManager::OpenOrder(QuestHandle, true))
	{
		This->bEntryUI = GfDataQuest::IsDispUI(QuestHandle);
	}
}

void GfQuestEvent::CompleteQuest(uint32 InQuestId, uint32 InTaskIndex)
{
	GfQuestHandle QuestHandle = GfQuestUtil::MakeHandle(InQuestId);
	GfQuestTaskInfo TaskInfo = GfQuestTaskUtil::GetInfo(QuestHandle, InTaskIndex);

	GfQuestTaskUtil::CompleteTask(TaskInfo);
}

GfQuestState GfQuestEvent::GetQuestState(uint32 InQuestId)
{
	return GfQuestUtil::GetState(GfQuestUtil::MakeHandle(InQuestId));
}

bool GfQuestEvent::IsActive()
{
	return This->bEntryUI or This->bResultUI;
}

GfQuestEvent::GfQuestEvent()
{
}

GfQuestEvent::~GfQuestEvent()
{
}
