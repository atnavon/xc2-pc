#include "Quat.h"

static_assert(sizeof(mm::Quat) == 16);

const mm::Quat mm::Quat::Zero = DirectX::XMVectorZero();
const mm::Quat mm::Quat::Identity = DirectX::XMQuaternionIdentity();

mm::Quat mm::Quat::RotationMatrix(mm::Mat44 InMatrix)
{
	return DirectX::XMQuaternionRotationMatrix(InMatrix.XM);
}

mm::Quat mm::Quat::Yaw(float InYaw)
{
	float CosYaw;
	float SinYaw;

	mm::Math::SinCos(InYaw * 0.5f, SinYaw, CosYaw);

	mm::Quat Q;

	Q.X = 0.0f;
	Q.Y = SinYaw;
	Q.Z = 0.0f;
	Q.W = CosYaw;

	return Q;
}

mm::Quat mm::Quat::Pitch(float InPitch)
{
	float CosPitch;
	float SinPitch;

	mm::Math::SinCos(InPitch * 0.5f, SinPitch, CosPitch);

	mm::Quat Q;

	Q.X = SinPitch;
	Q.Y = 0.0f;
	Q.Z = 0.0f;
	Q.W = CosPitch;

	return Q;
}

mm::Quat mm::Quat::Roll(float InRoll)
{
	float CosRoll;
	float SinRoll;

	mm::Math::SinCos(InRoll * 0.5f, SinRoll, CosRoll);

	mm::Quat Q;

	Q.X = 0.0f;
	Q.Y = 0.0f;
	Q.Z = SinRoll;
	Q.W = CosRoll;

	return Q;
}

mm::Quat mm::Quat::YawPitchRoll(mm::Vec3 InRotation)
{
	float CosPitch;
	float SinPitch;

	mm::Math::SinCos(InRotation.X * 0.5f, SinPitch, CosPitch);

	float CosYaw;
	float SinYaw;

	mm::Math::SinCos(InRotation.Y * 0.5f, SinYaw, CosYaw);

	float CosRoll;
	float SinRoll;

	mm::Math::SinCos(InRotation.Z * 0.5f, SinRoll, CosRoll);

	mm::Quat Q;

	Q.X = CosYaw * SinPitch * CosRoll - SinYaw * CosPitch * SinRoll;
	Q.Y = SinYaw * CosPitch * CosRoll + CosYaw * SinPitch * SinRoll;
	Q.Z = CosYaw * CosPitch * SinRoll - SinYaw * SinPitch * CosRoll;
	Q.W = CosYaw * CosPitch * CosRoll + SinYaw * SinPitch * SinRoll;

	return Q;
}

mm::Quat mm::Quat::NormalNormal(mm::Vec3 InNormal1, mm::Vec3 InNormal2)
{
	float Angle = mm::Vec3::Dot(InNormal1, InNormal2);

	if (Angle < -0.9999f)
	{
		return mm::Quat(0.0f, 1.0f, 0.0f, 0.0f);
	}

	float Length = mm::Math::Sqrt((Angle + 1.0) * 2.0f);
	mm::Vec3 Rot = mm::Vec3::Cross(InNormal1, InNormal2) / Length;

	return mm::Quat(Rot.X, Rot.Y, Rot.Z, Length * 0.5f);
}

mm::Vec3 mm::Quat::ToYawPitchRoll(mm::Quat InQuat)
{
	mm::Vec3 Angles;
	float XX = InQuat.X + InQuat.X;
	float YY = InQuat.Y + InQuat.Y;
	float ZZ = InQuat.Z + InQuat.Z;
	float XXX = InQuat.X * XX;
	float XYY = InQuat.X * YY;
	float WYY = InQuat.W * YY;
	float XZZ = InQuat.X * ZZ;
	float ZZZ = InQuat.Z * ZZ;
	float WZZ = InQuat.W * ZZ;

	Angles.Y = mm::Math::ASin(WYY - XZZ);

	if (Angles.Y >= MM_HALF_PI)
	{
		Angles.X = mm::Math::ATan2(XYY - WZZ, 1.0f - (XXX + ZZZ));
		Angles.Z = 0.0f;
	}
	else if (Angles.Y <= -MM_HALF_PI)
	{
		Angles.X = -mm::Math::ATan2(XYY - WZZ, 1.0f - (XXX + ZZZ));
		Angles.Z = 0.0f;
	}
	else
	{
		float YYY = InQuat.Y * YY;
		float YZZ = InQuat.Y * ZZ;
		float WXX = InQuat.W * XX;

		Angles.X = mm::Math::ATan2(YZZ + WXX, 1.0f - (YYY + XXX));
		Angles.Z = mm::Math::ATan2(XYY + WZZ, 1.0f - (YYY + ZZZ));
	}

	return Angles;
}

mm::Vec3 mm::Quat::ToRollPitchYaw(mm::Quat InQuat)
{
	mm::Vec3 Angles;
	float XX = InQuat.X + InQuat.X;
	float YY = InQuat.Y + InQuat.Y;
	float ZZ = InQuat.Z + InQuat.Z;
	float XZZ = InQuat.X * ZZ;
	float YYY = InQuat.Y * YY;
	float YZZ = InQuat.Y * ZZ;
	float ZZZ = InQuat.Z * ZZ;
	float WXX = InQuat.W * XX;
	float WYY = InQuat.W * YY;

	Angles.X = mm::Math::ASin(WXX - YZZ);

	if (Angles.X >= MM_HALF_PI)
	{
		Angles.Z = mm::Math::ATan2(XZZ - WYY, 1.0f - (YYY + ZZZ));
		Angles.Y = 0.0f;
	}
	else if (Angles.X <= -MM_HALF_PI)
	{
		Angles.Z = -mm::Math::ATan2(XZZ - WYY, 1.0f - (YYY + ZZZ));
		Angles.Y = 0.0f;
	}
	else
	{
		float XXX = InQuat.X * XX;
		float XYY = InQuat.X * YY;
		float WZZ = InQuat.W * ZZ;

		Angles.Z = mm::Math::ATan2(XYY + WZZ, 1.0f - (XXX + ZZZ));
		Angles.Y = mm::Math::ATan2(XZZ + WYY, 1.0f - (XXX + YYY));
	}

	return Angles;
}

float mm::Quat::ToYaw(mm::Quat InQuat)
{
	float XX = InQuat.X + InQuat.X;
	float YY = InQuat.Y + InQuat.Y;
	float ZZ = InQuat.Z + InQuat.Z;
	float XXX = InQuat.X * XX;
	float XZZ = InQuat.X * ZZ;
	float YYY = InQuat.Y * YY;
	float WYY = InQuat.W * YY;

	return mm::Math::ATan2(XZZ + WYY, 1.0f - (XXX + YYY));
}
