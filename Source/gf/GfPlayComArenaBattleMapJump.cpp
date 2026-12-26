#include "GfPlayComArenaBattleMapJump.h"

#include "GfGameArena.h"
#include "GfReqCommand.h"
#include "GfReqManager.h"

GfPlayComArenaBattleMapJump* GfPlayComArenaBattleMapJump::Create(const GfMapJumpParams& InParams)
{
	return mm::New<GfPlayComArenaBattleMapJump>(MM_TAG_ALLOC(GfMem_Program), InParams);
}

GfPlayComArenaBattleMapJump::GfPlayComArenaBattleMapJump(const GfMapJumpParams& InParams)
	: GfPlayCom(GfPlayComType_ArenaBattleMapJump, false)
{
	MapJumpParams = InParams;
}

void GfPlayComArenaBattleMapJump::Start()
{
	ReqHandle = GfReqCommand::ReqMapJump(MapJumpParams);
}

void GfPlayComArenaBattleMapJump::End()
{
	GfGameArena::NotifyBattleMap();
}

bool GfPlayComArenaBattleMapJump::Update(const fw::UpdateInfo& InUpdateInfo, bool bInExiting)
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
