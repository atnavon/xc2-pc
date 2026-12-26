#pragma once

#include "mm.h"

MM_NAMESPACE(mm)

struct Vec2
{
	static const mm::Vec2 Zero;
	static const mm::Vec2 One;
	static const mm::Vec2 Unit;
	static const mm::Vec2 UnitX;
	static const mm::Vec2 UnitY;

	union
	{
		struct
		{
			float X;
			float Y;
		};
		float V[2];
		DirectX::XMFLOAT2 XF;
	};

	MM_FORCEINLINE Vec2()
	{
	}

	MM_FORCEINLINE Vec2(DirectX::FXMVECTOR InXV)
		: X(DirectX::XMVectorGetX(InXV))
		, Y(DirectX::XMVectorGetY(InXV))
	{
	}

	MM_FORCEINLINE Vec2(const DirectX::XMFLOAT2& InValue)
		: X(InValue.x)
		, Y(InValue.y)
	{
	}

	MM_FORCEINLINE explicit Vec2(float InValue)
		: X(InValue)
		, Y(InValue)
	{
	}

	MM_FORCEINLINE Vec2(float InX, float InY)
		: X(InX)
		, Y(InY)
	{
	}

	explicit Vec2(const mm::Vec3& InVec);

	MM_NODISCARD MM_FORCEINLINE mm::Vec2 __vectorcall operator+(mm::Vec2 InVec) const
	{
		return mm::Vec2(X + InVec.X, Y + InVec.Y);
	}

	MM_NODISCARD MM_FORCEINLINE mm::Vec2 __vectorcall operator-(mm::Vec2 InVec) const
	{
		return mm::Vec2(X - InVec.X, Y - InVec.Y);
	}

	MM_NODISCARD MM_FORCEINLINE mm::Vec2 __vectorcall operator*(mm::Vec2 InVec) const
	{
		return mm::Vec2(X * InVec.X, Y * InVec.Y);
	}

	MM_NODISCARD MM_FORCEINLINE mm::Vec2 __vectorcall operator*(float InScalar) const
	{
		return mm::Vec2(X * InScalar, Y * InScalar);
	}

	MM_NODISCARD MM_FORCEINLINE mm::Vec2 __vectorcall operator/(mm::Vec2 InVec) const
	{
		return mm::Vec2(X / InVec.X, Y / InVec.Y);
	}

	MM_NODISCARD MM_FORCEINLINE mm::Vec2 __vectorcall operator/(float InScalar) const
	{
		return mm::Vec2(X / InScalar, Y / InScalar);
	}

	MM_FORCEINLINE void __vectorcall operator +=(mm::Vec2 InVec)
	{
		X += InVec.X;
		Y += InVec.Y;
	}

	MM_FORCEINLINE void __vectorcall operator -=(mm::Vec2 InVec)
	{
		X -= InVec.X;
		Y -= InVec.Y;
	}

	MM_FORCEINLINE void __vectorcall operator *=(mm::Vec2 InVec)
	{
		X *= InVec.X;
		Y *= InVec.Y;
	}

	MM_FORCEINLINE void __vectorcall operator *=(float InScalar)
	{
		X *= InScalar;
		Y *= InScalar;
	}

	MM_FORCEINLINE void __vectorcall operator /=(mm::Vec2 InVec)
	{
		X /= InVec.X;
		Y /= InVec.Y;
	}

	MM_FORCEINLINE void __vectorcall operator /=(float InScalar)
	{
		X /= InScalar;
		Y /= InScalar;
	}

	MM_NODISCARD MM_FORCEINLINE mm::Vec2 __vectorcall operator-() const
	{
		return mm::Vec2(-X, -Y);
	}

	MM_NODISCARD MM_FORCEINLINE float& __vectorcall operator[](uint32 InIndex)
	{
		MM_ASSERT(InIndex < 2);

		return V[InIndex];
	}

	MM_NODISCARD MM_FORCEINLINE const float& __vectorcall operator[](uint32 InIndex) const
	{
		MM_ASSERT(InIndex < 2);

		return V[InIndex];
	}

