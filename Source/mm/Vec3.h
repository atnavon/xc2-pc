#pragma once

#include "mm.h"

#include "Vec2.h"

MM_NAMESPACE(mm)

struct alignas(16) Vec3
{
	static const mm::Vec3 Zero;
	static const mm::Vec3 One;
	static const mm::Vec3 Unit;
	static const mm::Vec3 UnitX;
	static const mm::Vec3 UnitY;
	static const mm::Vec3 UnitZ;

	union
	{
		struct
		{
			float X;
			float Y;
			float Z;
		};
		float V[3];
		DirectX::XMVECTOR XV;
	};

	MM_FORCEINLINE Vec3()
	{
	}

	MM_FORCEINLINE Vec3(DirectX::FXMVECTOR InXV)
		: XV(InXV)
	{
	}

	MM_FORCEINLINE Vec3(const DirectX::XMFLOAT3& InValue)
		: XV(DirectX::XMLoadFloat3(&InValue))
	{
	}

	MM_FORCEINLINE Vec3(const DirectX::XMFLOAT4& InValue)
		: XV(DirectX::XMLoadFloat4(&InValue))
	{
	}

	MM_FORCEINLINE explicit Vec3(float InValue)
		: XV(DirectX::XMVectorReplicate(InValue))
	{
	}

	MM_FORCEINLINE Vec3(float InX, float InY, float InZ)
		: XV(DirectX::XMVectorSet(InX, InY, InZ, 0.0f))
	{
	}

	MM_FORCEINLINE Vec3(mm::Vec2 InVec, float InZ)
		: XV(DirectX::XMVectorSet(InVec.X, InVec.Y, InZ, 0.0f))
	{
	}

	explicit Vec3(const mm::Vec4& InVec);

	MM_NODISCARD MM_FORCEINLINE mm::Vec3 __vectorcall operator+(mm::Vec3 InVec) const
	{
		return DirectX::XMVectorAdd(XV, InVec.XV);
	}

	MM_NODISCARD MM_FORCEINLINE mm::Vec3 __vectorcall operator-(mm::Vec3 InVec) const
	{
		return DirectX::XMVectorSubtract(XV, InVec.XV);
	}

	MM_NODISCARD MM_FORCEINLINE mm::Vec3 __vectorcall operator*(mm::Vec3 InVec) const
	{
		return DirectX::XMVectorMultiply(XV, InVec.XV);
	}

	MM_NODISCARD MM_FORCEINLINE mm::Vec3 __vectorcall operator*(float InScalar) const
	{
		return DirectX::XMVectorMultiply(XV, DirectX::XMVectorReplicate(InScalar));
	}

	MM_NODISCARD MM_FORCEINLINE mm::Vec3 __vectorcall operator/(mm::Vec3 InVec) const
	{
		return DirectX::XMVectorDivide(XV, InVec.XV);
	}

	MM_NODISCARD MM_FORCEINLINE mm::Vec3 __vectorcall operator/(float InScalar) const
	{
		return DirectX::XMVectorDivide(XV, DirectX::XMVectorReplicate(InScalar));
	}

	MM_FORCEINLINE void __vectorcall operator +=(mm::Vec3 InVec)
	{
		XV = DirectX::XMVectorAdd(XV, InVec.XV);
	}

	MM_FORCEINLINE void __vectorcall operator -=(mm::Vec3 InVec)
	{
		XV = DirectX::XMVectorSubtract(XV, InVec.XV);
	}

	MM_FORCEINLINE void __vectorcall operator *=(mm::Vec3 InVec)
	{
		XV = DirectX::XMVectorMultiply(XV, InVec.XV);
	}

	MM_FORCEINLINE void __vectorcall operator *=(float InScalar)
	{
		XV = DirectX::XMVectorMultiply(XV, DirectX::XMVectorReplicate(InScalar));
	}

	MM_FORCEINLINE void __vectorcall operator /=(mm::Vec3 InVec)
	{
		XV = DirectX::XMVectorDivide(XV, InVec.XV);
	}

	MM_FORCEINLINE void __vectorcall operator /=(float InScalar)
	{
		XV = DirectX::XMVectorDivide(XV, DirectX::XMVectorReplicate(InScalar));
	}

	MM_NODISCARD MM_FORCEINLINE mm::Vec3 __vectorcall operator-() const
	{
		return DirectX::XMVectorNegate(XV);
	}

	MM_NODISCARD MM_FORCEINLINE float& __vectorcall operator[](uint32 InIndex)
	{
		MM_ASSERT(InIndex < 3);

		return V[InIndex];
	}

