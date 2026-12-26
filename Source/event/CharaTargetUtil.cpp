#include "CharaTargetUtil.h"

#include "gf/GfBdat_EVT_aimmottype.h"
#include "gf/GfComTransform.h"
#include "gf/GfObj.h"
#include "gf/GfObjAcc.h"
#include "gf/GfObjUtil.h"

const char* event::CharaTargetUtil::GetMotionStateName(uint32 InMotionId)
{
	return EVT_aimmottype_stat(InMotionId);
}

mm::Vec3 event::CharaTargetUtil::GetDefaultEyeVector(GfObjHandle InGameObjHandle)
{
	if (InGameObjHandle)
	{
		switch (GfObjUtil::GetEyeRotationType(InGameObjHandle))
		{
			case GfEyeRotationType_Animal:
			case GfEyeRotationType_ExRotate:
			case GfEyeRotationType_Nopon:
			case GfEyeRotationType_Jiji:
				return mm::Vec3::UnitX;
		}
	}

	return mm::Vec3::UnitY;
}

mm::Vec3 event::CharaTargetUtil::GetEyePosition(GfObjHandle InGameObjHandle)
{
	fw::Transform HeadBoneTransform;

	if (GfObjAcc(InGameObjHandle).GetBoneTransformByName(HeadBoneTransform, "JU_head"))
	{
		return HeadBoneTransform.Position;
	}
	else
	{
		return GfObjUtil::GetObj(InGameObjHandle)->GetTransformComponent()->GetPosition();
	}
}

float event::CharaTargetUtil::GetEyeYaw(GfObjHandle InGameObjHandle)
{
	mm::Quat Rotation = GfObjUtil::GetObj(InGameObjHandle)->GetTransformComponent()->GetRotation();

	return mm::Quat::ToRollPitchYaw(Rotation).Y;
}

mm::Vec2 event::CharaTargetUtil::CalcLensTarget(const mm::Vec3& InEyeVector, const mm::Vec3& InTargetVector)
{
	constexpr float PitchLimit = mm::Math::DegToRad(10.0f);
	constexpr float YawLimit = mm::Math::DegToRad(30.0f);

	float EyePitch = mm::Math::ATan2(InEyeVector.Y, mm::Vec3::LengthXZ(InEyeVector));
	float EyeYaw = -mm::Math::ATan2(InEyeVector.X, -InEyeVector.Z);
	float TargetPitch = mm::Math::ATan2(InTargetVector.Y, mm::Vec3::LengthXZ(InTargetVector));
	float TargetYaw = -mm::Math::ATan2(InTargetVector.X, -InTargetVector.Z);
	float EyeTargetPitch = mm::Math::NormalizeRotation(TargetPitch, EyePitch);
	float EyeTargetYaw = mm::Math::NormalizeRotation(TargetYaw, EyeYaw);
	float PitchDiff = mm::Math::NormalizeRotation(EyeTargetPitch - EyePitch);
	float YawDiff = mm::Math::NormalizeRotation(EyeTargetYaw - EyeYaw);

	mm::Vec2 LensTarget;

	LensTarget.X = mm::Math::Clamp(YawDiff / YawLimit, -1.0f, 1.0f);
	LensTarget.Y = mm::Math::Clamp(PitchDiff / PitchLimit, -1.0f, 1.0f);

	return LensTarget;
}

