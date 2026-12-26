#include "GfPlayComWaitEvent.h"

#include "GfDataObjAcc.h"
#include "GfFieldObjManager.h"
#include "GfGameParty.h"
#include "GfGameUtil.h"
#include "GfReqCommand.h"
#include "GfReqManager.h"

GfPlayComWaitEvent* GfPlayComWaitEvent::Create(float InDuration)
{
	return mm::New<GfPlayComWaitEvent>(MM_TAG_ALLOC(GfMem_Program), InDuration);
}

bool GfPlayComWaitEvent::IsActive()
{
	return ActiveCount > 0;
}

GfPlayComWaitEvent::GfPlayComWaitEvent(float InDuration)
	: GfPlayCom(GfPlayComType_WaitEvent, false)
{
	Duration = InDuration;

	ActiveCount++;
}

GfPlayComWaitEvent::~GfPlayComWaitEvent()
{
	--ActiveCount;
}

void GfPlayComWaitEvent::Start()
{
	ReqHandle = GfReqCommand::ReqWaitEvent(Duration);
}

void GfPlayComWaitEvent::End()
{
	GfFieldObjManager::SetDropItemForceCollect(0.0f, false);
}

bool GfPlayComWaitEvent::Update(const fw::UpdateInfo& InUpdateInfo, bool bInExiting)
{
	for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
	{
		GfDataObjAcc DataAcc(GfGameParty::GetHandleDriver(i));

		if (DataAcc.IsValid() and not DataAcc.GetHp())
		{
			GfGameUtil::SetHp(DataAcc.GetObjHandle(), 1);
		}
	}

	if (GfReqManager::IsValid(ReqHandle))
	{
		return false;
	}

	return true;
}
