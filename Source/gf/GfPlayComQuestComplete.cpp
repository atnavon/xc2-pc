#include "GfPlayComQuestComplete.h"

#include "GfGameScene.h"
#include "GfMenuCallContext.h"
#include "GfMenuObjQuestLog.h"
#include "GfQuestEvent.h"
#include "GfQuestManager.h"

GfPlayComQuestComplete* GfPlayComQuestComplete::Create(GfQuestHandle InQuestHandle, GfQuestHandle InCompleteQuestHandle, GfQuestState InCompleteState)
{
	return mm::New<GfPlayComQuestComplete>(MM_TAG_ALLOC(GfMem_Program), InQuestHandle, InCompleteQuestHandle, InCompleteState);
}

bool GfPlayComQuestComplete::IsActive()
{
	return ActiveCount > 0;
}

bool GfPlayComQuestComplete::IsDisp()
{
	return DispCount > 0;
}

GfPlayComQuestComplete::GfPlayComQuestComplete(GfQuestHandle InQuestHandle, GfQuestHandle InCompleteQuestHandle, GfQuestState InCompleteState)
	: GfPlayCom(GfPlayComType_QuestComplete, false)
{
	QuestHandle = InQuestHandle;

	GfQuestManager::SetCompleteQuest(InQuestHandle, InCompleteQuestHandle, InCompleteState);

	ActiveCount++;
}

GfPlayComQuestComplete::~GfPlayComQuestComplete()
{
	ActiveCount--;
}

void GfPlayComQuestComplete::Start()
{
	CallContext <<= GfMenuCallContext::Create(MM_TAG_CALL());

	GfMenuObjQuestLog::Complete(CallContext, QuestHandle);

	DispCount++;
}

void GfPlayComQuestComplete::End()
{
	DispCount--;

	GfQuestManager::RequestRefreshQuestTaskState();
}

bool GfPlayComQuestComplete::Update(const fw::UpdateInfo& InUpdateInfo, bool bInExiting)
{
	if (not CallContext->IsTerm())
	{
		return false;
	}

	GfQuestEvent::ClearUI();

	mm::SafeRelease(CallContext);

	return true;
}
