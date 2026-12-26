#pragma once

#include "ml.h"

MM_NAMESPACE(ml)

class DrSHUtil : public mm::NoInstance
{
public:
	MM_FORCEINLINE static mm::Mat44 __vectorcall Add(mm::Mat44 InSHMatrixA, mm::Mat44 InSHMatrixB)
	{
		InSHMatrixA.S += InSHMatrixB.S;
		InSHMatrixA.U += InSHMatrixB.U;
		InSHMatrixA.F += InSHMatrixB.F;
		InSHMatrixA.O += InSHMatrixB.O;

		return InSHMatrixA;
	}

	MM_FORCEINLINE static mm::Mat44 __vectorcall Lerp(mm::Mat44 InSHMatrixA, mm::Mat44 InSHMatrixB, float InAlpha)
	{
		InSHMatrixA.S = mm::Vec4::Lerp(InSHMatrixA.S, InSHMatrixB.S, InAlpha);
		InSHMatrixA.U = mm::Vec4::Lerp(InSHMatrixA.U, InSHMatrixB.U, InAlpha);
		InSHMatrixA.F = mm::Vec4::Lerp(InSHMatrixA.F, InSHMatrixB.F, InAlpha);
		InSHMatrixA.O = mm::Vec4::Lerp(InSHMatrixA.O, InSHMatrixB.O, InAlpha);

		return InSHMatrixA;
	}

	MM_FORCEINLINE static mm::Mat44 __vectorcall Mul(mm::Mat44 InSHMatrix, float InValue)
	{
		InSHMatrix.S *= InValue;
		InSHMatrix.U *= InValue;
		InSHMatrix.F *= InValue;
		InSHMatrix.O *= InValue;

		return InSHMatrix;
	}

	MM_FORCEINLINE static float __vectorcall CalcIrradiance(mm::Mat44 InSHMatrix, mm::Vec4 InVector)
	{
		return mm::Vec4::Dot(InVector, mm::Mat44::Transform(InSHMatrix, InVector));
	}
};

MM_NAMESPACE_END()