	MM_NODISCARD MM_FORCEINLINE bool __vectorcall operator ==(mm::Vec2 InVec) const
	{
		return X == InVec.X and Y == InVec.Y;
	}

	MM_NODISCARD MM_FORCEINLINE bool __vectorcall operator !=(mm::Vec2 InVec) const
	{
		return X != InVec.X or Y != InVec.Y;
	}

	MM_NODISCARD MM_FORCEINLINE static mm::Vec2 __vectorcall Abs(mm::Vec2 InVec)
	{
		return mm::Vec2(mm::Math::Abs(InVec.X), mm::Math::Abs(InVec.Y));
	}

	MM_NODISCARD MM_FORCEINLINE static mm::Vec2 __vectorcall Min(mm::Vec2 InVecA, mm::Vec2 InVecB)
	{
		return mm::Vec2(mm::Math::Min(InVecA.X, InVecB.X), mm::Math::Min(InVecA.Y, InVecB.Y));
	}

	MM_NODISCARD MM_FORCEINLINE static mm::Vec2 __vectorcall Max(mm::Vec2 InVecA, mm::Vec2 InVecB)
	{
		return mm::Vec2(mm::Math::Max(InVecA.X, InVecB.X), mm::Math::Max(InVecA.Y, InVecB.Y));
	}

	MM_NODISCARD MM_FORCEINLINE static mm::Vec2 __vectorcall Clamp(mm::Vec2 InVec, mm::Vec2 InMin, mm::Vec2 InMax)
	{
		return mm::Vec2(mm::Math::Clamp(InVec.X, InMin.X, InMax.X), mm::Math::Clamp(InVec.Y, InMin.Y, InMax.Y));
	}

	MM_NODISCARD MM_FORCEINLINE static float __vectorcall Length(mm::Vec2 InVec)
	{
		return DirectX::XMVectorGetX(DirectX::XMVector2Length(DirectX::XMLoadFloat2(&InVec.XF)));
	}

	MM_NODISCARD MM_FORCEINLINE static float __vectorcall LengthSqr(mm::Vec2 InVec)
	{
		return DirectX::XMVectorGetX(DirectX::XMVector2LengthSq(DirectX::XMLoadFloat2(&InVec.XF)));
	}

	MM_NODISCARD MM_FORCEINLINE static  float __vectorcall Distance(mm::Vec2 InVecA, mm::Vec2 InVecB)
	{
		return Length(InVecA - InVecB);
	}

	MM_NODISCARD MM_FORCEINLINE static float __vectorcall DistanceSqr(mm::Vec2 InVecA, mm::Vec2 InVecB)
	{
		return LengthSqr(InVecA - InVecB);
	}

	MM_NODISCARD MM_FORCEINLINE static mm::Vec2 __vectorcall Normalize(mm::Vec2 InVec)
	{
		return DirectX::XMVector2Normalize(DirectX::XMLoadFloat2(&InVec.XF));
	}

	MM_NODISCARD MM_FORCEINLINE static mm::Vec2 __vectorcall Wrap(mm::Vec2 InVec, mm::Vec2 InMin, mm::Vec2 InMax)
	{
		return mm::Vec2(mm::Math::Fwrap(InVec.X, InMin.X, InMax.X), mm::Math::Fwrap(InVec.Y, InMin.Y, InMax.Y));
	}

	MM_NODISCARD MM_FORCEINLINE static float __vectorcall Dot(mm::Vec2 InVecA, mm::Vec2 InVecB)
	{
		return DirectX::XMVectorGetX(DirectX::XMVector2Dot(DirectX::XMLoadFloat2(&InVecA.XF), DirectX::XMLoadFloat2(&InVecB.XF)));
	}

	MM_NODISCARD MM_FORCEINLINE static float __vectorcall Cross(mm::Vec2 InVecA, mm::Vec2 InVecB)
	{
		return DirectX::XMVectorGetX(DirectX::XMVector2Cross(DirectX::XMLoadFloat2(&InVecB.XF), DirectX::XMLoadFloat2(&InVecA.XF)));
	}

