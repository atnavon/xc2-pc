#include "SeqCmdStartFormation.h"

#include "FormUtil.h"
#include "SeqManager.h"

event::CmdResult event::SeqCmdStartFormation::ICmd_Update(const event::CmdUpdateParams& InUpdateParams)
{
	event::SeqManager* SeqManager = InUpdateParams.Params.Args[0].GetPtr<event::SeqManager>();
	uint32 FormationId = InUpdateParams.Params.Args[1].GetInt();
	uint32 NpcId = InUpdateParams.Params.Args[2].GetInt();
	float X = InUpdateParams.Params.Args[3].GetFloat();
	float Y = InUpdateParams.Params.Args[4].GetFloat();
	float Z = InUpdateParams.Params.Args[5].GetFloat();
	float Rot = InUpdateParams.Params.Args[6].GetFloat();

	if (InUpdateParams.IterIndex == 0)
	{
		SeqManager->SetPhaseName("start form");
	}

	bool bSuccess;

	if (NpcId)
	{
		bSuccess = event::FormUtil::Replace(FormationId, NpcId);
	}
	else
	{
		bSuccess = event::FormUtil::Replace(FormationId, mm::Vec3(X, Y, Z), Rot);
	}

	return bSuccess ? event::CmdResult_Done : event::CmdResult_Stop;
}
