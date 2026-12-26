#include "GfPlayComMenuCommonMessage.h"

#include "GfGameManager.h"
#include "GfManager.h"
#include "GfMenuManager.h"
#include "GfSmallComFade.h"

#include "mm/InlineQueue.h"

GfPlayComMenuCommonMessage* GfPlayComMenuCommonMessage::Create(uint32 InCommonWindowId)
{
	return mm::New<GfPlayComMenuCommonMessage>(MM_TAG_ALLOC(GfMem_Program), InCommonWindowId);
}

bool GfPlayComMenuCommonMessage::IsDisp(uint32 InHandle)
{
	for (CommonMessageInfo& MessageInfo : MessageInfos)
	{
		if (MessageInfo.Handle == InHandle)
		{
			return MessageInfo.Result == 0;
		}
	}

	return false;
}

uint32 GfPlayComMenuCommonMessage::GetResult(uint32 InHandle)
{
	for (CommonMessageInfo& MessageInfo : MessageInfos)
	{
		if (MessageInfo.Handle == InHandle)
		{
			return MessageInfo.Result;
		}
	}

	return 0;
}

GfPlayComMenuCommonMessage::GfPlayComMenuCommonMessage(uint32 InCommonWindowId)
	: GfPlayCom(GfPlayComType_MenuCommonMessage, false)
{
	Handle = HandleCounter.Next();
	CommonWindowId = InCommonWindowId;

	if (MessageInfos.IsFull())
	{
		MessageInfos.PopFront();
	}

	MessageInfos.PushBack(CommonMessageInfo(Handle, 0));
}

GfPlayComMenuCommonMessage::~GfPlayComMenuCommonMessage()
{
	for (CommonMessageInfo& MessageInfo : MessageInfos)
	{
		if (MessageInfo.Handle == Handle)
		{
			MessageInfo.Result = GfMenuManager::GetCommonWindowResult() + 1;

			break;
		}
	}
}

void GfPlayComMenuCommonMessage::Start()
{
	if (not GfManager::IsExecModeTitle())
	{
		GfSmallComFade::Create(1, 15, mm::Col4::Transparent);
	}

	GfMenuManager::OpenCommonWindow(CommonWindowId);
}

bool GfPlayComMenuCommonMessage::Update(const fw::UpdateInfo& InUpdateInfo, bool bInExiting)
{
	if (bInExiting or not GfMenuManager::IsOpenCommonWindow())
	{
		return true;
	}

	if (GfGameManager::IsLeaveGame())
	{
		GfMenuManager::CloseCommonWindow();

		return true;
	}

	return false;
}

uint32 GfPlayComMenuCommonMessage::GetHandle() const
{
	return Handle;
}
