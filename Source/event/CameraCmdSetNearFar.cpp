#include "CameraCmdSetNearFar.h"

#include "CameraManager.h"

event::CmdResult event::CameraCmdSetNearFar::ICmd_Update(const event::CmdUpdateParams& InUpdateParams)
{
	uint32 Index = InUpdateParams.Params.Args[0].GetInt();
	float Near = InUpdateParams.Params.Args[1].GetFloat();
	float Far = InUpdateParams.Params.Args[2].GetFloat();

	event::CameraManager::Get().SetCameraNearFar(Index, Near, Far);

	return event::CmdResult_Done;
}
