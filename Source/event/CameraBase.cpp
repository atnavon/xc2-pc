#include "CameraBase.h"

float event::CameraBase::FocalToFov(float InFov)
{
	return mm::Math::RadToDeg(mm::Math::ATan(25.39f / (InFov * 2.0f)) * 2.0f);
}

float event::CameraBase::FovToFocal(float InFocal)
{
	return 25.39f / (mm::Math::Tan(mm::Math::DegToRad(InFocal) * 0.5f) * 2.0f);
}

event::CameraBase::CameraBase(bool bInFocal)
{
	bFocal = bInFocal;
}

event::CameraBase::~CameraBase()
{
}

void event::CameraBase::Update(const event::FrameInfo& InFrameInfo)
{
}

void event::CameraBase::Tail()
{
}

void event::CameraBase::SetPosition(const mm::Vec3& InPosition)
{
	Position = InPosition;
}

void event::CameraBase::SetTarget(const mm::Vec3& InTarget)
{
	Target = InTarget;
}

void event::CameraBase::SetRoll(float InRoll)
{
	Roll = InRoll;
}

void event::CameraBase::SetFov(float InFov)
{
	Fov = InFov;
}

void event::CameraBase::SetNear(float InNear)
{
	Near = InNear;
}

void event::CameraBase::SetFar(float InFar)
{
	Far = InFar;
}

void event::CameraBase::SetFocal(bool bInFocal)
{
	bFocal = bInFocal;
}

mm::Vec3 event::CameraBase::GetPosition() const
{
	return Position;
}

mm::Vec3 event::CameraBase::GetTarget() const
{
	return Target;
}

float event::CameraBase::GetRoll() const
{
	return Roll;
}

float event::CameraBase::GetFov() const
{
	return Fov;
}

float event::CameraBase::GetNear() const
{
	return Near;
}

float event::CameraBase::GetFar() const
{
	return Far;
}

bool event::CameraBase::IsFocal() const
{
	return bFocal;
}
