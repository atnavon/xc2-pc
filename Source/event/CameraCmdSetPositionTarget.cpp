#include "CameraCmdSetPositionTarget.h"

#include "CameraManager.h"

event::CmdResult event::CameraCmdSetPositionTarget::ICmd_Update(const event::CmdUpdateParams& InUpdateParams)
{
	uint32 Index = InUpdateParams.Params.Args[0].GetInt();
	float PosX = InUpdateParams.Params.Args[1].GetFloat();
	float PosY = InUpdateParams.Params.Args[2].GetFloat();
	float PosZ = InUpdateParams.Params.Args[3].GetFloat();
	float TarX = InUpdateParams.Params.Args[4].GetFloat();
	float TarY = InUpdateParams.Params.Args[5].GetFloat();
	float TarZ = InUpdateParams.Params.Args[6].GetFloat();
	float Roll = InUpdateParams.Params.Args[7].GetFloat();

	event::CameraManager::Get().SetCameraPositionTarget(Index, mm::Vec3(PosX, PosY, PosZ), mm::Vec3(TarX, TarY, TarZ), Roll);

	return event::CmdResult_Done;
}
