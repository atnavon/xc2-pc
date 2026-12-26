#include "ShakerCmdUpdate.h"

#include "CameraManager.h"

#include "fw/Camera.h"

event::CmdResult event::ShakerCmdUpdate::ICmd_Update(const event::CmdUpdateParams& InUpdateParams)
{
	float X = InUpdateParams.Params.Args[0].GetFloat();
	float Y = InUpdateParams.Params.Args[1].GetFloat();
	float Z = InUpdateParams.Params.Args[2].GetFloat();
	float Pitch = InUpdateParams.Params.Args[3].GetFloat();
	float Yaw = InUpdateParams.Params.Args[4].GetFloat();
	float Roll = InUpdateParams.Params.Args[5].GetFloat();

	if (not event::CameraManager::Get().IsFreeCamera())
	{
		fw::Camera* Camera = event::CameraManager::Get().GetViewCamera(0);
		mm::Vec3 LookEye = Camera->GetEye();
		mm::Vec3 LookVector = Camera->GetAt() - LookEye;
		float LookDistance = mm::Vec3::Length(LookVector);
		float LookPitch = mm::Math::ATan2(LookVector.Y, mm::Vec3::LengthXZ(LookVector));
		float LookYaw = -mm::Math::ATan2(LookVector.X, -LookVector.Z);
		float LookRoll = Camera->GetRoll();

		mm::Mat44 LookMatrix = mm::Mat44::YawPitchRollTranslation(mm::Vec3(LookPitch, LookYaw, 0.0f), LookEye);
		mm::Vec3 NewEye = mm::Mat44::TransformPos(LookMatrix, mm::Vec3(X, Y, Z));
		mm::Vec3 NewAt = mm::Mat44::TransformPos(LookMatrix, mm::Mat44::TransformDir(mm::Mat44::YawPitchRoll(mm::Vec3(Pitch, Yaw, 0.0f)), -mm::Vec3::UnitZ * LookDistance));
		float NewRoll = LookRoll + Roll;

		Camera->SetLookAt(NewEye, NewAt, NewRoll);
	}

	return event::CmdResult_Done;
}