	MM_NODISCARD MM_FORCEINLINE static mm::Vec2 __vectorcall Lerp(mm::Vec2 InVecA, mm::Vec2 InVecB, float InAlpha)
	{
		return DirectX::XMVectorLerp(DirectX::XMLoadFloat2(&InVecA.XF), DirectX::XMLoadFloat2(&InVecB.XF), InAlpha);
	}

	MM_NODISCARD MM_FORCEINLINE static float __vectorcall Angle(mm::Vec2 InVecA, mm::Vec2 InVecB)
	{
		return mm::Math::ACos(Dot(InVecA, InVecB));
	}

	MM_NODISCARD MM_FORCEINLINE static bool __vectorcall IsWithin(mm::Vec2 InVal, mm::Vec2 InMin, mm::Vec2 InMax, float InTolerance = 0.0f)
	{
		return AllGreaterEqualThan(InVal, InMin - mm::Vec2(InTolerance)) and AllLessEqualThan(InVal, InMax + mm::Vec2(InTolerance));
	}

	MM_NODISCARD MM_FORCEINLINE static bool __vectorcall IsOverlap(mm::Vec2 InVecMinA, mm::Vec2 InVecMaxA, mm::Vec2 InVecMinB, mm::Vec2 InVecMaxB)
	{
		return AllLessEqualThan(InVecMinA, InVecMaxB) and AllGreaterEqualThan(InVecMaxA, InVecMinB);
	}

	MM_NODISCARD MM_FORCEINLINE static bool __vectorcall IsInside(mm::Vec2 InVecMinA, mm::Vec2 InVecMaxA, mm::Vec2 InVecMinB, mm::Vec2 InVecMaxB)
	{
		return AllGreaterEqualThan(InVecMinA, InVecMinB) and AllLessEqualThan(InVecMaxA, InVecMaxB);
	}

	MM_NODISCARD MM_FORCEINLINE static bool __vectorcall IsOutside(mm::Vec2 InVecMinA, mm::Vec2 InVecMaxA, mm::Vec2 InVecMinB, mm::Vec2 InVecMaxB)
	{
		return AnyLessThan(InVecMaxA, InVecMinB) or AnyGreaterThan(InVecMinA, InVecMaxB);
	}

	MM_NODISCARD MM_FORCEINLINE static bool __vectorcall IsNearlyEqual(mm::Vec2 InVecA, mm::Vec2 InVecB, float InTolerance = MM_SMALL_FLOAT)
	{
		return mm::Math::IsNearlyEqual(InVecA.X, InVecB.X, InTolerance) and mm::Math::IsNearlyEqual(InVecA.Y, InVecB.Y, InTolerance);
	}

	MM_NODISCARD MM_FORCEINLINE static bool __vectorcall IsNearlyZero(mm::Vec2 InVec, float InTolerance = MM_SMALL_FLOAT)
	{
		return mm::Math::IsNearlyZero(InVec.X, InTolerance) and mm::Math::IsNearlyZero(InVec.Y, InTolerance);
	}

	MM_NODISCARD MM_FORCEINLINE static bool __vectorcall AllGreaterThan(mm::Vec2 InVecA, mm::Vec2 InVecB)
	{
		return InVecA.X > InVecB.X and InVecA.Y > InVecB.Y;
	}

	MM_NODISCARD MM_FORCEINLINE static bool __vectorcall AllGreaterEqualThan(mm::Vec2 InVecA, mm::Vec2 InVecB)
	{
		return InVecA.X >= InVecB.X and InVecA.Y >= InVecB.Y;
	}

	MM_NODISCARD MM_FORCEINLINE static bool __vectorcall AllLessThan(mm::Vec2 InVecA, mm::Vec2 InVecB)
	{
		return InVecA.X < InVecB.X and InVecA.Y < InVecB.Y;
	}

	MM_NODISCARD MM_FORCEINLINE static bool __vectorcall AllLessEqualThan(mm::Vec2 InVecA, mm::Vec2 InVecB)
	{
		return InVecA.X <= InVecB.X and InVecA.Y <= InVecB.Y;
	}

