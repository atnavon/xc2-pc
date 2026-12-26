#include "RandCmdReset.h"

#include "CharaCommon.h"
#include "ObjectCharacter.h"
#include "RandUtil.h"

event::CmdResult event::RandCmdReset::ICmd_Update(const event::CmdUpdateParams& InUpdateParams)
{
	if (InUpdateParams.IterIndex == 0)
	{
		uint32 CharaId = InUpdateParams.Params.Args[0].GetInt();
		float PrevTargetX = InUpdateParams.Params.Args[1].GetFloat();
		float PrevTargetY = InUpdateParams.Params.Args[2].GetFloat();
		float PrevTargetZ = InUpdateParams.Params.Args[3].GetFloat();
		bool bPrevTarget = InUpdateParams.Params.Args[4].GetBool();

		if (event::ObjectCharacter* CharaObject = event::RandUtil::FindCharacter(CharaId))
		{
			if (bPrevTarget)
			{
				CharaObject->SetTarget(event::TarAxis(event::TarAxisType_Pos, PrevTargetX, PrevTargetY, PrevTargetZ), -1.0f, event::CharaTargetType_Linear, event::CharaAimType_Normal, -1.0f, -1.0f);
			}
			else
			{
				CharaObject->ResetTarget();
			}
		}
	}

	return event::CmdResult_Done;
}
