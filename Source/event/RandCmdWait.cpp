#include "RandCmdWait.h"

#include "ObjectCharacter.h"
#include "RandUtil.h"

#include "gf/GfObjUtil.h"

event::CmdResult event::RandCmdWait::ICmd_Update(const event::CmdUpdateParams& InUpdateParams)
{
	if (InUpdateParams.Elapsed < 60.0f)
	{
		uint32 CharaId = InUpdateParams.Params.Args[0].GetInt();

		if (event::ObjectCharacter* CharaObject = event::RandUtil::FindCharacter(CharaId))
		{
			if (not GfObjUtil::IsStandbyTalkingPlayer(CharaObject->GetGameObjHandle()))
			{
				return event::CmdResult_Stop;
			}
		}
	}

	return event::CmdResult_Done;
}
