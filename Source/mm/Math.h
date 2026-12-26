#pragma once

#include "mm.h"

#define MM_E 2.7183f
#define MM_PI 3.141593f
#define MM_PI2 6.283186f
#define MM_HALF_PI 1.570796f
#define MM_SMALL_FLOAT 0.000001f
#define MM_LARGE_FLOAT 1.0e12f

MM_NAMESPACE(mm)
MM_NAMESPACE(Math)

template <C_Integer T>
MM_NODISCARD MM_FORCEINLINE constexpr bool Even(T InValue)
{
	return not (InValue & 1);
}

template <C_Integer T>
MM_NODISCARD MM_FORCEINLINE constexpr bool Odd(T InValue)
{
	return InValue & 1;
}

template <C_Numeric T>
MM_NODISCARD MM_FORCEINLINE constexpr T Sqr(T InValue)
{
	return InValue * InValue;
}

template <C_Numeric T>
MM_NODISCARD MM_FORCEINLINE T Abs(T InValue)
{
	return std::abs(InValue);
}

template <C_Comparable T, C_Comparable U>
MM_NODISCARD MM_FORCEINLINE constexpr int32 Compare(T InA, U InB)
{
	if (InA < InB)
	{
		return -1;
	}
	else if (InA > InB)
	{
		return 1;
	}
	else
	{
		return 0;
	}
}

template <C_Comparable T, C_Comparable U>
MM_NODISCARD MM_FORCEINLINE constexpr T Min(T InA, U InB)
{
	return InA < T(InB) ? InA : T(InB);
}

template <C_Comparable T, C_Comparable U>
MM_NODISCARD MM_FORCEINLINE constexpr T Max(T InA, U InB)
{
	return InA > T(InB) ? InA : T(InB);
}

template <C_Comparable T, C_Comparable U, C_Comparable V>
MM_NODISCARD MM_FORCEINLINE constexpr T Clamp(T InA, U InMin, V InMax)
{
	return Min(Max(InA, InMin), InMax);
}

template <C_Comparable T, C_Comparable U, C_Comparable V>
MM_NODISCARD MM_FORCEINLINE constexpr T ClampExc(T InA, U InMin, V InMax)
{
	return Min(Max(InA, InMin), InMax - 1);
}

template <C_Comparable T, C_Comparable U, C_Comparable V>
MM_NODISCARD MM_FORCEINLINE constexpr bool IsWithin(T InValue, U InMin, V InMax)
{
	return InValue >= T(InMin) and InValue <= T(InMax);
}

template <C_Comparable T, C_Comparable U, C_Comparable V>
MM_NODISCARD MM_FORCEINLINE constexpr bool IsWithinExc(T InValue, U InMin, V InMax)
{
	return InValue >= T(InMin) and InValue < T(InMax);
}

template <C_IntegerOrEnum T, C_IntegerOrEnum U, C_IntegerOrEnum V>
MM_NODISCARD MM_FORCEINLINE T Wrap(T InValue, U InMin, V InMax)
{
	MM_ASSERT(T(InMin) < T(InMax));

	T Size = T(T(InMax) - T(InMin) + T(1));

	while (InValue > T(InMax))
	{
		InValue -= Size;
	}

	while (InValue < T(InMin))
	{
		InValue += Size;
	}

	return InValue;
}

template <C_IntegerOrEnum T, C_IntegerOrEnum U, C_IntegerOrEnum V>
MM_NODISCARD MM_FORCEINLINE T WrapExc(T InValue, U InMin, V InMax)
{
	MM_ASSERT(T(InMin) < T(InMax));

	T Size = T(T(InMax) - T(InMin));

	while (InValue >= T(InMax))
	{
		InValue -= Size;
	}

	while (InValue < T(InMin))
	{
		InValue += Size;
	}

	return InValue;
}

template <C_Unsigned T>
MM_NODISCARD MM_FORCEINLINE constexpr T_Signed<T> Neg(T InValue)
{
	return -T_Signed<T>(InValue);
}

MM_NODISCARD MM_FORCEINLINE float FPrev(float InValue)
{
	return std::nextafter(InValue, -FLT_MAX);
}

