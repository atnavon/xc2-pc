#include "GfShipRollCamPlugin.h"

#include "GfGameManager.h"
#include "GfPlayerCamera.h"

#include "fw/CameraManager.h"

void GfShipRollCamPlugin::SetEnable(bool bInRoll, bool bInPitch)
{
	if (bInRoll or bInPitch)
	{
		if (not This)
		{
			mm::New<GfShipRollCamPlugin>(MM_TAG_ALLOC(fw::Mem_Proc), fw::Mem_Proc);

			fw::CameraManager::Get().GetLayer(0).PushPlugin(This);
		}

		This->bRoll = bInRoll;
		This->bPitch = bInPitch;
	}
	else
	{
		if (This)
		{
			fw::CameraManager::Get().GetLayer(0).PopPlugin(This);

			This->Release();
		}
	}
}

GfShipRollCamPlugin::GfShipRollCamPlugin(mm::MemHandle InMemHandle)
	: fw::CameraPlugin(InMemHandle)
{
}

GfShipRollCamPlugin::~GfShipRollCamPlugin()
{
}

void GfShipRollCamPlugin::Update(const fw::UpdateInfo& InUpdateInfo, fw::Camera* InCamera)
{
	GfPlayerCamera* PlayerCamera = mm::RTTI::Cast<GfPlayerCamera>(InCamera);

	if (not PlayerCamera)
	{
		return;
	}

	if (GfGameManager::IsPlayerCameraPause())
	{
		return;
	}

	const GfPlayerCameraParams* CameraParams = PlayerCamera->GetParams();
	float ElapsedFrame = ml::TimeToFrame(InUpdateInfo.ElapsedRealTime);

	if (CameraParams->Flags & GfPlayerCameraFlag_ShipCurve)
	{
		if (bRoll)
		{
			RollAlpha += mm::Math::DegToRad(CameraParams->ShipRollMove) * ElapsedFrame;

			if (RollAlpha > MM_PI2)
			{
				RollAlpha -= MM_PI2;

				UpdateRollTarget(CameraParams);
			}

			Roll = RollTarget * mm::Math::Sin(RollAlpha);
		}
		else
		{
			Roll = 0.0f;
			RollTarget = mm::Math::DegToRad(CameraParams->ShipRollMax);
		}

		if (bPitch)
		{
			PitchAlpha += mm::Math::DegToRad(CameraParams->ShipPitchMove) * ElapsedFrame;

			if (PitchAlpha > MM_PI2)
			{
				PitchAlpha -= MM_PI2;

				UpdatePitchTarget(CameraParams);
			}

			Pitch = PitchTarget * mm::Math::Sin(PitchAlpha);
		}
		else
		{
			Pitch = 0.0f;
			PitchTarget = CameraParams->ShipPitchMax;
		}
	}
	else
	{
		RollAlpha = 0.0f;
		PitchAlpha = 0.0f;

		if (bRoll)
		{
			if (bRollDir)
			{
				Roll -= mm::Math::DegToRad(CameraParams->ShipRollMove) * ElapsedFrame;

				if (Roll < -RollTarget)
				{
					bRollDir = false;

					UpdateRollTarget(CameraParams);
				}
			}
			else
			{
				Roll += mm::Math::DegToRad(CameraParams->ShipRollMove) * ElapsedFrame;

				if (Roll > RollTarget)
				{
					bRollDir = true;

					UpdateRollTarget(CameraParams);
				}
			}
		}
		else
		{
			Roll = 0.0f;
			RollTarget = mm::Math::DegToRad(CameraParams->ShipRollMax);
		}

		if (bPitch)
		{
			if (bPitchDir)
			{
				Pitch -= CameraParams->ShipPitchMove * ElapsedFrame;

				if (Pitch < -PitchTarget)
				{
					bPitchDir = false;

					UpdatePitchTarget(CameraParams);
				}
			}
			else
			{
				Pitch += CameraParams->ShipPitchMove * ElapsedFrame;

				if (Pitch > PitchTarget)
				{
					bPitchDir = true;

					UpdatePitchTarget(CameraParams);
				}
			}
		}
		else
		{
			Pitch = 0.0f;
			PitchTarget = CameraParams->ShipPitchMax;
		}
	}

	InCamera->SetLookAt(InCamera->GetEye() + mm::Vec3::UnitY * Pitch, InCamera->GetAt() + mm::Vec3::UnitY * Pitch, Roll);
}

void GfShipRollCamPlugin::UpdateRollTarget(const GfPlayerCameraParams* InCameraParams)
{
	if (InCameraParams->Flags & GfPlayerCameraFlag_ShipRandom)
	{
		RollTarget = mm::Math::DegToRad(mm::ThreadRand::Float(InCameraParams->ShipRollMin, InCameraParams->ShipRollMax));
	}
	else
	{
		RollTarget = mm::Math::DegToRad(InCameraParams->ShipRollMax);
	}
}

void GfShipRollCamPlugin::UpdatePitchTarget(const GfPlayerCameraParams* InCameraParams)
{
	if (InCameraParams->Flags & GfPlayerCameraFlag_ShipRandom)
	{
		PitchTarget = mm::ThreadRand::Float(InCameraParams->ShipPitchMin, InCameraParams->ShipPitchMax);
	}
	else
	{
		PitchTarget = InCameraParams->ShipPitchMax;
	}
}
