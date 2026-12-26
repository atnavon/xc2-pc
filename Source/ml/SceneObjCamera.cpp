#include "SceneObjCamera.h"

#include "DeviceGraphics.h"
#include "Scene.h"
#include "SceneObjPool.h"

ml::SceneObjCamera* ml::SceneObjCamera::Create(ml::Scene* InScene, uint8 InViewIndex)
{
	if (not InScene->GetObjPool().CanInsert(ml::SceneObjType_Camera))
	{
		return nullptr;
	}

	ml::SceneObjCamera* Camera = mm::New<ml::SceneObjCamera>(MM_TAG_ALLOC(InScene->GetMemHandle()), InScene, InViewIndex);

	Camera->SetDefaults();

	InScene->GetObjPool().Insert(Camera);

	return Camera;
}

ml::SceneObjCamera::SceneObjCamera(ml::Scene* InScene, uint8 InViewIndex)
	: ml::SceneObj(InScene, ml::SceneObjType_Camera)
{
	ViewIndex = InViewIndex;

	ml::SceneObjCameraRenderInfo& RenderInfo = RenderInfos.Next();

	RenderInfo.Fov = 40.0f;
	RenderInfo.TanHalfFovRcp = 1.0f;
	RenderInfo.Near = 0.1f;
	RenderInfo.Far = 80000.0f;
	RenderInfo.Left = 0.0f;
	RenderInfo.Right = 0.0f;
	RenderInfo.Bottom = 0.0f;
	RenderInfo.Top = 0.0f;
	RenderInfo.TargetDistance = 4.0f;
	RenderInfo.TargetPosition = mm::Vec3::Zero;
	RenderInfo.ScreenWidth = ml::DeviceGraphics::GetScreenWidth();
	RenderInfo.ScreenHeight = ml::DeviceGraphics::GetScreenHeight();
	RenderInfo.AspectRatio = mm::Math::FDiv(RenderInfo.ScreenWidth, RenderInfo.ScreenHeight);
	RenderInfo.Transform.Clear();
	RenderInfo.Transform.SetZUp(true);

	UpdateViewMatrix(false);

	RenderInfos.SetCopyOnSwap(true);
}

void ml::SceneObjCamera::Update()
{
	uint32 Width = ml::DeviceGraphics::GetScreenWidth();
	uint32 Height = ml::DeviceGraphics::GetScreenHeight();

	SetScreenSize(Width, Height);
}

uint8 ml::SceneObjCamera::GetViewIndex()
{
	return ViewIndex;
}

void ml::SceneObjCamera::SetDefaults()
{
	SetLookAt(mm::Vec3(0.0f, 5.0f, 20.0f), mm::Vec3::Zero, 0.0f);

	RenderInfos.Next().Fov = 40.0f;

	UpdateViewMatrix(false);
}

void ml::SceneObjCamera::SetFov(float InFov)
{
	ml::SceneObjCameraRenderInfo& RenderInfo = RenderInfos.Next();

	RenderInfo.Fov = InFov;
	UpdateViewMatrix(false);
}

void ml::SceneObjCamera::SetNearFar(float InNear, float InFar)
{
	ml::SceneObjCameraRenderInfo& RenderInfo = RenderInfos.Next();

	RenderInfo.Near = InNear;
	RenderInfo.Far = InFar;
	UpdateFovNearFar();
}

void ml::SceneObjCamera::SetLookAt(const mm::Vec3& InEye, const mm::Vec3& InAt, float InRoll)
{
	ml::SceneObjCameraRenderInfo& RenderInfo = RenderInfos.Next();

	RenderInfo.Transform.SetTranslation(InEye);

	mm::Vec3 EyeToTarget;

	if (mm::Vec3::IsNearlyEqual(InEye, InAt))
	{
		EyeToTarget = mm::Vec3::UnitZ;
		RenderInfo.TargetPosition = InEye + EyeToTarget;
	}
	else
	{
		EyeToTarget = InAt - InEye;
		RenderInfo.TargetPosition = InAt;
	}

	RenderInfo.TargetDistance = mm::Vec3::Distance(InEye, RenderInfo.TargetPosition);

	float Pitch = mm::Math::ATan2(EyeToTarget.Y, mm::Vec3::LengthXZ(EyeToTarget));
	float Yaw = -mm::Math::ATan2(EyeToTarget.X, -EyeToTarget.Z);

	RenderInfo.Transform.SetRotation(mm::Vec3(Pitch, Yaw, InRoll));

	UpdateViewMatrix(true);
}

void ml::SceneObjCamera::SetViewMatrix(const mm::Mat44& InViewMatrix)
{
	ml::SceneObjCameraRenderInfo& RenderInfo = RenderInfos.Next();

	RenderInfo.Transform.SetMatrix(mm::Mat44::Invert(InViewMatrix));

	UpdateViewMatrix(false);
}