MM_NODISCARD MM_FORCEINLINE float FNext(float InValue)
{
	return std::nextafter(InValue, FLT_MAX);
}

template <C_Numeric T, C_Numeric U>
MM_NODISCARD MM_FORCEINLINE constexpr float FDiv(T InA, U InB)
{
	return float(InA) / float(InB);
}

template <C_Integer T, C_Integer U>
MM_NODISCARD MM_FORCEINLINE constexpr T DivRoundUp(T InValue, U InDivisor)
{
	return (InValue + T(InDivisor) - 1) / T(InDivisor);
}

template <C_Unsigned T, C_Integer U>
MM_NODISCARD MM_FORCEINLINE constexpr T AlignUp(T InValue, U InAlignment)
{
	return DivRoundUp(InValue, InAlignment) * T(InAlignment);
}

template <C_Unsigned T, C_Integer U>
MM_NODISCARD MM_FORCEINLINE constexpr T AlignDown(T InValue, U InAlignment)
{
	return (InValue / T(InAlignment)) * T(InAlignment);
}

template <C_Unsigned T, C_Integer U>
MM_NODISCARD MM_FORCEINLINE constexpr bool IsAligned(T InValue, U InAlignment)
{
	return AlignDown(InValue, InAlignment) == InValue;
}

MM_NODISCARD MM_FORCEINLINE float Lerp(float InA, float InB, float InAlpha)
{
	return InA + (InB - InA) * InAlpha;
}

MM_NODISCARD MM_FORCEINLINE float LerpStable(float InA, float InB, float InAlpha)
{
	return ((InA * (1.0f - InAlpha)) + (InB * InAlpha));
}

MM_NODISCARD MM_FORCEINLINE int32 Round(float InValue)
{
	return (int32)std::roundf(InValue);
}

MM_NODISCARD MM_FORCEINLINE int32 Floor(float InValue)
{
	return (int32)std::floorf(InValue);
}

MM_NODISCARD MM_FORCEINLINE int32 Ceil(float InValue)
{
	return (int32)std::ceilf(InValue);
}

MM_NODISCARD MM_FORCEINLINE constexpr float Sat(float InValue)
{
	return Min(Max(InValue, 0.0f), 1.0f);
}

MM_NODISCARD MM_FORCEINLINE constexpr float Rcp(float InValue)
{
	return 1.0f / InValue;
}

MM_NODISCARD MM_FORCEINLINE constexpr float RcpSafe(float InValue)
{
	if (InValue == 0.0f)
	{
		return 0.0f;
	}

	return 1.0f / InValue;
}

MM_NODISCARD MM_FORCEINLINE float Sqrt(float InValue)
{
	return std::sqrtf(InValue);
}

MM_NODISCARD MM_FORCEINLINE float Pow(float InValue, float InExponent)
{
	return std::powf(InValue, InExponent);
}

MM_NODISCARD MM_FORCEINLINE float Frac(float InValue)
{
	return InValue - Floor(InValue);
}

MM_NODISCARD MM_FORCEINLINE float Fmod(float InValue, float InDivisor)
{
	return std::fmodf(InValue, InDivisor);
}

MM_NODISCARD MM_FORCEINLINE float Fwrap(float InValue, float InMin, float InMax)
{
	MM_ASSERT(InMin < InMax);

	float Size = InMax - InMin;

	while (InValue > InMax)
	{
		InValue -= Size;
	}

	while (InValue < InMin)
	{
		InValue += Size;
	}

	return InValue;
}

MM_FORCEINLINE void Modf(float InValue, int32& OutIntegral, float& OutFractional)
{
	float Integral;

	OutFractional = std::modff(InValue, &Integral);
	OutIntegral = (int32)Integral;
}

MM_NODISCARD MM_FORCEINLINE float Log(float InValue)
{
	return std::logf(InValue);
}

MM_NODISCARD MM_FORCEINLINE float Log2(float InValue)
{
	return std::log2f(InValue);
}

MM_NODISCARD MM_FORCEINLINE float Exp(float InValue)
{
	return std::expf(InValue);
}

