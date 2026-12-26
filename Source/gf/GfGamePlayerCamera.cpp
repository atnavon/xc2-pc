#include "GfGamePlayerCamera.h"

#include "GfEventManager.h"
#include "GfPlayerCamera.h"
#include "GfPlayerCameraTarget.h"
#include "GfShipRollCamPlugin.h"

#include "fw/CameraManager.h"

void GfGamePlayerCamera::ResetCamera()
{
	if (This->Camera)
	{
		This->Camera->Reset();
	}
}

void GfGamePlayerCamera::ResetCameraLoad()
{
	if (This->Camera)
	{
		This->Camera->ResetLoad();
	}
}

void GfGamePlayerCamera::ResetCameraClimb(float InDuration)
{
	if (This->Camera)
	{
		This->Camera->ResetClimb(InDuration);
	}
}

void GfGamePlayerCamera::ResetCameraBattleWarp()
{
	if (This->Camera)
	{
		This->Camera->ResetBattleWarp();
	}
}

void GfGamePlayerCamera::ResetCameraForSceneJump()
{
	if (This->Camera)
	{
		This->Camera->Pop(0, 0.0f);

		mm::SafeRelease(This->Camera);
	}

	This->Camera <<= GfPlayerCamera::Create();

	if (This->Camera)
	{
		This->Camera->Push(0, 0.0f);
	}
}

void GfGamePlayerCamera::RequestResetCamera()
{
	if (This->CameraTarget)
	{
		This->CameraTarget->RequestResetCamera();
	}
}

void GfGamePlayerCamera::SetTargetPlayer(GfObjHandle InObjHandle)
{
	if (This->CameraTarget)
	{
		This->CameraTarget->SetObjHandle(InObjHandle);
	}
}

void GfGamePlayerCamera::SetTargetObj(GfObjHandle InObjHandle)
{
	if (This->Camera)
	{
		This->Camera->SetTarget(InObjHandle);
	}
}

float GfGamePlayerCamera::GetYaw()
{
	if (This->Camera)
	{
		return This->Camera->GetYaw();
	}

	return 0.0f;
}

float GfGamePlayerCamera::GetPitch()
{
	if (This->Camera)
	{
		return This->Camera->GetPitch();
	}

	return 0.0f;
}

float GfGamePlayerCamera::GetDistance()
{
	if (This->Camera)
	{
		return This->Camera->GetDistance();
	}

	return 6.0f;
}

float GfGamePlayerCamera::GetHeight()
{
	if (This->Camera)
	{
		return This->Camera->GetHeight();
	}

	return 0.0f;
}

uint8 GfGamePlayerCamera::GetSide()
{
	if (This->Camera)
	{
		return This->Camera->GetSide();
	}

	return GfPlayerCameraSide_Center;
}

bool GfGamePlayerCamera::IsManual()
{
	if (This->Camera)
	{
		return This->Camera->IsManual();
	}

	return false;
}

GfObjHandle GfGamePlayerCamera::GetTargetPlayer()
{
	if (This->CameraTarget)
	{
		return This->CameraTarget->GetObjHandle();
	}

	return GfObjHandle();
}

GfGamePlayerCamera::GfGamePlayerCamera()
{
	GfEventManager::AddListener(this);
}

GfGamePlayerCamera::~GfGamePlayerCamera()
{
	GfEventManager::RemoveListener(this);

	if (CameraTarget)
	{
		if (fw::CameraManager* CameraManager = fw::CameraManager::GetPtr())
		{
			CameraManager->SetTarget(nullptr);
		}

		mm::SafeRelease(This->CameraTarget);
	}

	if (Camera)
	{
		Camera->Pop(0);

		mm::SafeRelease(This->Camera);
	}

	GfShipRollCamPlugin::SetEnable(false, false);
}

void GfGamePlayerCamera::IGfEvent_PartyMembersOk(bool bInOk)
{
	if (bInOk)
	{
		if (not CameraTarget)
		{
			CameraTarget <<= GfPlayerCameraTarget::Create();

			if (fw::CameraManager* CameraManager = fw::CameraManager::GetPtr())
			{
				CameraManager->SetTarget(CameraTarget);
			}
		}

		if (not Camera)
		{
			Camera <<= GfPlayerCamera::Create();
			Camera->Push(0);
		}
	}
}
