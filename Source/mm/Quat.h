#pragma once

#include "mm.h"

#include "Vec3.h"

MM_NAMESPACE(mm)

struct alignas(16) Quat
{
	static const mm::Quat Zero;
	static const mm::Quat Identity;

	union
	{
		struct
		{
			float X;
			float Y;
			float Z;
			float W;
		};
		float Q[4];
		DirectX::XMVECTOR XQ;
	};

	MM_FORCEINLINE Quat()
	{
	}

	MM_FORCEINLINE Quat(DirectX::FXMVECTOR InXQ)
		: XQ(InXQ)
	{
	}

	MM_FORCEINLINE Quat(float InX, float InY, float InZ, float InW)
		: XQ(DirectX::XMVectorSet(InX, InY, InZ, InW))
	{
	}

	MM_NODISCARD MM_FORCEINLINE mm::Quat __vectorcall operator+(mm::Quat InQuat) const
	{
		return DirectX::XMVectorAdd(XQ, InQuat.XQ);
	}

	MM_NODISCARD MM_FORCEINLINE mm::Quat __vectorcall operator-(mm::Quat InQuat) const
	{
		return DirectX::XMVectorSubtract(XQ, InQuat.XQ);
	}

	MM_NODISCARD MM_FORCEINLINE mm::Quat __vectorcall operator*(mm::Quat InQuat) const
	{
		return DirectX::XMVectorMultiply(XQ, InQuat.XQ);
	}

	MM_NODISCARD MM_FORCEINLINE mm::Quat __vectorcall operator*(float InScalar) const
	{
		return DirectX::XMVectorMultiply(XQ, DirectX::XMVectorReplicate(InScalar));
	}

	MM_NODISCARD MM_FORCEINLINE mm::Quat __vectorcall operator/(mm::Quat InQuat) const
	{
		return DirectX::XMVectorDivide(XQ, InQuat.XQ);
	}

	MM_NODISCARD MM_FORCEINLINE mm::Quat __vectorcall operator/(float InScalar) const
	{
		return DirectX::XMVectorDivide(XQ, DirectX::XMVectorReplicate(InScalar));
	}

	MM_FORCEINLINE void __vectorcall operator +=(mm::Quat InQuat)
	{
		XQ = DirectX::XMVectorAdd(XQ, InQuat.XQ);
	}

	MM_FORCEINLINE void __vectorcall operator -=(mm::Quat InQuat)
	{
		XQ = DirectX::XMVectorSubtract(XQ, InQuat.XQ);
	}

	MM_FORCEINLINE void __vectorcall operator *=(mm::Quat InQuat)
	{
		XQ = DirectX::XMVectorMultiply(XQ, InQuat.XQ);
	}

	MM_FORCEINLINE void __vectorcall operator *=(float InScalar)
	{
		XQ = DirectX::XMVectorMultiply(XQ, DirectX::XMVectorReplicate(InScalar));
	}

	MM_FORCEINLINE void __vectorcall operator /=(mm::Quat InQuat)
	{
		XQ = DirectX::XMVectorDivide(XQ, InQuat.XQ);
	}

	MM_FORCEINLINE void __vectorcall operator /=(float InScalar)
	{
		XQ = DirectX::XMVectorDivide(XQ, DirectX::XMVectorReplicate(InScalar));
	}

	MM_NODISCARD MM_FORCEINLINE mm::Quat __vectorcall operator-() const
	{
		return DirectX::XMVectorNegate(XQ);
	}

	MM_NODISCARD MM_FORCEINLINE bool __vectorcall operator ==(mm::Quat InQuat) const
	{
		return DirectX::XMQuaternionEqual(XQ, InQuat.XQ);
	}

	MM_NODISCARD MM_FORCEINLINE bool __vectorcall operator !=(mm::Quat InQuat) const
	{
		return DirectX::XMQuaternionNotEqual(XQ, InQuat.XQ);
	}

	MM_NODISCARD static mm::Quat __vectorcall RotationMatrix(mm::Mat44 InMatrix);

	MM_NODISCARD MM_FORCEINLINE static mm::Quat __vectorcall RollPitchYaw(mm::Vec3 InRotation)
	{
		return DirectX::XMQuaternionRotationRollPitchYawFromVector(InRotation.XV);
	}