MM_NODISCARD MM_FORCEINLINE float Exp2(float InValue)
{
	return std::exp2f(InValue);
}

MM_NODISCARD MM_FORCEINLINE constexpr int32 Trunc(float InValue)
{
	return (int32)InValue;
}

MM_NODISCARD MM_FORCEINLINE constexpr float DegToRad(float InDeg)
{
	return InDeg * 0.017453f;
}

MM_NODISCARD MM_FORCEINLINE constexpr float DegToGrad(float InDeg)
{
	return InDeg * 1.11111f;
}

MM_NODISCARD MM_FORCEINLINE constexpr float RadToDeg(float InDeg)
{
	return InDeg * 57.2958f;
}

MM_NODISCARD MM_FORCEINLINE constexpr float RadToGrad(float InDeg)
{
	return InDeg * 63.662f;
}

MM_NODISCARD MM_FORCEINLINE constexpr float MpsToKmph(float InMps)
{
	return InMps * 3.6f;
}

MM_NODISCARD MM_FORCEINLINE constexpr float KmphToMps(float InKmph)
{
	return InKmph * 0.27778f;
}

MM_NODISCARD MM_FORCEINLINE float Sin(float InValue)
{
	return DirectX::XMScalarSin(InValue);
}

MM_NODISCARD MM_FORCEINLINE float Cos(float InValue)
{
	return DirectX::XMScalarCos(InValue);
}

MM_NODISCARD MM_FORCEINLINE float Tan(float InValue)
{
	return std::tanf(InValue);
}

MM_NODISCARD MM_FORCEINLINE float ACos(float InValue)
{
	return DirectX::XMScalarACos(InValue);
}

MM_NODISCARD MM_FORCEINLINE float ASin(float InValue)
{
	return DirectX::XMScalarASin(InValue);
}

MM_NODISCARD MM_FORCEINLINE float ATan(float InValue)
{
	return std::atanf(InValue);
}

MM_FORCEINLINE void SinCos(float InValue, float& OutSin, float& OutCos)
{
	DirectX::XMScalarSinCos(&OutSin, &OutCos, InValue);
}

MM_NODISCARD MM_FORCEINLINE float ATan2(float InY, float InX)
{
	return std::atan2f(InY, InX);
}

template <C_Numeric T>
MM_NODISCARD MM_FORCEINLINE constexpr T Sign(T InValue)
{
	if (InValue < 0)
	{
		return -1;
	}
	else
	{
		return 1;
	}
}

template <C_Numeric T>
MM_NODISCARD MM_FORCEINLINE constexpr T SignZero(T InValue)
{
	if (InValue == 0)
	{
		return 0;
	}
	else if (InValue < 0)
	{
		return -1;
	}
	else
	{
		return 1;
	}
}

MM_NODISCARD MM_FORCEINLINE bool IsNearlyEqual(float InA, float InB, float InTolerance = MM_SMALL_FLOAT)
{
	return mm::Math::Abs(InB - InA) <= InTolerance;
}

MM_NODISCARD MM_FORCEINLINE bool IsNearlyZero(float InValue, float InTolerance = MM_SMALL_FLOAT)
{
	return mm::Math::Abs(InValue) <= InTolerance;
}

MM_NODISCARD MM_FORCEINLINE bool IsFinite(float InValue)
{
	return std::isfinite(InValue);
}

MM_NODISCARD MM_FORCEINLINE float NormalizeRotation(float InValue)
{
	if (Abs(InValue) > MM_PI2)
	{
		InValue -= Trunc(InValue / MM_PI2) * MM_PI2;
	}

	if (InValue > MM_PI)
	{
		InValue -= MM_PI2;
	}
	else if (InValue < -MM_PI)
	{
		InValue += MM_PI2;
	}

	return InValue;
}

MM_NODISCARD MM_FORCEINLINE float NormalizeRotation(float InValue, float InCenter)
{
	return Fwrap(InValue, InCenter - MM_PI, InCenter + MM_PI);
}

MM_NODISCARD MM_FORCEINLINE uint32 Index2D(uint32 InX, uint32 InY, uint32 InHeight)
{
	return (InX * InHeight) + InY;
}

