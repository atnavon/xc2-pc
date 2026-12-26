#pragma once

#include "mm.h"

#include "Quat.h"
#include "Vec3.h"
#include "Vec4.h"

MM_NAMESPACE(mm)

struct alignas(16) Mat44
{
	static const mm::Mat44 Identity;

	union
	{
		struct
		{
			union
			{
				mm::Vec4 S;
			};
			union
			{
				mm::Vec4 U;
			};
			union
			{
				mm::Vec4 F;
			};
			union
			{
				mm::Vec4 O;
			};
		};
		float M[16];
		DirectX::XMMATRIX XM;
	};

	MM_FORCEINLINE Mat44()
	{
	}

	MM_FORCEINLINE Mat44(DirectX::FXMMATRIX InXM)
		: XM(InXM)
	{
	}

	MM_FORCEINLINE Mat44(const DirectX::XMFLOAT3X3& InValue)
		: XM(DirectX::XMLoadFloat3x3(&InValue))
	{
	}

	MM_FORCEINLINE Mat44(const DirectX::XMFLOAT3X4& InValue)
		: XM(DirectX::XMLoadFloat3x4(&InValue))
	{
	}

	MM_FORCEINLINE Mat44(const DirectX::XMFLOAT4X4& InValue)
		: XM(DirectX::XMLoadFloat4x4(&InValue))
	{
	}

	MM_FORCEINLINE explicit Mat44(float* InValue)
		: XM(DirectX::XMLoadFloat4x4(mm::PtrCast<DirectX::XMFLOAT4X4>(InValue)))
	{
	}

	MM_FORCEINLINE Mat44(const mm::Vec3& InSide, const mm::Vec3& InUp, const mm::Vec3& InFront)
		: S(mm::Vec4(InSide, 0.0f))
		, U(mm::Vec4(InUp, 0.0f))
		, F(mm::Vec4(InFront, 0.0f))
		, O(mm::Vec4::UnitW)
	{
	}

	MM_FORCEINLINE Mat44(const mm::Vec3& InSide, const mm::Vec3& InUp, const mm::Vec3& InFront, const mm::Vec3& InOrigin)
		: S(mm::Vec4(InSide, 0.0f))
		, U(mm::Vec4(InUp, 0.0f))
		, F(mm::Vec4(InFront, 0.0f))
		, O(mm::Vec4(InOrigin, 1.0f))
	{
	}

	MM_NODISCARD MM_FORCEINLINE static mm::Mat44 __vectorcall Rotation(mm::Quat InQuat)
	{
		return DirectX::XMMatrixRotationQuaternion(InQuat.XQ);
	}

	MM_NODISCARD MM_FORCEINLINE static mm::Mat44 __vectorcall Pitch(float InRotation)
	{
		return DirectX::XMMatrixRotationX(InRotation);
	}

	MM_NODISCARD MM_FORCEINLINE static mm::Mat44 __vectorcall Yaw(float InRotation)
	{
		return DirectX::XMMatrixRotationY(InRotation);
	}

	MM_NODISCARD MM_FORCEINLINE static mm::Mat44 __vectorcall Roll(float InRotation)
	{
		return DirectX::XMMatrixRotationZ(InRotation);
	}

	MM_NODISCARD MM_FORCEINLINE static mm::Mat44 __vectorcall RotationMatrix(mm::Mat44 InMat)
	{
		mm::Mat44 Matrix;

		SetRotationInline(Matrix, InMat);
		SetTranslationInline(Matrix, mm::Vec3::Zero);

		return Matrix;
	}

	MM_NODISCARD MM_FORCEINLINE static mm::Mat44 __vectorcall RotationMatrixTranslation(mm::Mat44 InMat, mm::Vec3 InTranslation)
	{
		mm::Mat44 Matrix;

		SetRotationInline(Matrix, InMat);
		SetTranslationInline(Matrix, InTranslation);

		return Matrix;
	}