mm::Vec3 event::CharaTargetUtil::CalcWaistTarget(const mm::Vec3& InWaistVector, const mm::Vec3& InTargetVector, const mm::Vec3& InTargetPosition, const mm::Vec3& InEyePosition)
{
	constexpr float PitchLimit = mm::Math::DegToRad(10.0f);
	constexpr float YawLimit = mm::Math::DegToRad(15.0f);

	float WaistPitch = mm::Math::ATan2(InWaistVector.Y, mm::Vec3::LengthXZ(InWaistVector));
	float WaistYaw = -mm::Math::ATan2(InWaistVector.X, -InWaistVector.Z);
	float TargetPitch = mm::Math::ATan2(InTargetVector.Y, mm::Vec3::LengthXZ(InTargetVector));
	float TargetYaw = -mm::Math::ATan2(InTargetVector.X, -InTargetVector.Z);
	float WaistTargetPitch = mm::Math::NormalizeRotation(TargetPitch, WaistPitch);
	float WaistTargetYaw = mm::Math::NormalizeRotation(TargetYaw, WaistYaw);
	float PitchDiff = mm::Math::NormalizeRotation(WaistTargetPitch - WaistPitch);
	float YawDiff = mm::Math::NormalizeRotation(WaistTargetYaw - WaistYaw);

	float Pitch;

	if (PitchDiff < -PitchLimit)
	{
		Pitch = WaistTargetPitch + PitchLimit;
	}
	else if (PitchDiff > PitchLimit)
	{
		Pitch = WaistTargetPitch - PitchLimit;
	}
	else
	{
		Pitch = WaistPitch;
	}

	float Yaw;

	if (YawDiff < -YawLimit)
	{
		Yaw = WaistTargetYaw + YawLimit;
	}
	else if (YawDiff > YawLimit)
	{
		Yaw = WaistTargetYaw - YawLimit;
	}
	else
	{
		Yaw = WaistYaw;
	}

	float Distance = mm::Vec3::Length(InTargetVector);
	mm::Vec3 WaistTarget = InEyePosition + mm::Mat44::TransformDir(mm::Mat44::YawPitchRoll(mm::Vec3(Pitch, Yaw, 0.0f)), mm::Vec3(0.0f, 0.0f, -Distance));

	return mm::Vec3(WaistTarget.X, InTargetPosition.Y, WaistTarget.Z);
}

mm::Vec3 event::CharaTargetUtil::CalcTarget(const mm::Vec3& InCurPosition, const mm::Vec3& InTargetPosition, float InAlpha, const mm::Vec3& InEyePosition, float InEyeYaw)
{
	float CurDistance;
	float TargetDistance;
	mm::Vec3 CurDir = mm::Vec3::Normalize(InEyePosition - InCurPosition, CurDistance);
	mm::Vec3 TargetDir = mm::Vec3::Normalize(InEyePosition - InTargetPosition, TargetDistance);
	float CurPitch = mm::Math::NormalizeRotation(mm::Math::ATan2(CurDir.Y, mm::Vec3::LengthXZ(CurDir)));
	float CurYaw = mm::Math::NormalizeRotation(-mm::Math::ATan2(CurDir.X, -CurDir.Z) - InEyeYaw);
	float TargetPitch = mm::Math::NormalizeRotation(mm::Math::ATan2(TargetDir.Y, mm::Vec3::LengthXZ(TargetDir)));
	float TargetYaw = mm::Math::NormalizeRotation(-mm::Math::ATan2(TargetDir.X, -TargetDir.Z) - InEyeYaw);
	float Pitch = mm::Math::Lerp(CurPitch, TargetPitch, InAlpha);
	float Yaw = mm::Math::Lerp(CurYaw, TargetYaw, InAlpha) + InEyeYaw;
	float Distance = mm::Math::Lerp(CurDistance, TargetDistance, InAlpha);

	return InEyePosition + mm::Mat44::TransformDir(mm::Mat44::YawPitchRoll(mm::Vec3(Pitch, Yaw, 0.0f)), mm::Vec3(0.0f, 0.0f, Distance));
}

mm::Vec2 event::CharaTargetUtil::CalcMotionWeight(const mm::Vec3& InTargetPosition, const mm::Vec3& InEyePosition, float InEyeYaw)
{
	constexpr float PitchLimit = mm::Math::DegToRad(30.0f);
	constexpr float YawLimit = mm::Math::DegToRad(90.0f);

	mm::Vec3 TargetVector = InEyePosition - InTargetPosition;
	float TargetPitch = mm::Math::NormalizeRotation(mm::Math::ATan2(TargetVector.Y, mm::Vec3::LengthXZ(TargetVector)));
	float TargetYaw = mm::Math::NormalizeRotation(-mm::Math::ATan2(TargetVector.X, -TargetVector.Z) - InEyeYaw);

	mm::Vec2 MotionWeight;

	MotionWeight.X = mm::Math::Clamp(TargetPitch / PitchLimit, -1.0f, 1.0f);
	MotionWeight.Y = mm::Math::Clamp(TargetYaw / YawLimit, -1.0f, 1.0f);

	return MotionWeight;
}
