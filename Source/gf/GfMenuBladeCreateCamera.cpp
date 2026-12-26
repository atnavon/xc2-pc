#include "GfMenuBladeCreateCamera.h"

#include "ui/Control.h"
#include "ui/ControlCurve.h"
#include "ui/Util.h"

GfMenuBladeCreateCamera::GfMenuBladeCreateCamera()
	: fw::Camera(GfMem_Program)
{
}

GfMenuBladeCreateCamera::~GfMenuBladeCreateCamera()
{
}

void GfMenuBladeCreateCamera::Update(const fw::UpdateInfo& InUpdateInfo)
{
	mm::Vec3 Position = DefaultPos;
	mm::Vec3 Rotation = DefaultRot;

	if (YawAnimElapsed != YawAnimDuration)
	{
		YawAnimElapsed += InUpdateInfo.ElapsedGameTime;

		if (YawAnimElapsed < YawAnimDuration)
		{
			Yaw = mm::Math::Lerp(YawAnimStart, YawAnimTarget, ui::Util::GetCurve(ui::CurveType_Sin90)->Calc(YawAnimElapsed, 0.0f, 1.0f, YawAnimDuration));
		}
		else
		{
			YawAnimElapsed = YawAnimDuration;
			Yaw = YawAnimTarget;
		}

		Yaw = mm::Math::NormalizeRotation(Yaw);
	}

	Position = mm::Quat::Rotate(mm::Quat::Yaw(Yaw + YawOffset), Position);
	Rotation.Y += Yaw + YawOffset;

	SetLookAt(Position, Position + mm::Quat::Rotate(mm::Quat::YawPitchRoll(Rotation), mm::Vec3::UnitZ), 0.0f);

	CurrentPos = Position;
	CurrentRot = Rotation;
}

void GfMenuBladeCreateCamera::SetDefault(const mm::Vec3& InPosition, const mm::Vec3& InRotation)
{
	DefaultPos = InPosition;
	DefaultRot = InRotation;
}

void GfMenuBladeCreateCamera::SetYaw(float InYaw, bool bInForward, float InDuration)
{
	if (bInForward)
	{
		if ((InYaw - Yaw) < 0.0f)
		{
			if ((InYaw + Yaw) < MM_PI2)
			{
				InYaw = MM_PI2 - InYaw;
			}
			else
			{
				InYaw = MM_PI2 + InYaw;
			}
		}
	}
	else
	{
		if ((InYaw - Yaw) > 0.0f)
		{
			InYaw = InYaw - MM_PI2;
		}
	}

	YawAnimTarget = InYaw;
	YawAnimDuration = InDuration;
	YawAnimElapsed = 0.0f;

	if (InDuration == 0.0f)
	{
		Yaw = YawAnimTarget;
	}

	YawAnimStart = Yaw;
}

void GfMenuBladeCreateCamera::SetYawOffset(float InOffset)
{
	YawOffset = InOffset;
}
