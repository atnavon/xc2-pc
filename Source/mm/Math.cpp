#include "Math.h"

float mm::Math::Bezier(float InPoint0, float InPoint1, float InPoint2, float InPoint3, float InTime)
{
	float Point01 = Lerp(InPoint0, InPoint1, InTime);
	float Point12 = Lerp(InPoint1, InPoint2, InTime);
	float Point23 = Lerp(InPoint2, InPoint3, InTime);
	float Point012 = Lerp(Point01, Point12, InTime);
	float Point123 = Lerp(Point12, Point23, InTime);

	return Lerp(Point012, Point123, InTime);
}

float mm::Math::HermitePoints(float InPoint0, float InPoint1, float InPointBefore0, float InPointAfter1, float InTime)
{
	return HermiteSlope(InPoint0, InPoint1, (InPoint1 - InPointBefore0) * 0.5f, (InPointAfter1 - InPoint0) * 0.5f, InTime);
}

float mm::Math::HermitePoints(float InPoint0, float InPoint1, float InPointBefore0, float InPointAfter1, float InTime0, float InTime1, float InTime)
{
	return HermiteSlope(InPoint0, InPoint1, (InPoint1 - InPointBefore0) * 0.5f, (InPointAfter1 - InPoint0) * 0.5f, InTime0, InTime1, InTime);
}

float mm::Math::HermiteSlope(float InPoint0, float InPoint1, float InSlope0, float InSlope1, float InTime)
{
	return HermiteSlope(InPoint0, InPoint1, InSlope0, InSlope1, 0.0f, 1.0f, InTime);
}

float mm::Math::HermiteSlope(float InPoint0, float InPoint1, float InSlope0, float InSlope1, float InTime0, float InTime1, float InTime)
{
	float T = (InTime - InTime0) / (InTime1 - InTime0);
	float T2 = T * T;
	float T3 = T * T * T;

	return (InSlope1 * (T3 - T2)) + ((InPoint1 * ((T2 * 3.0f) - (T3 + T3))) + ((InSlope0 * (T + (T3 - (T2 + T2)))) + (InPoint0 * ((T3 + T3) - (T2 * 3.0f) + 1.0f))));
}

void __vectorcall mm::Math::GetBoxCornersSize(mm::Vec3* OutCorners, mm::Vec3 InSize)
{
	OutCorners[0] = mm::Vec3(-InSize.X, -InSize.Y, -InSize.Z);
	OutCorners[1] = mm::Vec3(-InSize.X, -InSize.Y, +InSize.Z);
	OutCorners[2] = mm::Vec3(+InSize.X, -InSize.Y, -InSize.Z);
	OutCorners[3] = mm::Vec3(+InSize.X, -InSize.Y, +InSize.Z);
	OutCorners[4] = mm::Vec3(-InSize.X, +InSize.Y, -InSize.Z);
	OutCorners[5] = mm::Vec3(-InSize.X, +InSize.Y, +InSize.Z);
	OutCorners[6] = mm::Vec3(+InSize.X, +InSize.Y, -InSize.Z);
	OutCorners[7] = mm::Vec3(+InSize.X, +InSize.Y, +InSize.Z);
}

void __vectorcall mm::Math::GetBoxCornersCenterSize(mm::Vec3* OutCorners, mm::Vec3 InCenter, mm::Vec3 InSize)
{
	OutCorners[0] = InCenter + mm::Vec3(-InSize.X, -InSize.Y, -InSize.Z);
	OutCorners[1] = InCenter + mm::Vec3(-InSize.X, -InSize.Y, +InSize.Z);
	OutCorners[2] = InCenter + mm::Vec3(+InSize.X, -InSize.Y, -InSize.Z);
	OutCorners[3] = InCenter + mm::Vec3(+InSize.X, -InSize.Y, +InSize.Z);
	OutCorners[4] = InCenter + mm::Vec3(-InSize.X, +InSize.Y, -InSize.Z);
	OutCorners[5] = InCenter + mm::Vec3(-InSize.X, +InSize.Y, +InSize.Z);
	OutCorners[6] = InCenter + mm::Vec3(+InSize.X, +InSize.Y, -InSize.Z);
	OutCorners[7] = InCenter + mm::Vec3(+InSize.X, +InSize.Y, +InSize.Z);
}

void __vectorcall mm::Math::GetBoxCornersMinMax(mm::Vec3* OutCorners, mm::Vec3 InMin, mm::Vec3 InMax)
{
	OutCorners[0] = mm::Vec3(InMin.X, InMin.Y, InMin.Z);
	OutCorners[1] = mm::Vec3(InMin.X, InMin.Y, InMax.Z);
	OutCorners[2] = mm::Vec3(InMax.X, InMin.Y, InMin.Z);
	OutCorners[3] = mm::Vec3(InMax.X, InMin.Y, InMax.Z);
	OutCorners[4] = mm::Vec3(InMin.X, InMax.Y, InMin.Z);
	OutCorners[5] = mm::Vec3(InMin.X, InMax.Y, InMax.Z);
	OutCorners[6] = mm::Vec3(InMax.X, InMax.Y, InMin.Z);
	OutCorners[7] = mm::Vec3(InMax.X, InMax.Y, InMax.Z);
}

