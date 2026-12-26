#pragma once

#include "mm.h"

#include "Vec3.h"

MM_NAMESPACE(mm)

struct alignas(16) Vec4
{
	static const mm::Vec4 Zero;
	static const mm::Vec4 One;
	static const mm::Vec4 Unit;
	static const mm::Vec4 UnitX;
	static const mm::Vec4 UnitY;
	static const mm::Vec4 UnitZ;
	static const mm::Vec4 UnitW;

	union
	{
		struct
		{
			float X;
			float Y;
			float Z;
			float W;
		};
		float V[4];
		DirectX::XMVECTOR XV;
	};

	MM_FORCEINLINE Vec4()
	{
	}

	MM_FORCEINLINE Vec4(DirectX::FXMVECTOR InXV)
		: XV(InXV)
	{
	}

	MM_FORCEINLINE explicit Vec4(const DirectX::XMFLOAT4& InValue)
		: XV(DirectX::XMLoadFloat4(&InValue))
	{
	}

	MM_FORCEINLINE explicit Vec4(float InValue)
		: XV(DirectX::XMVectorReplicate(InValue))
	{
	}

	MM_FORCEINLINE Vec4(mm::Vec3 InVec, float InW)
		: XV(DirectX::XMVectorSetW(InVec.XV, InW))
	{
	}

	MM_FORCEINLINE Vec4(float InX, float InY, float InZ, float InW)
		: XV(DirectX::XMVectorSet(InX, InY, InZ, InW))
	{
	}

	MM_NODISCARD MM_FORCEINLINE mm::Vec4 __vectorcall operator+(mm::Vec4 InVec) const
	{
		return DirectX::XMVectorAdd(XV, InVec.XV);
	}

	MM_NODISCARD MM_FORCEINLINE mm::Vec4 __vectorcall operator-(mm::Vec4 InVec) const
	{
		return DirectX::XMVectorSubtract(XV, InVec.XV);
	}

	MM_NODISCARD MM_FORCEINLINE mm::Vec4 __vectorcall operator*(mm::Vec4 InVec) const
	{
		return DirectX::XMVectorMultiply(XV, InVec.XV);
	}

	MM_NODISCARD MM_FORCEINLINE mm::Vec4 __vectorcall operator*(float InScalar) const
	{
		return DirectX::XMVectorMultiply(XV, DirectX::XMVectorReplicate(InScalar));
	}

	MM_NODISCARD MM_FORCEINLINE mm::Vec4 __vectorcall operator/(mm::Vec4 InVec) const
	{
		return DirectX::XMVectorDivide(XV, InVec.XV);
	}

	MM_NODISCARD MM_FORCEINLINE mm::Vec4 __vectorcall operator/(float InScalar) const
	{
		return DirectX::XMVectorDivide(XV, DirectX::XMVectorReplicate(InScalar));
	}

	MM_FORCEINLINE void __vectorcall operator +=(mm::Vec4 InVec)
	{
		XV = DirectX::XMVectorAdd(XV, InVec.XV);
	}

	MM_FORCEINLINE void __vectorcall operator -=(mm::Vec4 InVec)
	{
		XV = DirectX::XMVectorSubtract(XV, InVec.XV);
	}

	MM_FORCEINLINE void __vectorcall operator *=(mm::Vec4 InVec)
	{
		XV = DirectX::XMVectorMultiply(XV, InVec.XV);
	}

	MM_FORCEINLINE void __vectorcall operator *=(float InScalar)
	{
		XV = DirectX::XMVectorMultiply(XV, DirectX::XMVectorReplicate(InScalar));
	}

	MM_FORCEINLINE void __vectorcall operator /=(mm::Vec4 InVec)
	{
		XV = DirectX::XMVectorDivide(XV, InVec.XV);
	}

	MM_FORCEINLINE void __vectorcall operator /=(float InScalar)
	{
		XV = DirectX::XMVectorDivide(XV, DirectX::XMVectorReplicate(InScalar));
	}

	MM_NODISCARD MM_FORCEINLINE mm::Vec4 __vectorcall operator-() const
	{
		return DirectX::XMVectorNegate(XV);
	}

	MM_NODISCARD MM_FORCEINLINE float& __vectorcall operator[](uint32 InIndex)
	{
		MM_ASSERT(InIndex < 4);

		return V[InIndex];
	}

	MM_NODISCARD MM_FORCEINLINE const float& __vectorcall operator[](uint32 InIndex) const
	{
		MM_ASSERT(InIndex < 4);

		return V[InIndex];
	}

	MM_NODISCARD MM_FORCEINLINE bool __vectorcall operator ==(mm::Vec4 InVec) const
	{
		return DirectX::XMVector4Equal(XV, InVec.XV);
	}

	MM_NODISCARD MM_FORCEINLINE bool __vectorcall operator !=(mm::Vec4 InVec) const
	{
		return DirectX::XMVector4NotEqual(XV, InVec.XV);
	}

	MM_NODISCARD MM_FORCEINLINE static mm::Vec4 __vectorcall Abs(mm::Vec4 InVec)
	{
		return DirectX::XMVectorAbs(InVec.XV);
	}

	MM_NODISCARD MM_FORCEINLINE static mm::Vec4 __vectorcall Min(mm::Vec4 InVecA, mm::Vec4 InVecB)
	{
		return DirectX::XMVectorMin(InVecA.XV, InVecB.XV);
	}

