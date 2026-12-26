#include "GfScriptCamera.h"

#include "fw/Framework.h"

#include "mm/Quat.h"

void GfScriptCamera::Start(const mm::Vec3& InPosition, const mm::Vec3& InRotation, float InBlendDuration)
{
	if (This)
	{
		return;
	}

	GfScriptCamera* Camera = mm::New<GfScriptCamera>(MM_TAG_ALLOC(fw::Mem_Proc), InPosition, InRotation);

	Camera->Push(0, ml::FrameToTime(InBlendDuration));
}

void GfScriptCamera::End(float InBlendDuration)
{
	if (not This)
	{
		return;
	}

	if (This->IsEnabled())
	{
		This->Pop(0, ml::FrameToTime(InBlendDuration));
	}

	mm::SafeRelease(This);
}

void GfScriptCamera::Move(const mm::Vec3& InPosition, const mm::Vec3& InRotation, float InDuration)
{
	if (not This)
	{
		return;
	}

	This->Duration = InDuration;
	This->Elapsed = 0.0f;

	if (InDuration <= 0.0f)
	{
		This->Position = InPosition;
		This->Rotation = InRotation;
	}
	else
	{
		This->StartPosition = This->Position;
		This->StartRotation = This->Rotation;
		This->EndPosition = InPosition;
		This->EndRotation = InRotation;
	}
}

GfScriptCamera::GfScriptCamera(const mm::Vec3& InPosition, const mm::Vec3& InRotation)
	: fw::Camera(fw::Mem_Proc)
{
	StartPosition = InPosition;
	StartRotation = InRotation;
	EndPosition = InPosition;
	EndRotation = InRotation;
	Position = InPosition;
	Rotation = InRotation;

	SetFov(45.0f);
	SetClip(0.4f, 80000.0f);

	UpdateLookAt();
}

GfScriptCamera::~GfScriptCamera()
{
}

void GfScriptCamera::Update(const fw::UpdateInfo& InUpdateInfo)
{
	if (Duration > 0.0f)
	{
		float Alpha = Elapsed / Duration;

		Position = mm::Vec3::Lerp(StartPosition, EndPosition, Alpha);
		Rotation = mm::Vec3::Lerp(StartRotation, EndRotation, Alpha);
		Elapsed = mm::Math::Min(Elapsed + ml::TimeToFrame(InUpdateInfo.ElapsedGameTime), Duration);
	}

	UpdateLookAt();
}

void GfScriptCamera::UpdateLookAt()
{
	mm::Vec3 At = Position + mm::Quat::Rotate(mm::Quat::RollPitchYaw(mm::Vec3(Rotation.X, Rotation.Y, 0.0f)), mm::Vec3::UnitZ);

	SetLookAt(Position, At, Rotation.Z);
}