	MM_NODISCARD MM_FORCEINLINE static bool __vectorcall AnyGreaterThan(mm::Vec2 InVecA, mm::Vec2 InVecB)
	{
		return InVecA.X > InVecB.X or InVecA.Y > InVecB.Y;
	}

	MM_NODISCARD MM_FORCEINLINE static bool __vectorcall AnyGreaterEqualThan(mm::Vec2 InVecA, mm::Vec2 InVecB)
	{
		return InVecA.X >= InVecB.X or InVecA.Y >= InVecB.Y;
	}

	MM_NODISCARD MM_FORCEINLINE static bool __vectorcall AnyLessThan(mm::Vec2 InVecA, mm::Vec2 InVecB)
	{
		return InVecA.X < InVecB.X or InVecA.Y < InVecB.Y;
	}

	MM_NODISCARD MM_FORCEINLINE static bool __vectorcall AnyLessEqualThan(mm::Vec2 InVecA, mm::Vec2 InVecB)
	{
		return InVecA.X <= InVecB.X or InVecA.Y <= InVecB.Y;
	}

	MM_NODISCARD MM_FORCEINLINE static mm::Vec2 RotateCW(mm::Vec2 InVec, float InAngle)
	{
		float Sin;
		float Cos;

		mm::Math::SinCos(InAngle, Sin, Cos);

		return mm::Vec2(((InVec.X * Cos) - (InVec.Y * Sin)), ((InVec.X * Sin) + (InVec.Y * Cos)));
	}

	MM_NODISCARD MM_FORCEINLINE static mm::Vec2 RotateCCW(mm::Vec2 InVec, float InAngle)
	{
		float Sin;
		float Cos;

		mm::Math::SinCos(InAngle, Sin, Cos);

		return mm::Vec2(((InVec.X * Cos) + (InVec.Y * Sin)), ((InVec.X * -Sin) + (InVec.Y * Cos)));
	}
};

MM_FORWARD_TEMPLATE template <typename TType>
struct TVec2
{
	static const TVec2 Zero;

	union
	{
		struct
		{
			TType X;
			TType Y;
		};
		TType V[2];
	};

	MM_FORCEINLINE TVec2()
	{
	}

	MM_FORCEINLINE explicit TVec2(TType InValue)
		: X(InValue)
		, Y(InValue)
	{
	}

	template <typename TOtherType>
	MM_FORCEINLINE explicit TVec2(TVec2<TOtherType> InValue)
		: X(TType(InValue.X))
		, Y(TType(InValue.Y))
	{
	}

	MM_FORCEINLINE explicit TVec2(mm::Vec2 InValue)
		: X(TType(InValue.X))
		, Y(TType(InValue.Y))
	{
	}

	MM_FORCEINLINE TVec2(TType InX, TType InY)
		: X(InX)
		, Y(InY)
	{
	}

	MM_NODISCARD MM_FORCEINLINE TVec2 __vectorcall operator+(TVec2 InVec) const
	{
		return TVec2(X + InVec.X, Y + InVec.Y);
	}

	MM_NODISCARD MM_FORCEINLINE TVec2 __vectorcall operator-(TVec2 InVec) const
	{
		return TVec2(X - InVec.X, Y - InVec.Y);
	}

	MM_NODISCARD MM_FORCEINLINE TVec2 __vectorcall operator*(TVec2 InVec) const
	{
		return TVec2(X * InVec.X, Y * InVec.Y);
	}

	MM_NODISCARD MM_FORCEINLINE TVec2 __vectorcall operator*(TType InScalar) const
	{
		return TVec2(X * InScalar, Y * InScalar);
	}

	MM_NODISCARD MM_FORCEINLINE TVec2 __vectorcall operator/(TVec2 InVec) const
	{
		return TVec2(X / InVec.X, Y / InVec.Y);
	}

	MM_NODISCARD MM_FORCEINLINE TVec2 __vectorcall operator/(TType InScalar) const
	{
		return TVec2(X / InScalar, Y / InScalar);
	}

	MM_FORCEINLINE void __vectorcall operator +=(TVec2 InVec)
	{
		X += InVec.X;
		Y += InVec.Y;
	}

