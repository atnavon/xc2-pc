#pragma once

#include "mm.h"

MM_NAMESPACE(mm)

struct Col3
{
	union
	{
		struct
		{
			float R;
			float G;
			float B;
		};
		float V[3];
	};

	MM_FORCEINLINE Col3()
	{
	}

	MM_FORCEINLINE Col3(const DirectX::XMFLOAT3& InValue)
		: R(InValue.x)
		, G(InValue.y)
		, B(InValue.z)
	{
	}

	MM_FORCEINLINE explicit Col3(float InValue)
		: R(InValue)
		, G(InValue)
		, B(InValue)
	{
	}

	MM_FORCEINLINE Col3(float InR, float InG, float InB)
		: R(InR)
		, G(InG)
		, B(InB)
	{
	}

	MM_NODISCARD MM_FORCEINLINE mm::Col3 __vectorcall operator+(mm::Col3 InCol) const
	{
		return mm::Col3(R + InCol.R, G + InCol.G, B + InCol.B);
	}

	MM_NODISCARD MM_FORCEINLINE mm::Col3 __vectorcall operator-(mm::Col3 InCol) const
	{
		return mm::Col3(R - InCol.R, G - InCol.G, B - InCol.B);
	}

	MM_NODISCARD MM_FORCEINLINE mm::Col3 __vectorcall operator*(mm::Col3 InCol) const
	{
		return mm::Col3(R * InCol.R, G * InCol.G, B * InCol.B);
	}

	MM_NODISCARD MM_FORCEINLINE mm::Col3 __vectorcall operator/(mm::Col3 InCol) const
	{
		return mm::Col3(R / InCol.R, G / InCol.G, B / InCol.B);
	}

	MM_FORCEINLINE void __vectorcall operator +=(mm::Col3 InCol)
	{
		*this = *this + InCol;
	}

	MM_FORCEINLINE void __vectorcall operator -=(mm::Col3 InCol)
	{
		*this = *this - InCol;
	}

	MM_FORCEINLINE void __vectorcall operator *=(mm::Col3 InCol)
	{
		*this = *this * InCol;
	}

	MM_FORCEINLINE void __vectorcall operator /=(mm::Col3 InCol)
	{
		*this = *this / InCol;
	}

	MM_NODISCARD MM_FORCEINLINE mm::Col3 __vectorcall operator-() const
	{
		return mm::Col3(-R, -G, -B);
	}

	MM_FORCEINLINE float& __vectorcall operator[](uint32 InIndex)
	{
		MM_ASSERT(InIndex < 3);

		return V[InIndex];
	}

	MM_FORCEINLINE const float& __vectorcall operator[](uint32 InIndex) const
	{
		MM_ASSERT(InIndex < 3);

		return V[InIndex];
	}

	MM_NODISCARD MM_FORCEINLINE bool __vectorcall operator ==(mm::Col3 InCol) const
	{
		return R == InCol.R and G == InCol.G and B == InCol.B;
	}

	MM_NODISCARD MM_FORCEINLINE bool __vectorcall operator !=(mm::Col3 InCol) const
	{
		return R != InCol.R or G != InCol.G or B != InCol.B;
	}

	MM_NODISCARD MM_FORCEINLINE static mm::Col3 __vectorcall Pow(mm::Col3 InCol, float InScalar)
	{
		return mm::Col3(mm::Math::Pow(InCol.R, InScalar), mm::Math::Pow(InCol.G, InScalar), mm::Math::Pow(InCol.B, InScalar));
	}

	MM_NODISCARD MM_FORCEINLINE static bool __vectorcall IsNearlyEqual(mm::Col3 InColA, mm::Col3 InColB, float InTolerance = MM_SMALL_FLOAT)
	{
		return mm::Math::IsNearlyEqual(InColA.R, InColB.R, InTolerance) and mm::Math::IsNearlyEqual(InColA.G, InColB.G, InTolerance) and mm::Math::IsNearlyEqual(InColA.B, InColB.B, InTolerance);
	}

	MM_NODISCARD static mm::Col3 Lerp(mm::Col3 InA, mm::Col3 InB, float InAlpha);
	MM_NODISCARD static mm::Col3 LerpStable(mm::Col3 InA, mm::Col3 InB, float InAlpha);

	MM_NODISCARD MM_FORCEINLINE static uint32 RGBA(mm::Col3 InCol)
	{
		MM_ASSERT(mm::Math::IsWithin(InCol.R, 0.0f, 1.0f) and mm::Math::IsWithin(InCol.G, 0.0f, 1.0f) and mm::Math::IsWithin(InCol.B, 0.0f, 1.0f));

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
		Union.A = 255;

		return Union.RGBA;
	}

	MM_NODISCARD MM_FORCEINLINE static mm::Col3 FromRGB(uint8 InR, uint8 InG, uint8 InB)
	{
		return mm::Col3(InR / 255.0f, InG / 255.0f, InB / 255.0f);
	}

	MM_NODISCARD MM_FORCEINLINE static mm::Col3 FromRGBA(uint32 InRGBA)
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

		return FromRGB(Union.R, Union.G, Union.B);
	}

	static const mm::Col3 White;
	static const mm::Col3 Gray;
	static const mm::Col3 Black;
	static const mm::Col3 Red;
	static const mm::Col3 Green;
	static const mm::Col3 Blue;
	static const mm::Col3 Yellow;
	static const mm::Col3 Cyan;
	static const mm::Col3 Magenta;
	static const mm::Col3 Salmon;
	static const mm::Col3 Orange;
};

MM_NAMESPACE_END()
