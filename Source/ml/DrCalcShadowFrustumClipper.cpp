#include "DrCalcShadowFrustumClipper.h"

void ml::DrCalcShadowFrustumClipper::SetMatrix(const mm::Mat44& InViewProjMatrix)
{
	mm::Vec3 Corners[] =
	{
		mm::Vec3(-1, -1, -1),
		mm::Vec3(+1, -1, -1),
		mm::Vec3(+1, +1, -1),
		mm::Vec3(-1, +1, -1),
		mm::Vec3(-1, -1, +1),
		mm::Vec3(+1, -1, +1),
		mm::Vec3(+1, +1, +1),
		mm::Vec3(-1, +1, +1),
	};

	mm::Mat44 InvViewProjMatrix = mm::Mat44::Invert(InViewProjMatrix);

	for (uint32 i = 0; i < mm::CountOf(Corners); ++i)
	{
		Corners[i] = mm::Mat44::TransformCoord(InvViewProjMatrix, Corners[i]);
	}

	static constexpr uint8 Indices[] =
	{
		5, 6, 1,
		0, 7, 4,
		1, 4, 5,
		6, 7, 2,
	};

	for (uint32 i = 0; i < mm::CountOf(Planes); ++i)
	{
		mm::Vec3 Point0 = Corners[Indices[i * 3 + 0]];
		mm::Vec3 Point1 = Corners[Indices[i * 3 + 1]];
		mm::Vec3 Point2 = Corners[Indices[i * 3 + 2]];

		Planes[i] = mm::Plane(Point0, Point1, Point2);
	}
}

bool ml::DrCalcShadowFrustumClipper::ClipTestSphere(const mm::Vec3& InCenter, float InRadius) const
{
	for (uint32 i = 0; i < mm::CountOf(Planes); ++i)
	{
		if (mm::Plane::Distance(Planes[i], InCenter) > InRadius)
		{
			return false;
		}
	}

	return true;
}

ml::DrCalcShadowClipType ml::DrCalcShadowFrustumClipper::ClipTestSphereEx(const mm::Vec3& InCenter, float InRadius) const
{
	ml::DrCalcShadowClipType ClipType = ml::DrCalcShadowClipType_Inside;

	for (uint32 i = 0; i < mm::CountOf(Planes); ++i)
	{
		float Distance = mm::Plane::Distance(Planes[i], InCenter);

		if (Distance > InRadius)
		{
			return ml::DrCalcShadowClipType_Outside;
		}

		if (Distance > -InRadius)
		{
			ClipType = ml::DrCalcShadowClipType_Intersect;
		}
	}

	return ClipType;
}

bool ml::DrCalcShadowFrustumClipper::ClipTestBox(const mm::Vec3& InCenter, const mm::Vec3& InSize) const
{
	mm::Vec3 Corners[8];

	mm::Math::GetBoxCornersCenterSize(Corners, InCenter, InSize);

	return ClipTestPoints(Corners, mm::CountOf(Corners));
}

bool ml::DrCalcShadowFrustumClipper::ClipTestPoints(const mm::Vec3* InPoints, uint32 InPointCount) const
{
	for (uint32 i = 0; i < mm::CountOf(Planes); ++i)
	{
		bool bAnyInside = false;

		for (uint32 j = 0; j < InPointCount; ++j)
		{
			if (mm::Plane::Distance(Planes[i], InPoints[j]) < 0.0f)
			{
				bAnyInside = true;

				break;
			}
		}

		if (not bAnyInside)
		{
			return false;
		}
	}

	return true;
}