	MM_NODISCARD MM_FORCEINLINE static mm::Vec4 __vectorcall Max(mm::Vec4 InVecA, mm::Vec4 InVecB)
	{
		return DirectX::XMVectorMax(InVecA.XV, InVecB.XV);
	}

	MM_NODISCARD MM_FORCEINLINE static mm::Vec4 __vectorcall Clamp(mm::Vec4 InVec, mm::Vec4 InMin, mm::Vec4 InMax)
	{
		return DirectX::XMVectorClamp(InVec.XV, InMin.XV, InMax.XV);
	}

	MM_NODISCARD MM_FORCEINLINE static mm::Vec4 __vectorcall Normalize(mm::Vec4 InVec)
	{
		return DirectX::XMVector4Normalize(InVec.XV);
	}

	MM_NODISCARD MM_FORCEINLINE static float __vectorcall Dot(mm::Vec4 InVecA, mm::Vec4 InVecB)
	{
		return DirectX::XMVectorGetX(DirectX::XMVector4Dot(InVecA.XV, InVecB.XV));
	}

	MM_NODISCARD MM_FORCEINLINE static mm::Vec4 __vectorcall Lerp(mm::Vec4 InVecA, mm::Vec4 InVecB, float InAlpha)
	{
		return DirectX::XMVectorLerp(InVecA.XV, InVecB.XV, InAlpha);
	}

	MM_NODISCARD MM_FORCEINLINE static bool __vectorcall IsNearlyEqual(mm::Vec4 InVecA, mm::Vec4 InVecB, float InTolerance = MM_SMALL_FLOAT)
	{
		return mm::Math::IsNearlyEqual(InVecA.X, InVecB.X, InTolerance) and mm::Math::IsNearlyEqual(InVecA.Y, InVecB.Y, InTolerance) and mm::Math::IsNearlyEqual(InVecA.Z, InVecB.Z, InTolerance) and mm::Math::IsNearlyEqual(InVecA.W, InVecB.W, InTolerance);
	}

	MM_NODISCARD MM_FORCEINLINE static bool __vectorcall IsNearlyZero(mm::Vec4 InVec, float InTolerance = MM_SMALL_FLOAT)
	{
		return mm::Math::IsNearlyZero(InVec.X, InTolerance) and mm::Math::IsNearlyZero(InVec.Y, InTolerance) and mm::Math::IsNearlyZero(InVec.Z, InTolerance) and mm::Math::IsNearlyZero(InVec.W, InTolerance);
	}

	MM_NODISCARD MM_FORCEINLINE static bool __vectorcall IsFinite(mm::Vec4 InVec)
	{
		return not DirectX::XMVector4IsInfinite(InVec.XV) and not DirectX::XMVector4IsNaN(InVec.XV);
	}

	MM_NODISCARD MM_FORCEINLINE static bool __vectorcall AllGreaterThan(mm::Vec4 InVecA, mm::Vec4 InVecB)
	{
		return DirectX::XMComparisonAllTrue(DirectX::XMVector4GreaterR(InVecA.XV, InVecB.XV));
	}

	MM_NODISCARD MM_FORCEINLINE static bool __vectorcall AllGreaterEqualThan(mm::Vec4 InVecA, mm::Vec4 InVecB)
	{
		return DirectX::XMComparisonAllTrue(DirectX::XMVector4GreaterOrEqualR(InVecA.XV, InVecB.XV));
	}

	MM_NODISCARD MM_FORCEINLINE static bool __vectorcall AllLessThan(mm::Vec4 InVecA, mm::Vec4 InVecB)
	{
		return DirectX::XMComparisonAllTrue(DirectX::XMVector4GreaterR(InVecB.XV, InVecA.XV));
	}

	MM_NODISCARD MM_FORCEINLINE static bool __vectorcall AllLessEqualThan(mm::Vec4 InVecA, mm::Vec4 InVecB)
	{
		return DirectX::XMComparisonAllTrue(DirectX::XMVector4GreaterOrEqualR(InVecB.XV, InVecA.XV));
	}

	MM_NODISCARD MM_FORCEINLINE static bool __vectorcall AnyGreaterThan(mm::Vec4 InVecA, mm::Vec4 InVecB)
	{
		return DirectX::XMComparisonAnyTrue(DirectX::XMVector4GreaterR(InVecA.XV, InVecB.XV));
	}

	MM_NODISCARD MM_FORCEINLINE static bool __vectorcall AnyGreaterEqualThan(mm::Vec4 InVecA, mm::Vec4 InVecB)
	{
		return DirectX::XMComparisonAnyTrue(DirectX::XMVector4GreaterOrEqualR(InVecA.XV, InVecB.XV));
	}

	MM_NODISCARD MM_FORCEINLINE static bool __vectorcall AnyLessThan(mm::Vec4 InVecA, mm::Vec4 InVecB)
	{
		return DirectX::XMComparisonAnyTrue(DirectX::XMVector4GreaterR(InVecB.XV, InVecA.XV));
	}

	MM_NODISCARD MM_FORCEINLINE static bool __vectorcall AnyLessEqualThan(mm::Vec4 InVecA, mm::Vec4 InVecB)
	{
		return DirectX::XMComparisonAnyTrue(DirectX::XMVector4GreaterOrEqualR(InVecB.XV, InVecA.XV));
	}
};

MM_NAMESPACE_END()
