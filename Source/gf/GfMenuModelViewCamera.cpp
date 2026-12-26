#include "GfMenuModelViewCamera.h"

GfMenuModelViewCamera::GfMenuModelViewCamera(const mm::Vec3& InPosition, const mm::Vec3& InRotation)
	: fw::Camera(GfMem_Program)
{
	Position = InPosition;
	Rotation = InRotation;

	UpdateLookAt();
}

GfMenuModelViewCamera::~GfMenuModelViewCamera()
{
}

void GfMenuModelViewCamera::UpdateLookAt()
{
	SetLookAt(Position, Position + mm::Quat::Rotate(mm::Quat::YawPitchRoll(Rotation), mm::Vec3::UnitZ), 0.0f);
}

void GfMenuModelViewCamera::SetPosition(const mm::Vec3& InPosition)
{
	Position = InPosition;

	UpdateLookAt();
}

void GfMenuModelViewCamera::SetYaw(float InYaw)
{
	Rotation.Y = InYaw;

	UpdateLookAt();
}

const mm::Vec3& GfMenuModelViewCamera::GetPosition() const
{
	return Position;
}

const mm::Vec3& GfMenuModelViewCamera::GetRotation() const
{
	return Rotation;
}
