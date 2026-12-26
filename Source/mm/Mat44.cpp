#include "Mat44.h"

static_assert(sizeof(mm::Mat44) == 64);

const mm::Mat44 mm::Mat44::Identity = DirectX::XMMatrixIdentity();

mm::Mat44 mm::Mat44::YawPitchRoll(mm::Vec3 InRotation)
{
	float CosPitch;
	float SinPitch;

	mm::Math::SinCos(InRotation.X, SinPitch, CosPitch);

	float CosYaw;
	float SinYaw;

	mm::Math::SinCos(InRotation.Y, SinYaw, CosYaw);

	float CosRoll;
	float SinRoll;

	mm::Math::SinCos(InRotation.Z, SinRoll, CosRoll);

	mm::Mat44 M;

	M.S.X = CosYaw * CosRoll;
	M.S.Y = CosYaw * SinRoll;
	M.S.Z = -SinYaw;
	M.S.W = 0.0f;

	M.U.X = (SinPitch * SinYaw * CosRoll) - (CosPitch * SinRoll);
	M.U.Y = (SinPitch * SinYaw * SinRoll) + (CosPitch * CosRoll);
	M.U.Z = SinPitch * CosYaw;
	M.U.W = 0.0f;

	M.F.X = (SinPitch * SinRoll) + (CosPitch * SinYaw * CosRoll);
	M.F.Y = (CosPitch * SinYaw * SinRoll) - (SinPitch * CosRoll);
	M.F.Z = CosPitch * CosYaw;
	M.F.W = 0.0f;

	M.O.X = 0.0f;
	M.O.Y = 0.0f;
	M.O.Z = 0.0f;
	M.O.W = 1.0f;

	return M;
}

mm::Vec3 mm::Mat44::ToYawPitchRoll(mm::Mat44 InMat)
{
	mm::Vec3 Angles;

	Angles.Y = mm::Math::ASin(-InMat.S.Z);

	if (Angles.Y >= MM_HALF_PI)
	{
		Angles.X = mm::Math::ATan2(InMat.U.X, InMat.U.Y);
		Angles.Z = 0.0f;
	}
	else if (Angles.Y <= -MM_HALF_PI)
	{
		Angles.X = -mm::Math::ATan2(InMat.U.X, InMat.U.Y);
		Angles.Z = 0.0f;
	}
	else
	{
		Angles.X = mm::Math::ATan2(InMat.U.Z, InMat.F.Z);
		Angles.Z = mm::Math::ATan2(InMat.S.Y, InMat.S.X);
	}

	return Angles;
}

mm::Vec3 mm::Mat44::ToRollPitchYaw(mm::Mat44 InMat)
{
	mm::Vec3 Angles;

	Angles.X = mm::Math::ASin(-InMat.F.Y);

	if (Angles.X >= MM_HALF_PI)
	{
		Angles.Z = mm::Math::ATan2(InMat.S.Z, InMat.S.X);
		Angles.Y = 0.0f;
	}
	else if (Angles.X <= -MM_HALF_PI)
	{
		Angles.Z = -mm::Math::ATan2(InMat.S.Z, InMat.S.X);
		Angles.Y = 0.0f;
	}
	else
	{
		Angles.Z = mm::Math::ATan2(InMat.S.Y, InMat.U.Y);
		Angles.Y = mm::Math::ATan2(InMat.F.X, InMat.F.Z);
	}

	return Angles;
}

mm::Mat44 mm::Mat44::Perspective(float InFovRadians, float InAspectRatio, float InNear, float InFar)
{
	mm::Mat44 Matrix;

	mm::Mem::ZeroN(&Matrix, 1);

	float TanHalfFov = mm::Math::Tan(InFovRadians * 0.5f);

	Matrix.S.X = 1.0f / (TanHalfFov * InAspectRatio);
	Matrix.U.Y = 1.0f / TanHalfFov;
	Matrix.F.Z = -(InNear + InFar) / (InFar - InNear);
	Matrix.F.W = -1.0f;
	Matrix.O.Z = -(2.0f * InNear * InFar) / (InFar - InNear);

	return Matrix;
}

mm::Mat44 mm::Mat44::Ortographic(float InLeft, float InRight, float InBottom, float InTop, float InNear, float InFar)
{
	mm::Mat44 Matrix;

	mm::Mem::ZeroN(&Matrix, 1);

	Matrix.S.X = 2.0f / (InRight - InLeft);
	Matrix.U.Y = 2.0f / (InTop - InBottom);
	Matrix.O.X = -(InLeft + InRight) / (InRight - InLeft);
	Matrix.O.Y = -(InBottom + InTop) / (InTop - InBottom);
	Matrix.O.W = 1.0f;
	Matrix.F.Z = -2.0f / (InFar - InNear);
	Matrix.O.Z = -(InNear + InFar) / (InFar - InNear);

	return Matrix;
}
