#include "DrCalcFrustumLineClipper.h"

#include "DrManager.h"

void ml::DrCalcFrustumLineClipper::SetParams(const mm::Mat44& InViewMatrix, float InFov, float InAspectRatio, const mm::Vec3& InCameraPos)
{
	static mm::Vec3 CornersProj[] =
	{
		mm::Vec3(-1.0f, -1.0f, 1.0f),
		mm::Vec3(1.0f, -1.0f, 1.0f),
		mm::Vec3(1.0f, 1.0f, 1.0f),
		mm::Vec3(-1.0f, 1.0f, 1.0f),
	};

	mm::Mat44 ViewProjMatrix = mm::Mat44::Mul(InViewMatrix, mm::Mat44::Perspective(InFov, InAspectRatio, 0.1f, 1000.0f));
	mm::Mat44 InvViewProjMatrix = mm::Mat44::Invert(ViewProjMatrix);
	mm::Vec3 CornerPoints[4];

	for (uint32 i = 0; i < 4; ++i)
	{
		CornerPoints[i] = mm::Mat44::TransformCoord(InvViewProjMatrix, CornersProj[i]);
	}

	CameraPos = InCameraPos;

	mm::Vec3 PlanePoints[4];

	for (uint32 i = 0; i < 4; ++i)
	{
		mm::Vec3 CornerPoint = CornerPoints[i];
		mm::Vec3 OtherCornerPoint = CornerPoints[(i + 1) % 4];

		PlanePoints[i] = (CameraPos + CornerPoint + OtherCornerPoint) / 3.0f;
		Planes[i] = mm::Plane(CameraPos, CornerPoint, OtherCornerPoint);
		CornerRays[i] = CornerPoint - CameraPos;
	}

	for (uint32 i = 0; i < 4; ++i)
	{
		CreateLineNormal(CornerNormals[i][0], CameraPos, CornerRays[i], PlanePoints[i]);
		CreateLineNormal(CornerNormals[i][1], CameraPos, CornerRays[(i + 1) % 4], PlanePoints[i]);
	}
}

void ml::DrCalcFrustumLineClipper::CreateLineNormal(mm::Vec3& OutNormal, const mm::Vec3& InStartPoint, const mm::Vec3& InVector, const mm::Vec3& InPlanePoint)
{
	float N = mm::Vec3::Dot(InVector, InPlanePoint - InStartPoint) / mm::Vec3::Dot(InVector, InVector);

	OutNormal = mm::Vec3::Normalize(InPlanePoint - (InStartPoint + (InVector * N)));
}

bool ml::DrCalcFrustumLineClipper::ClipTest(const mm::Vec3& InRayStart, const mm::Vec3& InRayDir, float InRayRadius, float InMaxDistance) const
{
	for (uint32 i = 0; i < 4; ++i)
	{
		float RayToPlaneCosAngle = mm::Plane::Dot(Planes[i], InRayDir);

		if (RayToPlaneCosAngle != 0.0f)
		{
			float Intersection = -mm::Plane::Distance(Planes[i], InRayStart) / RayToPlaneCosAngle;

			mm::Vec3 IntersectionPoint = InRayStart + InRayDir * Intersection;
			mm::Vec3 ViewToIntersection = IntersectionPoint - CameraPos;

			if (mm::Vec3::Dot(CornerNormals[i][0], ViewToIntersection) > -0.00001f and mm::Vec3::Dot(CornerNormals[i][1], ViewToIntersection) > -0.00001f)
			{
				return true;
			}
		}
	}

	float RayRadiusSqr = mm::Math::Sqr(InRayRadius);
	mm::Vec3 RayVec = InRayDir * InMaxDistance;

	for (uint32 i = 0; i < 4; ++i)
	{
		mm::Vec3 ShortestLineStart;
		mm::Vec3 ShortestLineEnd;

		mm::Math::ClosestPointsLineLine(ShortestLineStart, ShortestLineEnd, CameraPos, CameraPos + CornerRays[i], InRayStart, InRayStart + RayVec);

		if (mm::Vec3::LengthSqr(ShortestLineStart - ShortestLineEnd) <= RayRadiusSqr)
		{
			return true;
		}
	}

	return false;
}