void ml::SceneObjCamera::SetPosition(const mm::Vec3& InPosition)
{
	ml::SceneObjCameraRenderInfo& RenderInfo = RenderInfos.Next();

	RenderInfo.TargetDistance = mm::Vec3::Distance(RenderInfo.TargetPosition, InPosition);
	RenderInfo.Transform.SetTranslation(InPosition);

	UpdateViewMatrix(true);
}

void ml::SceneObjCamera::SetRotation(const mm::Vec3& InRotation)
{
	ml::SceneObjCameraRenderInfo& RenderInfo = RenderInfos.Next();

	RenderInfo.Transform.SetRotation(InRotation);

	UpdateViewMatrix(false);
}

void ml::SceneObjCamera::SetDistance(float InDistance)
{
	ml::SceneObjCameraRenderInfo& RenderInfo = RenderInfos.Next();

	RenderInfo.TargetDistance = InDistance;
	RenderInfo.Transform.SetTranslation(RenderInfo.TargetPosition + mm::Mat44::TransformDir(RenderInfo.Transform.GetMatrix(), mm::Vec3::UnitZ * InDistance));

	UpdateViewMatrix(true);
}

void ml::SceneObjCamera::SetScreenSize(uint32 InWidth, uint32 InHeight)
{
	ml::SceneObjCameraRenderInfo& RenderInfo = RenderInfos.Next();

	if (RenderInfo.ScreenWidth == InWidth and RenderInfo.ScreenHeight == InHeight)
	{
		return;
	}

	RenderInfo.ScreenWidth = InWidth;
	RenderInfo.ScreenHeight = InHeight;

	if (InWidth != 0 and InHeight != 0)
	{
		RenderInfo.AspectRatio = mm::Math::FDiv(InWidth, InHeight);
	}
	else
	{
		RenderInfo.AspectRatio = 1.0f;
	}

	UpdateViewMatrix(false);
}

void ml::SceneObjCamera::UpdateFovNearFar()
{
	ml::SceneObjCameraRenderInfo& RenderInfo = RenderInfos.Next();

	RenderInfo.TanHalfFovRcp = 1.0f / mm::Math::Tan(mm::Math::DegToRad(RenderInfo.Fov) * 0.5f);

	float HalfWidth = RenderInfo.Near / RenderInfo.TanHalfFovRcp;

	RenderInfo.Left = -HalfWidth;
	RenderInfo.Right = HalfWidth;
	RenderInfo.Bottom = -HalfWidth * RenderInfo.AspectRatio;
	RenderInfo.Top = HalfWidth * RenderInfo.AspectRatio;
}

void ml::SceneObjCamera::UpdateViewMatrix(bool bInSkipUpdateTarget)
{
	UpdateFovNearFar();

	ml::SceneObjCameraRenderInfo& RenderInfo = RenderInfos.Next();

	RenderInfo.Transform.Update();
	RenderInfo.ProjMatrix = mm::Mat44::Perspective(mm::Math::DegToRad(RenderInfo.Fov), RenderInfo.AspectRatio, RenderInfo.Near, RenderInfo.Far);
	RenderInfo.DeviceMatrix.S.X = (RenderInfo.Near + RenderInfo.Near) / (RenderInfo.Right - RenderInfo.Left);
	RenderInfo.DeviceMatrix.S.Y = 0.0f;
	RenderInfo.DeviceMatrix.S.Z = 0.0f;
	RenderInfo.DeviceMatrix.S.W = 0.0f;
	RenderInfo.DeviceMatrix.U.X = 0.0f;
	RenderInfo.DeviceMatrix.U.Y = (RenderInfo.Near + RenderInfo.Near) / (RenderInfo.Top - RenderInfo.Bottom);
	RenderInfo.DeviceMatrix.U.Z = 0.0f;
	RenderInfo.DeviceMatrix.U.W = 0.0f;
	RenderInfo.DeviceMatrix.F.X = -(RenderInfo.Left + RenderInfo.Right) / (RenderInfo.Right - RenderInfo.Left);
	RenderInfo.DeviceMatrix.F.Y = -(RenderInfo.Top + RenderInfo.Bottom) / (RenderInfo.Top - RenderInfo.Bottom);
	RenderInfo.DeviceMatrix.F.Z = RenderInfo.Near / (RenderInfo.Far - RenderInfo.Near);
	RenderInfo.DeviceMatrix.F.W = 1.0f;
	RenderInfo.DeviceMatrix.O.X = 0.0f;
	RenderInfo.DeviceMatrix.O.Y = 0.0f;
	RenderInfo.DeviceMatrix.O.Z = -(RenderInfo.Near * RenderInfo.Far) / (RenderInfo.Far - RenderInfo.Near);
	RenderInfo.DeviceMatrix.O.W = 0.0f;

	if (not bInSkipUpdateTarget)
	{
		RenderInfo.TargetPosition = RenderInfo.Transform.GetPosition() - mm::Quat::Rotate(RenderInfo.Transform.GetQuat(), mm::Vec3::UnitZ * RenderInfo.TargetDistance);
	}
}