	MM_NODISCARD MM_FORCEINLINE static mm::Mat44 __vectorcall RotationAxis(mm::Vec3 InAxis, float InAngle)
	{
		return DirectX::XMMatrixRotationAxis(InAxis.XV, InAngle);
	}

	MM_NODISCARD MM_FORCEINLINE static mm::Mat44 __vectorcall RotationNormal(mm::Vec3 InNormal, float InAngle)
	{
		return DirectX::XMMatrixRotationNormal(InNormal.XV, InAngle);
	}

	MM_NODISCARD MM_FORCEINLINE static mm::Mat44 __vectorcall Translation(mm::Vec3 InTranslation)
	{
		return DirectX::XMMatrixTranslationFromVector(InTranslation.XV);
	}

	MM_NODISCARD MM_FORCEINLINE static mm::Mat44 __vectorcall Scaling(float InScale)
	{
		return DirectX::XMMatrixScaling(InScale, InScale, InScale);
	}

	MM_NODISCARD MM_FORCEINLINE static mm::Mat44 __vectorcall Scaling(mm::Vec3 InScale)
	{
		return DirectX::XMMatrixScalingFromVector(InScale.XV);
	}

	MM_NODISCARD MM_FORCEINLINE static mm::Mat44 __vectorcall RotationTranslation(mm::Quat InRotation, mm::Vec3 InTranslation)
	{
		mm::Mat44 Matrix = mm::Mat44::Rotation(InRotation);

		SetTranslationInline(Matrix, InTranslation);

		return Matrix;
	}

	MM_NODISCARD MM_FORCEINLINE static mm::Mat44 __vectorcall RotationTranslationScaling(mm::Quat InRotation, mm::Vec3 InTranslation, mm::Vec3 InScale)
	{
		mm::Mat44 Matrix = mm::Mat44::Rotation(InRotation);

		ScaleInline(Matrix, InScale);
		SetTranslationInline(Matrix, InTranslation);

		return Matrix;
	}

	MM_NODISCARD MM_FORCEINLINE static mm::Mat44 __vectorcall TranslationScaling(mm::Vec3 InTranslation, mm::Vec3 InScale)
	{
		mm::Mat44 Matrix = mm::Mat44::Scaling(InScale);

		SetTranslationInline(Matrix, InTranslation);

		return Matrix;
	}

	MM_NODISCARD MM_FORCEINLINE static mm::Mat44 __vectorcall RollPitchYaw(mm::Vec3 InRotation)
	{
		return DirectX::XMMatrixRotationRollPitchYawFromVector(InRotation.XV);
	}

	MM_NODISCARD MM_FORCEINLINE static mm::Mat44 __vectorcall RollPitchYawTranslation(mm::Vec3 InRotation, mm::Vec3 InTranslation)
	{
		mm::Mat44 Matrix = RollPitchYaw(InRotation);

		SetTranslationInline(Matrix, InTranslation);

		return Matrix;
	}

	MM_NODISCARD static mm::Mat44 __vectorcall YawPitchRoll(mm::Vec3 InRotation);

	MM_NODISCARD MM_FORCEINLINE static mm::Mat44 __vectorcall YawPitchRollTranslation(mm::Vec3 InRotation, mm::Vec3 InTranslation)
	{
		mm::Mat44 Matrix = YawPitchRoll(InRotation);

		SetTranslationInline(Matrix, InTranslation);

		return Matrix;
	}

	MM_NODISCARD MM_FORCEINLINE static mm::Mat44 __vectorcall View(mm::Vec3 InEye, mm::Vec3 InAt, float InRoll)
	{
		mm::Vec3 InvViewVector = InEye - InAt;

		if (mm::Math::IsNearlyZero(InvViewVector.X) and mm::Math::IsNearlyZero(InvViewVector.Z))
		{
			if (InvViewVector.Y > 0.0f)
			{
				return mm::Mat44(mm::Vec3::UnitX, mm::Vec3::UnitZ, -mm::Vec3::UnitY, mm::Vec3(-InEye.X, InEye.Z, -InEye.Y));
			}
			else
			{
				return mm::Mat44(mm::Vec3::UnitX, -mm::Vec3::UnitZ, mm::Vec3::UnitY, mm::Vec3(-InEye.X, -InEye.Z, InEye.Y));
			}
		}
		else
		{
			mm::Vec3 Up = mm::Vec3::Normalize(mm::Quat::Rotate(mm::Quat::Normalize(mm::Quat::AxisAngle(InvViewVector, InRoll)), mm::Vec3::UnitY));

			return LookAt(InEye, InAt, Up);
		}
	}