	MM_FORCEINLINE void __vectorcall operator -=(TVec2 InVec)
	{
		X -= InVec.X;
		Y -= InVec.Y;
	}

	MM_FORCEINLINE void __vectorcall operator *=(TVec2 InVec)
	{
		X *= InVec.X;
		Y *= InVec.Y;
	}

	MM_FORCEINLINE void __vectorcall operator *=(TType InScalar)
	{
		X *= InScalar;
		Y *= InScalar;
	}

	MM_FORCEINLINE void __vectorcall operator /=(TVec2 InVec)
	{
		X /= InVec.X;
		Y /= InVec.Y;
	}

	MM_FORCEINLINE void __vectorcall operator /=(TType InScalar)
	{
		X /= InScalar;
		Y /= InScalar;
	}

	MM_NODISCARD MM_FORCEINLINE TVec2 __vectorcall operator-() const
	{
		return TVec2(-X, -Y);
	}

	MM_NODISCARD MM_FORCEINLINE TType& __vectorcall operator[](uint32 InIndex)
	{
		MM_ASSERT(InIndex < 2);

		return V[InIndex];
	}

	MM_NODISCARD MM_FORCEINLINE const TType& __vectorcall operator[](uint32 InIndex) const
	{
		MM_ASSERT(InIndex < 2);

		return V[InIndex];
	}

	MM_NODISCARD MM_FORCEINLINE bool __vectorcall operator ==(TVec2 InVec) const
	{
		return X == InVec.X and Y == InVec.Y;
	}

	MM_NODISCARD MM_FORCEINLINE bool __vectorcall operator !=(TVec2 InVec) const
	{
		return X != InVec.X or Y != InVec.Y;
	}

	MM_NODISCARD MM_FORCEINLINE __vectorcall operator Vec2() const
	{
		return mm::Vec2(float(X), float(Y));
	}

	MM_NODISCARD MM_FORCEINLINE static TVec2 __vectorcall Abs(TVec2 InVec)
	{
		return TVec2(mm::Math::Abs(InVec.X), mm::Math::Abs(InVec.Y));
	}

	MM_NODISCARD MM_FORCEINLINE static TVec2 __vectorcall Min(TVec2 InVecA, TVec2 InVecB)
	{
		return TVec2(mm::Math::Min(InVecA.X, InVecB.X), mm::Math::Min(InVecA.Y, InVecB.Y));
	}

	MM_NODISCARD MM_FORCEINLINE static TVec2 __vectorcall Max(TVec2 InVecA, TVec2 InVecB)
	{
		return TVec2(mm::Math::Max(InVecA.X, InVecB.X), mm::Math::Max(InVecA.Y, InVecB.Y));
	}

	MM_NODISCARD MM_FORCEINLINE static TVec2 __vectorcall Clamp(TVec2 InVec, TVec2 InMin, TVec2 InMax)
	{
		return TVec2(mm::Math::Clamp(InVec.X, InMin.X, InMax.X), mm::Math::Clamp(InVec.Y, InMin.Y, InMax.Y));
	}

	MM_NODISCARD MM_FORCEINLINE static bool __vectorcall IsWithin(TVec2 InVal, TVec2 InMin, TVec2 InMax)
	{
		return AllGreaterEqualThan(InVal, InMin) and AllLessEqualThan(InVal, InMax);
	}

	MM_NODISCARD MM_FORCEINLINE static bool __vectorcall IsOverlap(TVec2 InVecMinA, TVec2 InVecMaxA, TVec2 InVecMinB, TVec2 InVecMaxB)
	{
		return AllLessEqualThan(InVecMinA, InVecMaxB) and AllGreaterEqualThan(InVecMaxA, InVecMinB);
	}

	MM_NODISCARD MM_FORCEINLINE static bool __vectorcall IsInside(TVec2 InVecMinA, TVec2 InVecMaxA, TVec2 InVecMinB, TVec2 InVecMaxB)
	{
		return AllGreaterEqualThan(InVecMinA, InVecMinB) and AllLessEqualThan(InVecMaxA, InVecMaxB);
	}

