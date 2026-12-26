#include "Camera.h"

#include "CameraManager.h"

fw::Camera::Camera(mm::MemHandle InMemHandle, uint32 InPriority)
	: mm::RefObj(InMemHandle)
{
	Priority = InPriority;
}

fw::Camera::~Camera()
{
}

void fw::Camera::OnPush()
{
}

void fw::Camera::OnPop()
{
}

void fw::Camera::OnActivate()
{
}

void fw::Camera::OnDeactivate()
{
}

void fw::Camera::Update(const fw::UpdateInfo& InUpdateInfo)
{
}

void fw::Camera::UpdateViewMatrix()
{
	ViewMatrix = mm::Mat44::View(Eye, At, Roll);
}

bool fw::Camera::Push(uint32 InLayerIndex, float InBlendDuration)
{
	if (fw::CameraManager* CameraManager = fw::CameraManager::GetPtr())
	{
		CameraManager->GetLayer(InLayerIndex).PushCamera(this, InBlendDuration);

		return true;
	}

	return false;
}

bool fw::Camera::Pop(uint32 InLayerIndex, float InBlendDuration)
{
	if (fw::CameraManager* CameraManager = fw::CameraManager::GetPtr())
	{
		CameraManager->GetLayer(InLayerIndex).PopCamera(this, InBlendDuration);

		return true;
	}

	return false;
}

void fw::Camera::SetEnabled(bool bInEnable)
{
	if (bInEnable)
	{
		OnPush();
	}
	else
	{
		OnPop();
	}

	bEnable = bInEnable;
}

void fw::Camera::SetActive(bool bInActive)
{
	if (bInActive)
	{
		OnActivate();
	}
	else
	{
		OnDeactivate();
	}
}

void fw::Camera::SetLookAt(const mm::Vec3& InEye, const mm::Vec3& InAt, float InRoll)
{
	Eye = InEye;
	At = InAt;
	Roll = InRoll;

	UpdateViewMatrix();
}

void fw::Camera::SetFov(float InFov)
{
	Fov = InFov;
}

void fw::Camera::SetClip(float InNear, float InFar)
{
	NearClip = InNear;
	FarClip = InFar;
}

void fw::Camera::SetSceneObj(ml::SceneObjCamera* InSceneObj)
{
	SceneObj = InSceneObj;
}

uint32 fw::Camera::GetPriority() const
{
	return Priority;
}

float fw::Camera::GetFov() const
{
	return Fov;
}

float fw::Camera::GetNearClip() const
{
	return NearClip;
}

float fw::Camera::GetFarClip() const
{
	return FarClip;
}

float fw::Camera::GetRoll() const
{
	return Roll;
}

const mm::Vec3& fw::Camera::GetEye() const
{
	return Eye;
}

const mm::Vec3& fw::Camera::GetAt() const
{
	return At;
}

const mm::Mat44& fw::Camera::GetViewMatrix() const
{
	return ViewMatrix;
}

ml::SceneObjCamera* fw::Camera::GetSceneObj() const
{
	return SceneObj;
}

bool fw::Camera::IsEnabled() const
{
	return bEnable;
}

bool fw::Camera::IsLayer(uint32 InLayerIndex) const
{
	if (fw::CameraManager* CameraManager = fw::CameraManager::GetPtr())
	{
		return CameraManager->GetLayer(InLayerIndex).GetCameras().Contains(this);
	}

	return false;
}