	MM_NODISCARD MM_FORCEINLINE static mm::Mat44 __vectorcall LookAt(mm::Vec3 InEye, mm::Vec3 InAt, mm::Vec3 InUp = mm::Vec3::UnitY)
	{
		return DirectX::XMMatrixLookAtRH(InEye.XV, InAt.XV, InUp.XV);
	}

	MM_NODISCARD MM_FORCEINLINE static mm::Mat44 __vectorcall LookTo(mm::Vec3 InEye, mm::Vec3 InTo, mm::Vec3 InUp = mm::Vec3::UnitY)
	{
		return DirectX::XMMatrixLookToRH(InEye.XV, InTo.XV, InUp.XV);
	}

	MM_NODISCARD MM_FORCEINLINE static mm::Vec3 __vectorcall GetSide(mm::Mat44 InMat)
	{
		return InMat.S.XV;
	}

	MM_NODISCARD MM_FORCEINLINE static mm::Vec3 __vectorcall GetUp(mm::Mat44 InMat)
	{
		return InMat.U.XV;
	}

	MM_NODISCARD MM_FORCEINLINE static mm::Vec3 __vectorcall GetForward(mm::Mat44 InMat)
	{
		return InMat.F.XV;
	}

	MM_NODISCARD MM_FORCEINLINE static mm::Vec3 __vectorcall GetTranslation(mm::Mat44 InMat)
	{
		return InMat.O.XV;
	}

	MM_NODISCARD MM_FORCEINLINE static mm::Mat44 __vectorcall GetRotation(mm::Mat44 InMat)
	{
		return mm::Mat44(InMat.S.XV, InMat.U.XV, InMat.F.XV);
	}

	MM_NODISCARD MM_FORCEINLINE static mm::Vec3 __vectorcall GetScale(mm::Mat44 InMat)
	{
		DirectX::XMVECTOR Scale;
		DirectX::XMVECTOR Rotation;
		DirectX::XMVECTOR Translation;

		DirectX::XMMatrixDecompose(&Scale, &Rotation, &Translation, InMat.XM);

		return Scale;
	}

	MM_FORCEINLINE static void __vectorcall SetRotationInline(mm::Mat44& InOutMat, mm::Mat44 InRotationMatrix)
	{
		InOutMat.S = InRotationMatrix.S;
		InOutMat.U = InRotationMatrix.U;
		InOutMat.F = InRotationMatrix.F;
	}

	MM_FORCEINLINE static void __vectorcall SetTranslationInline(mm::Mat44& InOutMat, mm::Vec3 InTranslation)
	{
		InOutMat.O.X = InTranslation.X;
		InOutMat.O.Y = InTranslation.Y;
		InOutMat.O.Z = InTranslation.Z;
		InOutMat.O.W = 1.0f;
	}

	MM_NODISCARD MM_FORCEINLINE static mm::Mat44 __vectorcall Translate(const mm::Mat44& InMat, mm::Vec3 InTranslation)
	{
		mm::Mat44 Matrix = InMat;

		mm::Mat44::TranslateInline(Matrix, InTranslation);

		return Matrix;
	}

	MM_FORCEINLINE static void __vectorcall TranslateInline(mm::Mat44& InOutMat, mm::Vec3 InTranslation)
	{
		InOutMat.O.XV = DirectX::XMVectorAdd(InOutMat.O.XV, DirectX::XMVectorSetW(InTranslation.XV, 0.0f));
	}