	MM_NODISCARD MM_FORCEINLINE const float& __vectorcall operator[](uint32 InIndex) const
	{
		MM_ASSERT(InIndex < 3);

		return V[InIndex];
	}

	MM_NODISCARD MM_FORCEINLINE bool __vectorcall operator ==(mm::Vec3 InVec) const
	{
		return DirectX::XMVector3Equal(XV, InVec.XV);
	}

	MM_NODISCARD MM_FORCEINLINE bool __vectorcall operator !=(mm::Vec3 InVec) const
	{
		return DirectX::XMVector3NotEqual(XV, InVec.XV);
	}

	MM_NODISCARD MM_FORCEINLINE static mm::Vec3 __vectorcall Abs(mm::Vec3 InVec)
	{
		return DirectX::XMVectorAbs(InVec.XV);
	}

	MM_NODISCARD MM_FORCEINLINE static mm::Vec3 __vectorcall Min(mm::Vec3 InVecA, mm::Vec3 InVecB)
	{
		return DirectX::XMVectorMin(InVecA.XV, InVecB.XV);
	}

	MM_NODISCARD MM_FORCEINLINE static mm::Vec3 __vectorcall Max(mm::Vec3 InVecA, mm::Vec3 InVecB)
	{
		return DirectX::XMVectorMax(InVecA.XV, InVecB.XV);
	}

	MM_NODISCARD MM_FORCEINLINE static mm::Vec3 __vectorcall Clamp(mm::Vec3 InVec, mm::Vec3 InMin, mm::Vec3 InMax)
	{
		return DirectX::XMVectorClamp(InVec.XV, InMin.XV, InMax.XV);
	}

	MM_NODISCARD MM_FORCEINLINE static float __vectorcall Length(mm::Vec3 InVec)
	{
		return DirectX::XMVectorGetX(DirectX::XMVector3Length(InVec.XV));
	}

	MM_NODISCARD MM_FORCEINLINE static float __vectorcall LengthXZ(mm::Vec3 InVec)
	{
		return DirectX::XMVectorGetX(DirectX::XMVector2Length(DirectX::XMVectorSwizzle<0, 2, 0, 0>(InVec.XV)));
	}

	MM_NODISCARD MM_FORCEINLINE static float __vectorcall LengthSqr(mm::Vec3 InVec)
	{
		return DirectX::XMVectorGetX(DirectX::XMVector3LengthSq(InVec.XV));
	}

	MM_NODISCARD MM_FORCEINLINE static float __vectorcall LengthSqrXZ(mm::Vec3 InVec)
	{
		return DirectX::XMVectorGetX(DirectX::XMVector2LengthSq(DirectX::XMVectorSwizzle<0, 2, 0, 0>(InVec.XV)));
	}

	MM_NODISCARD MM_FORCEINLINE static float __vectorcall Distance(mm::Vec3 InVecA, mm::Vec3 InVecB)
	{
		return Length(InVecB - InVecA);
	}

	MM_NODISCARD MM_FORCEINLINE static float __vectorcall DistanceXZ(mm::Vec3 InVecA, mm::Vec3 InVecB)
	{
		return LengthXZ(InVecB - InVecA);
	}

	MM_NODISCARD MM_FORCEINLINE static float __vectorcall DistanceSqr(mm::Vec3 InVecA, mm::Vec3 InVecB)
	{
		return LengthSqr(InVecB - InVecA);
	}

	MM_NODISCARD MM_FORCEINLINE static float __vectorcall DistanceSqrXZ(mm::Vec3 InVecA, mm::Vec3 InVecB)
	{
		return LengthSqrXZ(InVecB - InVecA);
	}

	MM_NODISCARD MM_FORCEINLINE static mm::Vec3 __vectorcall Normalize(mm::Vec3 InVec)
	{
		return DirectX::XMVector3Normalize(InVec.XV);
	}

	MM_NODISCARD MM_FORCEINLINE static mm::Vec3 __vectorcall NormalizeXZ(mm::Vec3 InVec)
	{
		return Normalize(VecXZ(InVec));
	}

	MM_NODISCARD MM_FORCEINLINE static mm::Vec3 Normalize(const mm::Vec3& InVec, float& OutLength)
	{
		DirectX::XMVECTOR LengthVec = DirectX::XMVector3Length(InVec.XV);
		OutLength = DirectX::XMVectorGetX(LengthVec);

		if (OutLength > 0.0f)
		{
			return DirectX::XMVectorDivide(InVec.XV, LengthVec);
		}
		else
		{
			return mm::Vec3::Zero;
		}
	}