void __vectorcall mm::Math::ClosestPointLinePoint(mm::Vec3& OutPoint, mm::Vec3 InLineStart, mm::Vec3 InLineEnd, mm::Vec3 InPoint)
{
	mm::Vec3 LineVector = InLineEnd - InLineStart;
	mm::Vec3 PointVector = InPoint - InLineStart;
	float Length = mm::Math::Sat(mm::Vec3::Dot(LineVector, PointVector) / mm::Vec3::Dot(LineVector, LineVector));

	OutPoint = InLineStart + LineVector * Length;
}

void __vectorcall mm::Math::ClosestPointsLineLine(mm::Vec3& OutPoint1, mm::Vec3& OutPoint2, mm::Vec3 InLine1Start, mm::Vec3 InLine1End, mm::Vec3 InLine2Start, mm::Vec3 InLine2End)
{
	mm::Vec3 Line1Vector(InLine1End - InLine1Start);
	mm::Vec3 Line2Vector(InLine2End - InLine2Start);
	mm::Vec3 Line12Vector(InLine1Start - InLine2Start);

	float Dot11 = mm::Vec3::Dot(Line1Vector, Line1Vector);
	float Dot12 = mm::Vec3::Dot(Line1Vector, Line2Vector);
	float Dot13 = mm::Vec3::Dot(Line1Vector, Line12Vector);
	float Dot22 = mm::Vec3::Dot(Line2Vector, Line2Vector);
	float Dot23 = mm::Vec3::Dot(Line2Vector, Line12Vector);
	float D = Dot11 * Dot22 - Dot12 * Dot12;
	float D1 = D;
	float D2 = D;
	float N1;
	float N2;

	if (D < MM_SMALL_FLOAT)
	{
		N1 = 0.0f;
		D1 = 1.0f;
		N2 = Dot23;
		D2 = Dot22;
	}
	else
	{
		N1 = (Dot12 * Dot23 - Dot22 * Dot13);
		N2 = (Dot11 * Dot23 - Dot12 * Dot13);

		if (N1 < 0.0f)
		{
			N1 = 0.0f;
			N2 = Dot23;
			D2 = Dot22;
		}
		else if (N1 > D1)
		{
			N1 = D1;
			N2 = Dot23 + Dot12;
			D2 = Dot22;
		}
	}

	if (N2 < 0.0f)
	{
		N2 = 0.0f;

		if (-Dot13 < 0.0f)
		{
			N1 = 0.0f;
		}
		else if (-Dot13 > Dot11)
		{
			N1 = D1;
		}
		else
		{
			N1 = -Dot13;
			D1 = Dot11;
		}
	}
	else if (N2 > D2)
	{
		N2 = D2;

		if ((-Dot13 + Dot12) < 0.0f)
		{
			N1 = 0.0f;
		}
		else if ((-Dot13 + Dot12) > Dot11)
		{
			N1 = D1;
		}
		else
		{
			N1 = (-Dot13 + Dot12);
			D1 = Dot11;
		}
	}

	float T1 = (Abs(N1) < MM_SMALL_FLOAT ? 0.0f : N1 / D1);
	float T2 = (Abs(N2) < MM_SMALL_FLOAT ? 0.0f : N2 / D2);

	OutPoint1 = InLine1Start + Line1Vector * T1;
	OutPoint2 = InLine2Start + Line2Vector * T2;
}

bool __vectorcall mm::Math::TestCapsuleSphere(mm::Vec3 InCapsuleStart, mm::Vec3 InCapsuleEnd, float InCapsuleRadius, mm::Vec3 InSphereCenter, float InSphereRadius)
{
	mm::Vec3 ClosestPoint;

	ClosestPointLinePoint(ClosestPoint, InCapsuleStart, InCapsuleEnd, InSphereCenter);

	return mm::Vec3::DistanceSqr(ClosestPoint, InSphereCenter) <= Sqr(InCapsuleRadius + InSphereRadius);
}

bool __vectorcall mm::Math::TestCapsuleCapsule(mm::Vec3 InCapsuleStart1, mm::Vec3 InCapsuleEnd1, float InCapsuleRadius1, mm::Vec3 InCapsuleStart2, mm::Vec3 InCapsuleEnd2, float InCapsuleRadius2)
{
	mm::Vec3 ClosestPoint1;
	mm::Vec3 ClosestPoint2;

	ClosestPointsLineLine(ClosestPoint1, ClosestPoint2, InCapsuleStart1, InCapsuleEnd1, InCapsuleStart2, InCapsuleEnd2);

	return mm::Vec3::DistanceSqr(ClosestPoint1, ClosestPoint2) <= Sqr(InCapsuleRadius1 + InCapsuleRadius2);
}
