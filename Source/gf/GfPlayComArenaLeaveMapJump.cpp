#include "GfPlayComArenaLeaveMapJump.h"

#include "GfGameArena.h"
#include "GfReqCommand.h"
#include "GfReqManager.h"

GfPlayComArenaLeaveMapJump* GfPlayComArenaLeaveMapJump::Create(const GfMapJumpParams& InParams)
{
	return mm::New<GfPlayComArenaLeaveMapJump>(MM_TAG_ALLOC(GfMem_Program), InParams);
}

GfPlayComArenaLeaveMapJump::GfPlayComArenaLeaveMapJump(const GfMapJumpParams& InParams)
	: GfPlayCom(GfPlayComType_ArenaLeaveMapJump, false)
{
	MapJumpParams = InParams;
}

void GfPlayComArenaLeaveMapJump::Start()
{
	GfGameArena::LeaveStart();
}

void GfPlayComArenaLeaveMapJump::End()
{
	GfGameArena::LeaveEnd();
}

bool GfPlayComArenaLeaveMapJump::Update(const fw::UpdateInfo& InUpdateInfo, bool bInExiting)
{
	if (bInExiting)
	{
		return true;
	}

	if (not GfGameArena::IsStateDestroy())
	{
		return false;
	}

	if (not ReqHandle)
	{
		ReqHandle = GfReqCommand::ReqMapJump(MapJumpParams);
	}

	if (not GfReqManager::IsValid(ReqHandle))
	{
		return true;
	}

	return false;
}