	MM_NODISCARD MM_FORCEINLINE static mm::Vec3 __vectorcall VecXZ(mm::Vec3 InVec)
	{
		return mm::Vec3(InVec.X, 0.0f, InVec.Z);
	}

	MM_NODISCARD MM_FORCEINLINE static mm::Vec3 __vectorcall Sign(mm::Vec3 InVec)
	{
		return mm::Vec3(mm::Math::Sign(InVec.X), mm::Math::Sign(InVec.Y), mm::Math::Sign(InVec.Z));
	}

	MM_NODISCARD MM_FORCEINLINE static mm::Vec3 __vectorcall NormalizeRotation(mm::Vec3 InVec)
	{
		return mm::Vec3(mm::Math::NormalizeRotation(InVec.X), mm::Math::NormalizeRotation(InVec.Y), mm::Math::NormalizeRotation(InVec.Z));
	}

	MM_NODISCARD MM_FORCEINLINE static mm::Vec3 __vectorcall Wrap(mm::Vec3 InVec, mm::Vec3 InMin, mm::Vec3 InMax)
	{
		return mm::Vec3(mm::Math::Fwrap(InVec.X, InMin.X, InMax.X), mm::Math::Fwrap(InVec.Y, InMin.Y, InMax.Y), mm::Math::Fwrap(InVec.Z, InMin.Z, InMax.Z));
	}

	MM_NODISCARD MM_FORCEINLINE static float __vectorcall Dot(mm::Vec3 InVecA, mm::Vec3 InVecB)
	{
		return DirectX::XMVectorGetX(DirectX::XMVector3Dot(InVecA.XV, InVecB.XV));
	}

	MM_NODISCARD MM_FORCEINLINE static mm::Vec3 __vectorcall Cross(mm::Vec3 InVecA, mm::Vec3 InVecB)
	{
		return DirectX::XMVector3Cross(InVecA.XV, InVecB.XV);
	}

	MM_NODISCARD MM_FORCEINLINE static mm::Vec3 __vectorcall Project(mm::Vec3 InVecA, mm::Vec3 InVecB)
	{
		return DirectX::XMVectorMultiply(DirectX::XMVector3Dot(InVecA.XV, InVecB.XV), InVecB.XV);
	}

	MM_NODISCARD MM_FORCEINLINE static mm::Vec3 __vectorcall ProjectOnPlane(mm::Vec3 InVecA, mm::Vec3 InVecB)
	{
		return DirectX::XMVectorSubtract(InVecA.XV, DirectX::XMVectorMultiply(DirectX::XMVector3Dot(InVecA.XV, InVecB.XV), InVecB.XV));
	}

	MM_NODISCARD MM_FORCEINLINE static mm::Vec3 __vectorcall Lerp(mm::Vec3 InVecA, mm::Vec3 InVecB, float InAlpha)
	{
		return DirectX::XMVectorLerp(InVecA.XV, InVecB.XV, InAlpha);
	}

	MM_NODISCARD MM_FORCEINLINE static mm::Vec3 __vectorcall LerpStable(mm::Vec3 InVecA, mm::Vec3 InVecB, float InAlpha)
	{
		return ((InVecA * (1.0f - InAlpha)) + (InVecB * InAlpha));
	}

	MM_NODISCARD MM_FORCEINLINE static float __vectorcall Angle(mm::Vec3 InVecA, mm::Vec3 InVecB)
	{
		return mm::Math::ACos(Dot(InVecA, InVecB));
	}

	MM_NODISCARD MM_FORCEINLINE static bool __vectorcall IsWithin(mm::Vec3 InVal, mm::Vec3 InMin, mm::Vec3 InMax, float InTolerance = 0.0f)
	{
		return AllGreaterEqualThan(InVal, InMin - mm::Vec3(InTolerance)) and AllLessEqualThan(InVal, InMax + mm::Vec3(InTolerance));
	}

	MM_NODISCARD MM_FORCEINLINE static bool __vectorcall IsOverlap(mm::Vec3 InVecMinA, mm::Vec3 InVecMaxA, mm::Vec3 InVecMinB, mm::Vec3 InVecMaxB)
	{
		return AllLessEqualThan(InVecMinA, InVecMaxB) and AllGreaterEqualThan(InVecMaxA, InVecMinB);
	}