	MM_NODISCARD MM_FORCEINLINE static bool __vectorcall IsOutside(TVec2 InVecMinA, TVec2 InVecMaxA, TVec2 InVecMinB, TVec2 InVecMaxB)
	{
		return AnyLessThan(InVecMaxA, InVecMinB) or AnyGreaterThan(InVecMinA, InVecMaxB);
	}

	MM_NODISCARD MM_FORCEINLINE static bool __vectorcall AllGreaterThan(TVec2 InVecA, TVec2 InVecB)
	{
		return InVecA.X > InVecB.X and InVecA.Y > InVecB.Y;
	}

	MM_NODISCARD MM_FORCEINLINE static bool __vectorcall AllGreaterEqualThan(TVec2 InVecA, TVec2 InVecB)
	{
		return InVecA.X >= InVecB.X and InVecA.Y >= InVecB.Y;
	}

	MM_NODISCARD MM_FORCEINLINE static bool __vectorcall AllLessThan(TVec2 InVecA, TVec2 InVecB)
	{
		return InVecA.X < InVecB.X and InVecA.Y < InVecB.Y;
	}

	MM_NODISCARD MM_FORCEINLINE static bool __vectorcall AllLessEqualThan(TVec2 InVecA, TVec2 InVecB)
	{
		return InVecA.X <= InVecB.X and InVecA.Y <= InVecB.Y;
	}

	MM_NODISCARD MM_FORCEINLINE static bool __vectorcall AnyGreaterThan(TVec2 InVecA, TVec2 InVecB)
	{
		return InVecA.X > InVecB.X or InVecA.Y > InVecB.Y;
	}

	MM_NODISCARD MM_FORCEINLINE static bool __vectorcall AnyGreaterEqualThan(TVec2 InVecA, TVec2 InVecB)
	{
		return InVecA.X >= InVecB.X or InVecA.Y >= InVecB.Y;
	}

	MM_NODISCARD MM_FORCEINLINE static bool __vectorcall AnyLessThan(TVec2 InVecA, TVec2 InVecB)
	{
		return InVecA.X < InVecB.X or InVecA.Y < InVecB.Y;
	}

	MM_NODISCARD MM_FORCEINLINE static bool __vectorcall AnyLessEqualThan(TVec2 InVecA, TVec2 InVecB)
	{
		return InVecA.X <= InVecB.X or InVecA.Y <= InVecB.Y;
	}
};

template<> const mm::TVec2<int8> mm::TVec2<int8>::Zero = mm::TVec2<int8>(0);
template<> const mm::TVec2<uint8> mm::TVec2<uint8>::Zero = mm::TVec2<uint8>(0);
template<> const mm::TVec2<int16> mm::TVec2<int16>::Zero = mm::TVec2<int16>(0);
template<> const mm::TVec2<uint16> mm::TVec2<uint16>::Zero = mm::TVec2<uint16>(0);
template<> const mm::TVec2<int32> mm::TVec2<int32>::Zero = mm::TVec2<int32>(0);
template<> const mm::TVec2<uint32> mm::TVec2<uint32>::Zero = mm::TVec2<uint32>(0);
template<> const mm::TVec2<int64> mm::TVec2<int64>::Zero = mm::TVec2<int64>(0);
template<> const mm::TVec2<uint64> mm::TVec2<uint64>::Zero = mm::TVec2<uint64>(0);

MM_FORWARD_DECL(using Vec2i8 = TVec2<int8>);
MM_FORWARD_DECL(using Vec2ui8 = TVec2<uint8>);
MM_FORWARD_DECL(using Vec2i16 = TVec2<int16>);
MM_FORWARD_DECL(using Vec2ui16 = TVec2<uint16>);
MM_FORWARD_DECL(using Vec2i32 = TVec2<int32>);
MM_FORWARD_DECL(using Vec2ui32 = TVec2<uint32>);
MM_FORWARD_DECL(using Vec2i64 = TVec2<int64>);
MM_FORWARD_DECL(using Vec2ui64 = TVec2<uint64>);

MM_NAMESPACE_END()
