#include "GfPlayComMenuKizunaTalkMessage.h"

#include "GfSequentialPlay.h"

GfPlayComMenuKizunaTalkMessage* GfPlayComMenuKizunaTalkMessage::Create(const GfMenuCommonTextKizunaTalkParams& InParams)
{
	return mm::New<GfPlayComMenuKizunaTalkMessage>(MM_TAG_ALLOC(GfMem_Program), InParams);
}

bool GfPlayComMenuKizunaTalkMessage::IsActive()
{
	return ActiveCount != 0;
}

GfPlayComMenuKizunaTalkMessage::GfPlayComMenuKizunaTalkMessage(const GfMenuCommonTextKizunaTalkParams& InParams)
	: GfPlayCom(GfPlayComType_MenuKizunaTalkMessage, false)
{
	Params = InParams;

	ActiveCount++;
}

GfPlayComMenuKizunaTalkMessage::~GfPlayComMenuKizunaTalkMessage()
{
	--ActiveCount;
}

void GfPlayComMenuKizunaTalkMessage::Start()
{
	CallContext <<= GfMenuCallContext::Create(MM_TAG_CALL());

	GfMenuObjCommonText::OpenKizunaTalk(CallContext, Params);
}

void GfPlayComMenuKizunaTalkMessage::End()
{
	if (CallContext)
	{
		GfMenuObjCommonText::Close();

		mm::SafeRelease(CallContext);
	}
}

bool GfPlayComMenuKizunaTalkMessage::Update(const fw::UpdateInfo& InUpdateInfo, bool bInExiting)
{
	return bInExiting or CallContext->IsTerm();
}
