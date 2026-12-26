#include "CameraCmdSetEnable.h"

#include "CameraManager.h"

event::CmdResult event::CameraCmdSetEnable::ICmd_Update(const event::CmdUpdateParams& InUpdateParams)
{
	uint32 Index = InUpdateParams.Params.Args[0].GetInt();
	bool bEnable = InUpdateParams.Params.Args[1].GetBool();

	event::CameraManager::Get().SetCameraEnable(Index, bEnable);

	return event::CmdResult_Done;
}