	MM_NODISCARD MM_FORCEINLINE static bool __vectorcall IsInside(mm::Vec3 InVecMinA, mm::Vec3 InVecMaxA, mm::Vec3 InVecMinB, mm::Vec3 InVecMaxB)
	{
		return AllGreaterEqualThan(InVecMinA, InVecMinB) and AllLessEqualThan(InVecMaxA, InVecMaxB);
	}

	MM_NODISCARD MM_FORCEINLINE static bool __vectorcall IsOutside(mm::Vec3 InVecMinA, mm::Vec3 InVecMaxA, mm::Vec3 InVecMinB, mm::Vec3 InVecMaxB)
	{
		return AnyLessThan(InVecMaxA, InVecMinB) or AnyGreaterThan(InVecMinA, InVecMaxB);
	}

	MM_NODISCARD MM_FORCEINLINE static bool __vectorcall IsNearlyEqual(mm::Vec3 InVecA, mm::Vec3 InVecB, float InTolerance = MM_SMALL_FLOAT)
	{
		return mm::Math::IsNearlyEqual(InVecA.X, InVecB.X, InTolerance) and mm::Math::IsNearlyEqual(InVecA.Y, InVecB.Y, InTolerance) and mm::Math::IsNearlyEqual(InVecA.Z, InVecB.Z, InTolerance);
	}

	MM_NODISCARD MM_FORCEINLINE static bool __vectorcall IsNearlyZero(mm::Vec3 InVec, float InTolerance = MM_SMALL_FLOAT)
	{
		return mm::Math::IsNearlyZero(InVec.X, InTolerance) and mm::Math::IsNearlyZero(InVec.Y, InTolerance) and mm::Math::IsNearlyZero(InVec.Z, InTolerance);
	}

	MM_NODISCARD MM_FORCEINLINE static bool __vectorcall IsFinite(mm::Vec3 InVec)
	{
		return not DirectX::XMVector3IsInfinite(InVec.XV) and not DirectX::XMVector3IsNaN(InVec.XV);
	}

	MM_NODISCARD MM_FORCEINLINE static bool __vectorcall AllGreaterThan(mm::Vec3 InVecA, mm::Vec3 InVecB)
	{
		return DirectX::XMComparisonAllTrue(DirectX::XMVector3GreaterR(InVecA.XV, InVecB.XV));
	}

	MM_NODISCARD MM_FORCEINLINE static bool __vectorcall AllGreaterEqualThan(mm::Vec3 InVecA, mm::Vec3 InVecB)
	{
		return DirectX::XMComparisonAllTrue(DirectX::XMVector3GreaterOrEqualR(InVecA.XV, InVecB.XV));
	}

	MM_NODISCARD MM_FORCEINLINE static bool __vectorcall AllLessThan(mm::Vec3 InVecA, mm::Vec3 InVecB)
	{
		return DirectX::XMComparisonAllTrue(DirectX::XMVector3GreaterR(InVecB.XV, InVecA.XV));
	}

	MM_NODISCARD MM_FORCEINLINE static bool __vectorcall AllLessEqualThan(mm::Vec3 InVecA, mm::Vec3 InVecB)
	{
		return DirectX::XMComparisonAllTrue(DirectX::XMVector3GreaterOrEqualR(InVecB.XV, InVecA.XV));
	}

	MM_NODISCARD MM_FORCEINLINE static bool __vectorcall AnyGreaterThan(mm::Vec3 InVecA, mm::Vec3 InVecB)
	{
		return DirectX::XMComparisonAnyTrue(DirectX::XMVector3GreaterR(InVecA.XV, InVecB.XV));
	}

	MM_NODISCARD MM_FORCEINLINE static bool __vectorcall AnyGreaterEqualThan(mm::Vec3 InVecA, mm::Vec3 InVecB)
	{
		return DirectX::XMComparisonAnyTrue(DirectX::XMVector3GreaterOrEqualR(InVecA.XV, InVecB.XV));
	}

	MM_NODISCARD MM_FORCEINLINE static bool __vectorcall AnyLessThan(mm::Vec3 InVecA, mm::Vec3 InVecB)
	{
		return DirectX::XMComparisonAnyTrue(DirectX::XMVector3GreaterR(InVecB.XV, InVecA.XV));
	}

	MM_NODISCARD MM_FORCEINLINE static bool __vectorcall AnyLessEqualThan(mm::Vec3 InVecA, mm::Vec3 InVecB)
	{
		return DirectX::XMComparisonAnyTrue(DirectX::XMVector3GreaterOrEqualR(InVecB.XV, InVecA.XV));
	}
};

MM_NAMESPACE_END()
