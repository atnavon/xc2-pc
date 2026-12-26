#include "GfPlayComQuestOrder.h"

#include "GfGameScene.h"
#include "GfMenuCallContext.h"
#include "GfMenuObjQuestLog.h"
#include "GfQuestEvent.h"
#include "GfQuestUtil.h"

GfPlayComQuestOrder* GfPlayComQuestOrder::Create(GfQuestHandle InQuestHandle)
{
	return mm::New<GfPlayComQuestOrder>(MM_TAG_ALLOC(GfMem_Program), InQuestHandle);
}

GfPlayComQuestOrder::GfPlayComQuestOrder(GfQuestHandle InQuestHandle)
	: GfPlayCom(GfPlayComType_QuestOrder, false)
{
	QuestHandle = InQuestHandle;
}

void GfPlayComQuestOrder::Start()
{
	if (GfQuestUtil::IsDispUI(QuestHandle))
	{
		CallContext <<= GfMenuCallContext::Create(MM_TAG_CALL());

		GfMenuObjQuestLog::Order(CallContext, QuestHandle);
	}
}

void GfPlayComQuestOrder::End()
{
	GfGameScene::SetForcePlayerTalk(false);
}

bool GfPlayComQuestOrder::Update(const fw::UpdateInfo& InUpdateInfo, bool bInExiting)
{
	if (not CallContext)
	{
		return true;
	}

	if (not CallContext->IsTerm())
	{
		return false;
	}

	GfQuestEvent::ClearUI();

	mm::SafeRelease(CallContext);

	return true;
}
