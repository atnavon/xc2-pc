#include "GfPlayComMapJump.h"

#include "GfReqCommand.h"
#include "GfReqManager.h"

GfPlayComMapJump* GfPlayComMapJump::Create(const GfMapJumpParams& InParams)
{
	return mm::New<GfPlayComMapJump>(MM_TAG_ALLOC(GfMem_Program), InParams);
}

GfPlayComMapJump::GfPlayComMapJump(const GfMapJumpParams& InParams)
	: GfPlayCom(GfPlayComType_MapJump, false)
{
	MapJumpParams = InParams;
}

void GfPlayComMapJump::Start()
{
	ReqHandle = GfReqCommand::ReqMapJump(MapJumpParams);
}

bool GfPlayComMapJump::Update(const fw::UpdateInfo& InUpdateInfo, bool bInExiting)
{
	if (bInExiting)
	{
		return true;
	}

	if (not GfReqManager::IsValid(ReqHandle))
	{
		return true;
	}

	return false;
}
