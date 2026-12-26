#include "CameraCmdSetFov.h"

#include "CameraBase.h"
#include "CameraManager.h"

event::CmdResult event::CameraCmdSetFov::ICmd_Update(const event::CmdUpdateParams& InUpdateParams)
{
	uint32 Index = InUpdateParams.Params.Args[0].GetInt();
	float Fov = InUpdateParams.Params.Args[1].GetFloat();
	bool bFocal = InUpdateParams.Params.Args[2].GetBool();

	if (bFocal)
	{
		Fov = event::CameraBase::FocalToFov(Fov);
	}

	event::CameraManager::Get().SetCameraFov(Index, Fov);

	return event::CmdResult_Done;
}