	MM_NODISCARD static mm::Quat __vectorcall Yaw(float InYaw);
	MM_NODISCARD static mm::Quat __vectorcall Pitch(float InPitch);
	MM_NODISCARD static mm::Quat __vectorcall Roll(float InRoll);
	MM_NODISCARD static mm::Quat __vectorcall YawPitchRoll(mm::Vec3 InRotation);
	MM_NODISCARD static mm::Quat __vectorcall NormalNormal(mm::Vec3 InNormal1, mm::Vec3 InNormal2);

	MM_NODISCARD static mm::Quat __vectorcall NormalVector(mm::Vec3 InNormal, mm::Vec3 InVector)
	{
		return NormalNormal(InNormal, DirectX::XMVector3Normalize(InVector.XV));
	}

	MM_NODISCARD static mm::Quat __vectorcall VectorVector(mm::Vec3 InVector1, mm::Vec3 InVector2)
	{
		return NormalNormal(DirectX::XMVector3Normalize(InVector1.XV), DirectX::XMVector3Normalize(InVector2.XV));
	}

	MM_NODISCARD static mm::Quat __vectorcall VectorNormal(mm::Vec3 InVector, mm::Vec3 InNormal)
	{
		return NormalNormal(DirectX::XMVector3Normalize(InVector.XV), InNormal.XV);
	}

	MM_NODISCARD MM_FORCEINLINE static mm::Quat __vectorcall AxisAngle(mm::Vec3 InAxis, float InAngle)
	{
		return DirectX::XMQuaternionRotationNormal(DirectX::XMVector3Normalize(InAxis.XV), InAngle);
	}

	MM_NODISCARD MM_FORCEINLINE static mm::Quat __vectorcall NormalAngle(mm::Vec3 InAxis, float InAngle)
	{
		return DirectX::XMQuaternionRotationNormal(InAxis.XV, InAngle);
	}

	MM_NODISCARD MM_FORCEINLINE static mm::Quat __vectorcall Mul(mm::Quat InQuatA, mm::Quat InQuatB)
	{
		return DirectX::XMQuaternionMultiply(InQuatA.XQ, InQuatB.XQ);
	}

	MM_NODISCARD MM_FORCEINLINE static mm::Quat __vectorcall Invert(mm::Quat InQuat)
	{
		return DirectX::XMQuaternionInverse(InQuat.XQ);
	}

	MM_NODISCARD MM_FORCEINLINE static mm::Quat __vectorcall Conjugate(mm::Quat InQuat)
	{
		return DirectX::XMQuaternionConjugate(InQuat.XQ);
	}

	MM_NODISCARD MM_FORCEINLINE static mm::Vec3 __vectorcall Rotate(mm::Quat InQuat, mm::Vec3 InVec)
	{
		return DirectX::XMVector3Rotate(InVec.XV, InQuat.XQ);
	}

	MM_NODISCARD MM_FORCEINLINE static mm::Vec3 __vectorcall InverseRotate(mm::Quat InQuat, mm::Vec3 InVec)
	{
		return DirectX::XMVector3InverseRotate(InVec.XV, InQuat.XQ);
	}

	MM_NODISCARD MM_FORCEINLINE static mm::Quat __vectorcall Canonicalize(mm::Quat InQuat)
	{
		if (InQuat.W < 0.0f)
		{
			return -InQuat;
		}
		else
		{
			return InQuat;
		}
	}

	MM_NODISCARD MM_FORCEINLINE static mm::Quat __vectorcall Shortest(mm::Quat InQuat, mm::Quat InRefQuat)
	{
		if (mm::Quat::Dot(InQuat, InRefQuat) < 0.0f)
		{
			return -InQuat;
		}
		else
		{
			return InQuat;
		}
	}

	MM_NODISCARD MM_FORCEINLINE static float __vectorcall Length(mm::Quat InQuat)
	{
		return DirectX::XMVectorGetX(DirectX::XMQuaternionLength(InQuat.XQ));
	}

	MM_NODISCARD MM_FORCEINLINE static float __vectorcall LengthSqr(mm::Quat InQuat)
	{
		return DirectX::XMVectorGetX(DirectX::XMQuaternionLengthSq(InQuat.XQ));
	}

	MM_NODISCARD MM_FORCEINLINE static mm::Quat __vectorcall Normalize(mm::Quat InQuat)
	{
		return DirectX::XMQuaternionNormalize(InQuat.XQ);
	}