	MM_NODISCARD MM_FORCEINLINE static mm::Mat44 __vectorcall Scale(const mm::Mat44& InMat, mm::Vec3 InScale)
	{
		mm::Mat44 Matrix = InMat;

		mm::Mat44::ScaleInline(Matrix, InScale);

		return Matrix;
	}

	MM_FORCEINLINE static void __vectorcall ScaleInline(mm::Mat44& InOutMat, float InScale)
	{
		ScaleInline(InOutMat, mm::Vec3(InScale));
	}

	MM_FORCEINLINE static void __vectorcall ScaleInline(mm::Mat44& InOutMat, mm::Vec3 InScale)
	{
		InOutMat.S.X *= InScale.X;
		InOutMat.S.Y *= InScale.X;
		InOutMat.S.Z *= InScale.X;
		InOutMat.U.X *= InScale.Y;
		InOutMat.U.Y *= InScale.Y;
		InOutMat.U.Z *= InScale.Y;
		InOutMat.F.X *= InScale.Z;
		InOutMat.F.Y *= InScale.Z;
		InOutMat.F.Z *= InScale.Z;
	}

	MM_NODISCARD MM_FORCEINLINE static mm::Mat44 __vectorcall Transpose(mm::Mat44 InMat)
	{
		return DirectX::XMMatrixTranspose(InMat.XM);
	}

	MM_NODISCARD MM_FORCEINLINE static mm::Mat44 __vectorcall Invert(mm::Mat44 InMat)
	{
		return DirectX::XMMatrixInverse(nullptr, InMat.XM);
	}

	MM_NODISCARD MM_FORCEINLINE static mm::Mat44 __vectorcall Mul(const mm::Mat44& InMatA, const mm::Mat44& InMatB)
	{
		return DirectX::XMMatrixMultiply(InMatA.XM, InMatB.XM);
	}

	MM_NODISCARD MM_FORCEINLINE static mm::Vec3 __vectorcall TransformPos(const mm::Mat44& InMat, mm::Vec3 InPos)
	{
		return DirectX::XMVector3Transform(InPos.XV, InMat.XM);
	}

	MM_NODISCARD MM_FORCEINLINE static mm::Vec3 __vectorcall TransformDir(const mm::Mat44& InMat, mm::Vec3 InDir)
	{
		return DirectX::XMVector3TransformNormal(InDir.XV, InMat.XM);
	}

	MM_NODISCARD MM_FORCEINLINE static mm::Vec3 __vectorcall TransformCoord(const mm::Mat44& InMat, mm::Vec3 InPos)
	{
		return DirectX::XMVector3TransformCoord(InPos.XV, InMat.XM);
	}

	MM_NODISCARD MM_FORCEINLINE static mm::Vec4 __vectorcall Transform(const mm::Mat44& InMat, mm::Vec4 InVec)
	{
		return DirectX::XMVector4Transform(InVec.XV, InMat.XM);
	}

	MM_NODISCARD MM_FORCEINLINE static float __vectorcall Length(mm::Mat44 InMat)
	{
		return mm::Vec3::Length(GetSide(InMat) + GetUp(InMat) + GetForward(InMat)) * 0.57735f;
	}

	MM_NODISCARD static mm::Vec3 __vectorcall ToYawPitchRoll(mm::Mat44 InMat);
	MM_NODISCARD static mm::Vec3 __vectorcall ToRollPitchYaw(mm::Mat44 InMat);

	MM_NODISCARD MM_FORCEINLINE static bool __vectorcall IsFinite(mm::Mat44 InMat)
	{
		return not DirectX::XMMatrixIsInfinite(InMat.XM) and not DirectX::XMMatrixIsNaN(InMat.XM);
	}

	MM_NODISCARD static mm::Mat44 Perspective(float InFovRadians, float InAspectRatio, float InNear, float InFar);
	MM_NODISCARD static mm::Mat44 Ortographic(float InLeft, float InRight, float InBottom, float InTop, float InNear, float InFar);
};

MM_NAMESPACE_END()
