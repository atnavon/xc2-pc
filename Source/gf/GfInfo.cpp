#include "GfInfo.h"

#include "GfManager.h"

#include "ml/DeviceGraphics.h"
#include "ml/Scene.h"
#include "ml/SceneObjCamera.h"

void GfInfo::Update(const fw::UpdateInfo& InUpdateInfo)
{
	if (not This)
	{
		return;
	}

	This->ScreenSize = mm::Vec2i16(ml::DeviceGraphics::GetScreenWidth(), ml::DeviceGraphics::GetScreenHeight());

	ml::SceneObjCamera* CameraSceneObj = GfManager::GetCreateParams().Scene->GetCameraObj(0);
	const ml::SceneObjCameraRenderInfo& RenderInfo = CameraSceneObj->GetRenderInfo(true);

	This->ViewMatrix = RenderInfo.Transform.GetInvMatrix();
	This->ProjMatrix = RenderInfo.ProjMatrix;
	This->ViewProjMatrix = mm::Mat44::Mul(This->ViewMatrix, This->ProjMatrix);

	This->CameraPosition = RenderInfo.Transform.GetPosition();
	This->CameraRotation = RenderInfo.Transform.GetRotation();
	This->CameraTarget = RenderInfo.TargetPosition;
	This->CameraFov = RenderInfo.Fov;
	This->CameraSize.X = RenderInfo.ScreenWidth;
	This->CameraSize.Y = RenderInfo.ScreenHeight;

	This->FrameTime = InUpdateInfo.ElapsedRealTime;
}

float GfInfo::GetFrameTime()
{
	return This->FrameTime;
}

const mm::Vec2i16& GfInfo::GetScreenSize()
{
	return This->ScreenSize;
}

const mm::Mat44& GfInfo::GetViewMatrix()
{
	return This->ViewMatrix;
}

const mm::Mat44& GfInfo::GetProjMatrix()
{
	return This->ProjMatrix;
}

const mm::Mat44& GfInfo::GetViewProjMatrix()
{
	return This->ViewProjMatrix;
}

const mm::Vec3& GfInfo::GetCameraPosition()
{
	return This->CameraPosition;
}

const mm::Vec3& GfInfo::GetCameraTarget()
{
	return This->CameraTarget;
}

const mm::Vec2i16& GfInfo::GetCameraSize()
{
	return This->CameraSize;
}

float GfInfo::GetCameraFov()
{
	return This->CameraFov;
}

GfInfo::GfInfo()
{
	This->ScreenSize = mm::Vec2i16(ml::DeviceGraphics::GetScreenWidth(), ml::DeviceGraphics::GetScreenHeight());
	This->CameraSize = This->ScreenSize;
}

GfInfo::~GfInfo()
{
}
