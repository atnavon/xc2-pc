#include "Camera.h"

#include "CameraManager.h"
#include "FrameManager.h"
#include "Manager.h"
#include "OffscreenManager.h"
#include "PosAxis.h"
#include "TarAxis.h"

#include "ml/Scene.h"
#include "ml/SceneObjCamera.h"

event::Camera::Camera(uint32 InViewIndex, bool bInFocal, bool bInStream)
	: event::CameraBase(bInFocal)
	, FieldCamera(bInFocal)
	, HandsCamera(bInFocal)
	, MotionCamera(bInFocal, bInStream)
{
	if (InViewIndex != 0)
	{
		event::OffscreenManager::Get().CreateView(InViewIndex);
	}

	if (event::CameraManager::Get().IsOffscreenMode())
	{
		ViewIndex = event::CameraManager::Get().GetOffscreenViewIndex();
	}
	else
	{
		ViewIndex = InViewIndex;
	}

	if (ViewIndex == 0)
	{
		ml::SceneObjCamera* CameraSceneObj = event::Manager::Get().GetScene()->GetCameraObj(0);

		Position = CameraSceneObj->GetRenderInfo().Transform.GetPosition();
		Target = CameraSceneObj->GetRenderInfo().TargetPosition;
	}

	Roll = 0.0f;
	Fov = 40.0f;
	Near = 0.1f;
	Far = 40000.0f;

	FieldCamera.SetPosition(Position);
	FieldCamera.SetTarget(Target);
	FieldCamera.SetRoll(Roll);
	FieldCamera.SetFov(Fov);
	FieldCamera.SetNear(Near);
	FieldCamera.SetFar(Far);

	HandsCamera.SetPosition(event::PosAxis(event::PosAxisType_Pos, Position), event::Curve_Linear);
	HandsCamera.SetTarget(event::TarAxis(event::TarAxisType_Pos, Target), event::Curve_Linear);
	HandsCamera.SetRoll(Roll, event::Curve_Linear);
	HandsCamera.SetFov(Fov, event::Curve_Linear);
	HandsCamera.SetNear(Near);
	HandsCamera.SetFar(Far);

	MotionCamera.SetPosition(Position);
	MotionCamera.SetTarget(Target);
	MotionCamera.SetRoll(Roll);
	MotionCamera.SetFov(Fov);
	MotionCamera.SetNear(Near);
	MotionCamera.SetFar(Far);

	ActiveCamera = &FieldCamera;
}

event::Camera::~Camera()
{
	SetActiveCamera(nullptr);

	CmdQueue.Update();
	CmdQueue.Update();
}

void event::Camera::Update(const event::FrameInfo& InFrameInfo)
{
	if (not ActiveCamera)
	{
		return;
	}

	if (InFrameInfo.RenderDeltaFrame <= 0.0f)
	{
		return;
	}

	ActiveCamera->Update(InFrameInfo);
	Position = ActiveCamera->GetPosition();
	Target = ActiveCamera->GetTarget();
	Roll = ActiveCamera->GetRoll();
	Fov = ActiveCamera->GetFov();
	Near = ActiveCamera->GetNear();
	Far = ActiveCamera->GetFar();

	if (ActiveCamera != &FieldCamera)
	{
		if (not event::CameraManager::Get().IsFreeCamera())
		{
			event::CmdParams CmdParams;

			CmdParams.Args[0].SetInt(ViewIndex);
			CmdParams.Args[1].SetFloat(Position.X);
			CmdParams.Args[2].SetFloat(Position.Y);
			CmdParams.Args[3].SetFloat(Position.Z);
			CmdParams.Args[4].SetFloat(Target.X);
			CmdParams.Args[5].SetFloat(Target.Y);
			CmdParams.Args[6].SetFloat(Target.Z);
			CmdParams.Args[7].SetFloat(Roll);

			CmdQueue.Add(&CmdSetPositionTarget, CmdParams);

			CmdParams.Args[0].SetInt(ViewIndex);
			CmdParams.Args[1].SetFloat(Fov);
			CmdParams.Args[2].SetBool(bFocal);

			CmdQueue.Add(&CmdSetFov, CmdParams);

			CmdParams.Args[0].SetInt(ViewIndex);
			CmdParams.Args[1].SetFloat(Near);
			CmdParams.Args[2].SetFloat(Far);

			CmdQueue.Add(&CmdSetNearFar, CmdParams);
		}
	}
}

void event::Camera::Tail()
{
	if (not ActiveCamera)
	{
		return;
	}

	CmdQueue.Update();
}

void event::Camera::Start()
{
}

void event::Camera::End()
{
	CmdQueue.Clear();

	MotionCamera.Stop();
}

void event::Camera::SetActiveCamera(event::CameraBase* InCamera)
{
	if (ActiveCamera == InCamera)
	{
		return;
	}

	if (ActiveCamera and ActiveCamera != &FieldCamera)
	{
		event::CmdParams CmdParams;

		CmdParams.Args[0].SetInt(ViewIndex);
		CmdParams.Args[1].SetBool(false);

		CmdQueue.Add(&CmdSetEnable, CmdParams);
	}

	ActiveCamera = InCamera;

	if (ActiveCamera and ActiveCamera != &FieldCamera)
	{
		event::CmdParams CmdParams;

		CmdParams.Args[0].SetInt(ViewIndex);
		CmdParams.Args[1].SetBool(true);

		CmdQueue.Add(&CmdSetEnable, CmdParams);
	}
}

event::CameraHands* event::Camera::GetHandsCamera()
{
	return &HandsCamera;
}

event::CameraMotion* event::Camera::GetMotionCamera()
{
	return &MotionCamera;
}

uint32 event::Camera::GetViewIndex() const
{
	return ViewIndex;
}