const ml::SceneObjCameraRenderInfo& ml::SceneObjCamera::GetRenderInfo(bool bInNext) const
{
	if (bInNext)
	{
		return RenderInfos.Next();
	}
	else
	{
		return RenderInfos.Current();
	}
}

bool ml::SceneObjCamera::Project(mm::Vec2& OutScreenPos, const mm::Vec3& InWorldPos, bool bInNext) const
{
	const ml::SceneObjCameraRenderInfo& RenderInfo = GetRenderInfo(bInNext);

	mm::Vec3 ViewPos = mm::Mat44::TransformPos(RenderInfo.Transform.GetInvMatrix(), InWorldPos);

	if (mm::Math::Abs(ViewPos.Z) < 0.000001f)
	{
		return false;
	}

	mm::Vec3 DevicePos = ViewToDevice(ViewPos, bInNext);

	OutScreenPos.X = (1.0f - (DevicePos.X / RenderInfo.AspectRatio)) * (RenderInfo.ScreenWidth * 0.5f);
	OutScreenPos.Y = (1.0f + (DevicePos.Y * RenderInfo.AspectRatio)) * (RenderInfo.ScreenHeight * 0.5f);

	return ViewPos.Z < -RenderInfo.Near;
}

void ml::SceneObjCamera::Unproject(mm::Vec3& OutWorldPos, mm::Vec3& OutWorldVec, const mm::Vec2& InScreenPos, bool bInNext) const
{
	const ml::SceneObjCameraRenderInfo& RenderInfo = GetRenderInfo(bInNext);

	mm::Vec3 DevicePos = ViewToDevice(-mm::Vec3::UnitZ * RenderInfo.TargetDistance, bInNext);

	DevicePos.X -= mm::Math::FDiv(InScreenPos.X - (RenderInfo.ScreenWidth / 2), RenderInfo.ScreenWidth) * 2.0f * RenderInfo.AspectRatio;
	DevicePos.Y += mm::Math::FDiv(InScreenPos.Y - (RenderInfo.ScreenHeight / 2), RenderInfo.ScreenHeight) * 2.0f / RenderInfo.AspectRatio;

	mm::Vec3 ViewPos = DeviceToView(DevicePos, bInNext);

	OutWorldPos = RenderInfo.Transform.GetPosition();
	OutWorldVec = mm::Mat44::TransformPos(RenderInfo.Transform.GetMatrix(), ViewPos) - RenderInfo.Transform.GetPosition();
}

mm::Vec3 ml::SceneObjCamera::ViewToDevice(const mm::Vec3& InView, bool bInNext) const
{
	const ml::SceneObjCameraRenderInfo& RenderInfo = GetRenderInfo(bInNext);
	mm::Vec3 Device;

	Device.X = (RenderInfo.DeviceMatrix.S.X * (InView.X / InView.Z)) - RenderInfo.DeviceMatrix.F.X;
	Device.Y = (RenderInfo.DeviceMatrix.U.Y * (InView.Y / InView.Z)) - RenderInfo.DeviceMatrix.F.Y;
	Device.Z = (-RenderInfo.DeviceMatrix.O.Z / InView.Z) - RenderInfo.DeviceMatrix.F.Z;

	return Device;
}

mm::Vec3 ml::SceneObjCamera::DeviceToView(const mm::Vec3& InDevice, bool bInNext) const
{
	const ml::SceneObjCameraRenderInfo& RenderInfo = GetRenderInfo(bInNext);
	mm::Vec3 View;

	View.X = ((InDevice.X + RenderInfo.DeviceMatrix.F.X) / RenderInfo.DeviceMatrix.S.X) * (-RenderInfo.DeviceMatrix.O.Z / (InDevice.Z + RenderInfo.DeviceMatrix.F.Z));
	View.Y = ((InDevice.Y + RenderInfo.DeviceMatrix.F.Y) / RenderInfo.DeviceMatrix.U.Y) * (-RenderInfo.DeviceMatrix.O.Z / (InDevice.Z + RenderInfo.DeviceMatrix.F.Z));
	View.Z = -RenderInfo.DeviceMatrix.O.Z / (InDevice.Z + RenderInfo.DeviceMatrix.F.Z);

	return View;
}
