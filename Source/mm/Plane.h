#pragma once

#include "mm.h"

#include "Vec3.h"

MM_NAMESPACE(mm)

struct alignas(16) Plane
{
	static const mm::Plane Zero;
	static const mm::Plane UnitX;
	static const mm::Plane UnitY;
	static const mm::Plane UnitZ;

	union
	{
		struct
		{
			float X;
			float Y;
			float Z;
			float D;
		};
		float P[4];
		DirectX::XMVECTOR XP;
	};

	MM_FORCEINLINE Plane()
	{
	}

	MM_FORCEINLINE Plane(DirectX::FXMVECTOR InXP)
		: XP(InXP)
	{
	}

	MM_FORCEINLINE Plane(const mm::Vec3& InP1, const mm::Vec3& InP2, const mm::Vec3& InP3)
		: XP(DirectX::XMPlaneFromPoints(InP1.XV, InP2.XV, InP3.XV))
	{
	}

	MM_FORCEINLINE Plane(const mm::Vec3& InPoint, const mm::Vec3& InNormal)
		: XP(DirectX::XMPlaneFromPointNormal(InPoint.XV, InNormal.XV))
	{
	}

	MM_FORCEINLINE Plane(const mm::Vec3& InNormal, float InDistance)
		: XP(DirectX::XMVectorSetW(InNormal.XV, InDistance))
	{
	}

	MM_NODISCARD MM_FORCEINLINE bool __vectorcall operator ==(const mm::Plane& InPlane) const
	{
		return DirectX::XMPlaneEqual(XP, InPlane.XP);
	}

	MM_NODISCARD MM_FORCEINLINE bool __vectorcall operator !=(const mm::Plane& InPlane) const
	{
		return DirectX::XMPlaneNotEqual(XP, InPlane.XP);
	}

	MM_NODISCARD MM_FORCEINLINE static float __vectorcall Distance(const mm::Plane& InPlane, const mm::Vec3& InVec)
	{
		return DirectX::XMVectorGetX(DirectX::XMPlaneDotCoord(InPlane.XP, InVec.XV));
	}

	MM_NODISCARD MM_FORCEINLINE static float __vectorcall Dot(const mm::Plane& InPlane, const mm::Vec3& InVec)
	{
		return DirectX::XMVectorGetX(DirectX::XMPlaneDotNormal(InPlane.XP, InVec.XV));
	}

	MM_NODISCARD MM_FORCEINLINE static mm::Vec3 GetPoint(const mm::Plane& InPlane)
	{
		return mm::Vec3(InPlane.XP) * -InPlane.D;
	}

	MM_NODISCARD MM_FORCEINLINE static mm::Vec3 GetNormal(const mm::Plane& InPlane)
	{
		return mm::Vec3(InPlane.XP);
	}
};

MM_NAMESPACE_END()