	MM_NODISCARD MM_FORCEINLINE static float __vectorcall Dot(mm::Quat InQuatA, mm::Quat InQuatB)
	{
		return DirectX::XMVectorGetX(DirectX::XMQuaternionDot(InQuatA.XQ, InQuatB.XQ));
	}

	MM_NODISCARD MM_FORCEINLINE static float __vectorcall Angle(mm::Quat InQuatA, mm::Quat InQuatB)
	{
		return mm::Math::ACos(Dot(InQuatA, InQuatB)) * 2.0f;
	}

	MM_NODISCARD MM_FORCEINLINE static mm::Quat __vectorcall Lerp(mm::Quat InQuatA, mm::Quat InQuatB, float InAlpha)
	{
		return DirectX::XMVectorLerp(InQuatA.XQ, InQuatB.XQ, InAlpha);
	}

	MM_NODISCARD MM_FORCEINLINE static mm::Quat __vectorcall Nlerp(mm::Quat InQuatA, mm::Quat InQuatB, float InAlpha)
	{
		return DirectX::XMQuaternionNormalize(DirectX::XMVectorLerp(InQuatA.XQ, InQuatB.XQ, InAlpha));
	}

	MM_NODISCARD MM_FORCEINLINE static mm::Quat __vectorcall NlerpShortest(mm::Quat InQuatA, mm::Quat InQuatB, float InAlpha)
	{
		return Nlerp(InQuatA, Shortest(InQuatB, InQuatA), InAlpha);
	}

	MM_NODISCARD MM_FORCEINLINE static mm::Quat __vectorcall Slerp(mm::Quat InQuatA, mm::Quat InQuatB, float InAlpha)
	{
		return DirectX::XMQuaternionSlerp(InQuatA.XQ, InQuatB.XQ, InAlpha);
	}

	MM_NODISCARD MM_FORCEINLINE static mm::Quat __vectorcall SlerpShortest(mm::Quat InQuatA, mm::Quat InQuatB, float InAlpha)
	{
		return Slerp(InQuatA, Shortest(InQuatB, InQuatA), InAlpha);
	}

	MM_NODISCARD MM_FORCEINLINE static mm::Vec3 __vectorcall GetAxis(mm::Quat InQuat)
	{
		return InQuat.XQ;
	}

	MM_NODISCARD MM_FORCEINLINE static float __vectorcall GetAngle(mm::Quat InQuat)
	{
		return mm::Math::ACos(InQuat.W) * 2.0f;
	}

	MM_FORCEINLINE static void __vectorcall ToNormalAngle(mm::Quat InQuat, mm::Vec3& OutNormal, float& OutAngle)
	{
		mm::Vec3 Axis = InQuat.XQ;
		float HalfAngle = mm::Math::ACos(InQuat.W);
		float SinHalfAngle = mm::Math::Sin(HalfAngle);

		if (mm::Math::IsNearlyZero(SinHalfAngle))
		{
			OutNormal = mm::Vec3::Zero;
		}
		else
		{
			OutNormal = Axis / SinHalfAngle;
		}

		OutAngle = HalfAngle * 2.0f;
	}

	MM_NODISCARD static mm::Vec3 __vectorcall ToYawPitchRoll(mm::Quat InQuat);
	MM_NODISCARD static mm::Vec3 __vectorcall ToRollPitchYaw(mm::Quat InQuat);
	MM_NODISCARD static float __vectorcall ToYaw(mm::Quat InQuat);

	MM_NODISCARD MM_FORCEINLINE static bool __vectorcall IsNearlyEqual(mm::Quat InQuatA, mm::Quat InQuatB, float InTolerance = MM_SMALL_FLOAT)
	{
		return mm::Math::IsNearlyEqual(InQuatA.X, InQuatB.X, InTolerance) and mm::Math::IsNearlyEqual(InQuatA.Y, InQuatB.Y, InTolerance) and mm::Math::IsNearlyEqual(InQuatA.Z, InQuatB.Z, InTolerance) and mm::Math::IsNearlyEqual(InQuatA.W, InQuatB.W, InTolerance);
	}

	MM_NODISCARD MM_FORCEINLINE static bool __vectorcall IsFinite(mm::Quat InVec)
	{
		return not DirectX::XMQuaternionIsInfinite(InVec.XQ) and not DirectX::XMQuaternionIsNaN(InVec.XQ);
	}
};

MM_NAMESPACE_END()
