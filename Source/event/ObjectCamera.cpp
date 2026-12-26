#include "ObjectCamera.h"

#include "Camera.h"
#include "CameraManager.h"
#include "DebugManager.h"
#include "FrameManager.h"

event::ObjectCamera::ObjectCamera(const char* InName, uint32 InViewIndex)
	: event::Object(event::ObjectType_Camera, InName)
{
	ViewIndex = InViewIndex;
	Camera = event::CameraManager::Get().CreateCamera(InViewIndex);
}

event::ObjectCamera::~ObjectCamera()
{
	event::CameraManager::Get().DestroyCamera(Camera);
}

void event::ObjectCamera::Start()
{
	Camera->Start();
}

void event::ObjectCamera::End()
{
	Camera->End();
}

void event::ObjectCamera::Update()
{
	Camera->Update(event::FrameManager::Get().GetFrameInfo());
}

void event::ObjectCamera::Tail()
{
	Camera->Tail();
}

void event::ObjectCamera::SetPosition(const event::PosAxis& InPosAxis, event::Curve InCurve)
{
	PosAxis = InPosAxis;

	event::CameraHands* HandsCamera = Camera->GetHandsCamera();

	Camera->SetActiveCamera(HandsCamera);

	HandsCamera->SetPosition(InPosAxis, InCurve);
}

void event::ObjectCamera::MovePosition(const event::PosAxis& InPosAxis, float InDuration, event::Curve InCurve)
{
	event::CameraHands* HandsCamera = Camera->GetHandsCamera();

	Camera->SetActiveCamera(HandsCamera);

	HandsCamera->MovePosition(InPosAxis, InDuration, InCurve);
}

void event::ObjectCamera::SetFollowPosition(bool bInEnable)
{
	event::CameraHands* HandsCamera = Camera->GetHandsCamera();

	Camera->SetActiveCamera(HandsCamera);

	HandsCamera->SetFollowPosition(bInEnable);
}

void event::ObjectCamera::SetTarget(const event::TarAxis& InTarAxis, event::Curve InCurve)
{
	TarAxis = InTarAxis;

	event::CameraHands* HandsCamera = Camera->GetHandsCamera();

	Camera->SetActiveCamera(HandsCamera);

	HandsCamera->SetTarget(InTarAxis, InCurve);
}

void event::ObjectCamera::MoveTarget(const event::TarAxis& InTarAxis, float InDuration, event::Curve InCurve)
{
	event::CameraHands* HandsCamera = Camera->GetHandsCamera();

	Camera->SetActiveCamera(HandsCamera);

	HandsCamera->MoveTarget(InTarAxis, InDuration, InCurve);
}

void event::ObjectCamera::SetFollowTarget(bool bInEnable)
{
	event::CameraHands* HandsCamera = Camera->GetHandsCamera();

	Camera->SetActiveCamera(HandsCamera);

	HandsCamera->SetFollowTarget(bInEnable);
}

void event::ObjectCamera::SetRoll(float InRoll, event::Curve InCurve)
{
	event::CameraHands* HandsCamera = Camera->GetHandsCamera();

	Camera->SetActiveCamera(HandsCamera);

	HandsCamera->SetRoll(InRoll, InCurve);
}

void event::ObjectCamera::MoveRoll(float InRoll, float InDuration, event::Curve InCurve)
{
	event::CameraHands* HandsCamera = Camera->GetHandsCamera();

	Camera->SetActiveCamera(HandsCamera);

	HandsCamera->MoveRoll(InRoll, InDuration, InCurve);
}

void event::ObjectCamera::SetFov(float InFov, event::Curve InCurve)
{
	event::CameraHands* HandsCamera = Camera->GetHandsCamera();

	Camera->SetActiveCamera(HandsCamera);

	HandsCamera->SetFov(InFov, InCurve);
}

void event::ObjectCamera::MoveFov(float InFov, float InDuration, event::Curve InCurve)
{
	event::CameraHands* HandsCamera = Camera->GetHandsCamera();

	Camera->SetActiveCamera(HandsCamera);

	HandsCamera->MoveFov(InFov, InDuration, InCurve);
}

void event::ObjectCamera::SetCutName(const char* InName)
{
	CutName = InName;
}

void event::ObjectCamera::PlayMotion(const char* InPath, const mm::Vec3& InOffset)
{
	event::CameraMotion* MotionCamera = Camera->GetMotionCamera();

	Camera->SetActiveCamera(MotionCamera);

	MotionCamera->Play(InPath, InOffset);
}

void event::ObjectCamera::StopMotion()
{
	event::CameraMotion* MotionCamera = Camera->GetMotionCamera();

	Camera->SetActiveCamera(MotionCamera);

	MotionCamera->Stop();
}

event::PosAxis event::ObjectCamera::GetPosAxis() const
{
	return PosAxis;
}

event::TarAxis event::ObjectCamera::GetTarAxis() const
{
	return TarAxis;
}

float event::ObjectCamera::GetRoll() const
{
	return Camera->GetRoll();
}

float event::ObjectCamera::GetFov() const
{
	return Camera->GetFov();
}

const char* event::ObjectCamera::GetCutName() const
{
	return CutName;
}

event::Camera* event::ObjectCamera::GetCamera() const
{
	return Camera;
}