MM_NODISCARD MM_FORCEINLINE uint32 Index3D(uint32 InX, uint32 InY, uint32 InZ, uint32 InHeight, uint32 InDepth)
{
	return (((InX * InHeight) + InY) * InDepth) + InZ;
}

MM_NODISCARD MM_FORCEINLINE float Alpha(float InValue, float InMin, float InMax)
{
	return (InValue - InMin) / (InMax - InMin);
}

MM_NODISCARD MM_FORCEINLINE float InvAlpha(float InValue, float InMin, float InMax)
{
	return (InMax - InValue) / (InMax - InMin);
}

MM_NODISCARD MM_FORCEINLINE float AlphaSafe(float InValue, float InMin, float InMax)
{
	if (InMin >= InMax)
	{
		return 0.0f;
	}

	return Alpha(InValue, InMin, InMax);
}

MM_NODISCARD MM_FORCEINLINE float InvAlphaSafe(float InValue, float InMin, float InMax)
{
	if (InMin >= InMax)
	{
		return 0.0f;
	}

	return InvAlpha(InValue, InMin, InMax);
}

MM_NODISCARD MM_FORCEINLINE float RateAlpha(float InRate, float InFrame)
{
	return 1.0f - Pow(1.0f - Sat(InRate), InFrame);
}

template <C_Numeric T, uint32 TSize>
MM_NODISCARD MM_FORCEINLINE T ArraySum(const T(&InItems)[TSize])
{
	T Sum = T(0);

	for (uint32 i = 0; i < TSize; ++i)
	{
		Sum += InItems[i];
	}

	return Sum;
}

template <C_Numeric T, uint32 TSize>
MM_NODISCARD MM_FORCEINLINE T ArrayMul(const T(&InItems)[TSize])
{
	T Mul = T(1);

	for (uint32 i = 0; i < TSize; ++i)
	{
		Mul *= InItems[i];
	}

	return Mul;
}

MM_NODISCARD float Bezier(float InPoint0, float InPoint1, float InPoint2, float InPoint3, float InTime);
MM_NODISCARD float HermitePoints(float InPoint0, float InPoint1, float InPointBefore0, float InPointAfter1, float InTime);
MM_NODISCARD float HermitePoints(float InPoint0, float InPoint1, float InPointBefore0, float InPointAfter1, float InTime0, float InTime1, float InTime);
MM_NODISCARD float HermiteSlope(float InPoint0, float InPoint1, float InSlope0, float InSlope1, float InTime);
MM_NODISCARD float HermiteSlope(float InPoint0, float InPoint1, float InSlope0, float InSlope1, float InTime0, float InTime1, float InTime);
void __vectorcall GetBoxCornersSize(mm::Vec3* OutCorners, mm::Vec3 InSize);
void __vectorcall GetBoxCornersCenterSize(mm::Vec3* OutCorners, mm::Vec3 InCenter, mm::Vec3 InSize);
void __vectorcall GetBoxCornersMinMax(mm::Vec3* OutCorners, mm::Vec3 InMin, mm::Vec3 InMax);
void __vectorcall ClosestPointLinePoint(mm::Vec3& OutPoint, mm::Vec3 InLineStart, mm::Vec3 InLineEnd, mm::Vec3 InPoint);
void __vectorcall ClosestPointsLineLine(mm::Vec3& OutPoint1, mm::Vec3& OutPoint2, mm::Vec3 InLine1Start, mm::Vec3 InLine1End, mm::Vec3 InLine2Start, mm::Vec3 InLine2End);
MM_NODISCARD bool __vectorcall TestCapsuleSphere(mm::Vec3 InCapsuleStart, mm::Vec3 InCapsuleEnd, float InCapsuleRadius, mm::Vec3 InSphereCenter, float InSphereRadius);
MM_NODISCARD bool __vectorcall TestCapsuleCapsule(mm::Vec3 InCapsuleStart1, mm::Vec3 InCapsuleEnd1, float InCapsuleRadius1, mm::Vec3 InCapsuleStart2, mm::Vec3 InCapsuleEnd2, float InCapsuleRadius2);

MM_NAMESPACE_END()
MM_NAMESPACE_END()
