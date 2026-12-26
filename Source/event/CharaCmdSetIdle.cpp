#include "CharaCmdSetIdle.h"

#include "Chara.h"
#include "CharaUtil.h"

#include "gf/GfBdat_EVT_idletype.h"
#include "gf/GfObj.h"
#include "gf/GfObjUtil.h"

event::CmdResult event::CharaCmdSetIdle::ICmd_Update(const event::CmdUpdateParams& InUpdateParams)
{
	GfObj* GameObj = GfObjUtil::GetObj(GameObjHandle);

	if (not GameObj)
	{
		return event::CmdResult_Done;
	}

	if (InUpdateParams.IterIndex == 0)
	{
		Type = (event::CharaIdleType)InUpdateParams.Params.Args[1].GetInt();

		const char* State = EVT_idletype_stat(Type);

		event::CharaUtil::SetState(GameObj, State);

		DynamicsUpdater->ResetDynamics(0);
	}

	return event::CmdResult_Done;
}

void event::CharaCmdSetIdle::Setup(GfObjHandle InGameObjHandle, event::CharaDynamicsUpdater* InDynamicsUpdater)
{
	GameObjHandle = InGameObjHandle;
	DynamicsUpdater = InDynamicsUpdater;
}

void event::CharaCmdSetIdle::Cleanup()
{
	GameObjHandle = GfObjHandle();
	DynamicsUpdater = nullptr;
}

event::CharaIdleType event::CharaCmdSetIdle::GetType() const
{
	return Type;
}
