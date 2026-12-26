#pragma once

#include "mm.h"

#include "Col3.h"

MM_NAMESPACE(mm)

struct Col4
{
	union
	{
		struct
		{
			float R;
			float G;
			float B;
			float A;
		};
		mm::Col3 RGB;
		float V[4];
	};

	MM_FORCEINLINE Col4()
	{
	}

	MM_FORCEINLINE Col4(const DirectX::XMFLOAT4& InValue)
		: R(InValue.x)
		, G(InValue.y)
		, B(InValue.z)
		, A(InValue.w)
	{
	}

	MM_FORCEINLINE explicit Col4(float InValue)
		: R(InValue)
		, G(InValue)
		, B(InValue)
		, A(InValue)
	{
	}

	MM_FORCEINLINE Col4(mm::Col3 InCol, float InA)
		: R(InCol.R)
		, G(InCol.G)
		, B(InCol.B)
		, A(InA)
	{
	}

	MM_FORCEINLINE Col4(float InR, float InG, float InB, float InA)
		: R(InR)
		, G(InG)
		, B(InB)
		, A(InA)
	{
	}

	MM_NODISCARD MM_FORCEINLINE mm::Col4 __vectorcall operator+(mm::Col4 InCol) const
	{
		return mm::Col4(R + InCol.R, G + InCol.G, B + InCol.B, A + InCol.A);
	}

	MM_NODISCARD MM_FORCEINLINE mm::Col4 __vectorcall operator-(mm::Col4 InCol) const
	{
		return mm::Col4(R - InCol.R, G - InCol.G, B - InCol.B, A - InCol.A);
	}

	MM_NODISCARD MM_FORCEINLINE mm::Col4 __vectorcall operator*(mm::Col4 InCol) const
	{
		return mm::Col4(R * InCol.R, G * InCol.G, B * InCol.B, A * InCol.A);
	}

	MM_NODISCARD MM_FORCEINLINE mm::Col4 __vectorcall operator/(mm::Col4 InCol) const
	{
		return mm::Col4(R / InCol.R, G / InCol.G, B / InCol.B, A / InCol.A);
	}

	MM_FORCEINLINE void __vectorcall operator +=(mm::Col4 InCol)
	{
		*this = *this + InCol;
	}

	MM_FORCEINLINE void __vectorcall operator -=(mm::Col4 InCol)
	{
		*this = *this - InCol;
	}

	MM_FORCEINLINE void __vectorcall operator *=(mm::Col4 InCol)
	{
		*this = *this * InCol;
	}

	MM_FORCEINLINE void __vectorcall operator /=(mm::Col4 InCol)
	{
		*this = *this / InCol;
	}

	MM_NODISCARD MM_FORCEINLINE mm::Col4 __vectorcall operator-() const
	{
		return mm::Col4(-R, -G, -B, -A);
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

	MM_NODISCARD MM_FORCEINLINE bool __vectorcall operator ==(mm::Col4 InCol) const
	{
		return R == InCol.R and G == InCol.G and B == InCol.B and A == InCol.A;
	}

	MM_NODISCARD MM_FORCEINLINE bool __vectorcall operator !=(mm::Col4 InCol) const
	{
		return R != InCol.R or G != InCol.G or B != InCol.B or A != InCol.A;
	}

	MM_NODISCARD MM_FORCEINLINE static bool __vectorcall IsNearlyEqual(mm::Col4 InColA, mm::Col4 InColB, float InTolerance = MM_SMALL_FLOAT)
	{
		return mm::Math::IsNearlyEqual(InColA.R, InColB.R, InTolerance) and mm::Math::IsNearlyEqual(InColA.G, InColB.G, InTolerance) and mm::Math::IsNearlyEqual(InColA.B, InColB.B, InTolerance) and mm::Math::IsNearlyEqual(InColA.A, InColB.A, InTolerance);
	}

	MM_NODISCARD MM_FORCEINLINE static mm::Col4 Sat(mm::Col4 InCol)
	{
		return mm::Col4(mm::Math::Sat(InCol.R), mm::Math::Sat(InCol.G), mm::Math::Sat(InCol.B), mm::Math::Sat(InCol.A));
	}

	MM_NODISCARD MM_FORCEINLINE static uint32 RGBA(mm::Col4 InCol)
	{
		MM_ASSERT(mm::Math::IsWithin(InCol.R, 0.0f, 1.0f) and mm::Math::IsWithin(InCol.G, 0.0f, 1.0f) and mm::Math::IsWithin(InCol.B, 0.0f, 1.0f) and mm::Math::IsWithin(InCol.A, 0.0f, 1.0f));

		union
		{
			struct
			{
				uint8 R;
				uint8 G;
				uint8 B;
				uint8 A;
			};
			uint32 RGBA;
		} Union;

		Union.R = InCol.R * 255.0f;
		Union.G = InCol.G * 255.0f;
		Union.B = InCol.B * 255.0f;
		Union.A = InCol.A * 255.0f;

		return Union.RGBA;
	}

	MM_NODISCARD MM_FORCEINLINE static mm::Col4 FromRGBA(uint8 InR, uint8 InG, uint8 InB, uint8 InA)
	{
		return mm::Col4(InR / 255.0f, InG / 255.0f, InB / 255.0f, InA / 255.0f);
	}

	MM_NODISCARD MM_FORCEINLINE static mm::Col4 FromRGBA(uint32 InRGBA)
	{
		union
		{
			struct
			{
				uint8 R;
				uint8 G;
				uint8 B;
				uint8 A;
			};
			uint32 RGBA;
		} Union;

		Union.RGBA = InRGBA;

		return FromRGBA(Union.R, Union.G, Union.B, Union.A);
	}

	MM_NODISCARD MM_FORCEINLINE explicit operator mm::Col3() const
	{
		return mm::Col3(R, G, B);
	}

	MM_NODISCARD static mm::Col4 Lerp(mm::Col4 InA, mm::Col4 InB, float InAlpha);
	MM_NODISCARD static mm::Col4 LerpStable(mm::Col4 InA, mm::Col4 InB, float InAlpha);

	static const mm::Col4 Transparent;
	static const mm::Col4 White;
	static const mm::Col4 Gray;
	static const mm::Col4 Black;
	static const mm::Col4 Red;
	static const mm::Col4 Green;
	static const mm::Col4 Blue;
	static const mm::Col4 Yellow;
	static const mm::Col4 Cyan;
	static const mm::Col4 Magenta;
	static const mm::Col4 Salmon;
	static const mm::Col4 Orange;
};

MM_NAMESPACE_END()
