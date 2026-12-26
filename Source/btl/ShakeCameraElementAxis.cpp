#include "ShakeCameraElementAxis.h"

#include "Utility.h"

btl::ShakeCameraElementAxis::ShakeCameraElementAxis(const btl::ShakeCameraAxisParams& InParams)
	: btl::ShakeCameraElement(InParams)
{
	AxisType = InParams.AxisType;
	Axis = InParams.Axis;
	Count = InParams.Count;
	FadeCount = InParams.FadeCount;
	bBidirectional = InParams.bBidirectional;
}

btl::ShakeCameraElementAxis::~ShakeCameraElementAxis()
{
}

bool btl::ShakeCameraElementAxis::Update(float InDeltaTime)
{
	if (not ProgressShakeCounter(InDeltaTime))
	{
		return false;
	}

	Counter++;

	if (Counter < Count)
	{
		return false;
	}

	if (not bFading and FadeCount > 0)
	{
		bFading = true;
		Counter = 0;
		Count = FadeCount;

		return false;
	}

	return true;
}

void btl::ShakeCameraElementAxis::CalcShift(const mm::Vec3& InEye, const mm::Vec3& InAt, mm::Vec3& OutEyeShift, mm::Vec3& OutAtShift)
{
	float ShakeAlpha = (ShakeElapsed / ShakeDuration) * MM_PI2;

	if (bBidirectional)
	{
		ShakeAlpha = mm::Math::Sin(ShakeAlpha);
	}
	else
	{
		ShakeAlpha = (1.0f - mm::Math::Cos(ShakeAlpha)) * 0.5f;
	}

	ShakeAlpha *= ShakeStrength;

	if (bFading)
	{
		ShakeAlpha *= 1.0f - mm::Math::Pow((ShakeElapsed + (ShakeDuration * Counter)) / (ShakeDuration * FadeCount), 0.75f);
	}

	if (AxisType != btl::ShakeCameraAxisType_Custom)
	{
		mm::Vec3 Forward = btl::Utility::Normalized(InEye - InAt);

		if (mm::OneOf(AxisType, btl::ShakeCameraAxisType_Z, btl::ShakeCameraAxisType_ZNeg))
		{
			Axis = Forward;
		}
		else
		{
			mm::Vec3 Side = btl::Utility::Normalized(mm::Vec3::Cross(mm::Vec3::UnitY, Forward));

			if (mm::OneOf(AxisType, btl::ShakeCameraAxisType_Y, btl::ShakeCameraAxisType_YNeg))
			{
				Axis = mm::Vec3::Cross(Forward, Side);
			}
			else
			{
				Axis = Side;
			}
		}

		switch (AxisType)
		{
			case btl::ShakeCameraAxisType_XNeg:
			case btl::ShakeCameraAxisType_YNeg:
			case btl::ShakeCameraAxisType_ZNeg:
				Axis = -Axis;
				break;
		}
	}

	if (Type == btl::ShakeCameraType_Translation)
	{
		mm::Vec3 Offset = Axis * ShakeAlpha;

		OutEyeShift = Offset;
		OutAtShift = Offset;
	}
	else if (Type == btl::ShakeCameraType_Rotation)
	{
		OutEyeShift = mm::Vec3::Zero;

		float LookDistance;
		mm::Vec3 LookDir = mm::Vec3::Normalize(InAt - InEye, LookDistance);

		btl::Utility::TurnDirectionAngle(LookDir, Axis, ShakeAlpha, true);

		OutAtShift = InEye + (LookDir * LookDistance) - InAt;
	}
	else
	{
		OutEyeShift = mm::Vec3::Zero;
		OutAtShift = mm::Vec3::Zero;
	}
}
