#include "GfChainAttackCamera.h"

#include "GfCameraUtil.h"

GfChainAttackCamera* GfChainAttackCamera::Create()
{
	return mm::New<GfChainAttackCamera>(MM_TAG_ALLOC(fw::Mem_Proc));
}

GfChainAttackCamera::GfChainAttackCamera()
	: fw::Camera(fw::Mem_Proc)
{
	CollisionQueryParams.Flags = fw::ColiQueryFlag_Grand | fw::ColiQueryFlag_GrandChar;
	CollisionQueryParams.Type = fw::ColiQueryType_ResultOne;
	CollisionQueryParams.MaterialFlags = ~fw::ColiMaterialFlag_Obstacle;
}

GfChainAttackCamera::~GfChainAttackCamera()
{
}

void GfChainAttackCamera::Update(const fw::UpdateInfo& InUpdateInfo)
{
	if (PlayTimeRate > 0.0f)
	{
		float Alpha = mm::Math::RateAlpha(PlayTimeRate, ml::TimeToFrame(InUpdateInfo.ElapsedRealTime));

		CurEye = CurEye + (EndEye - CurEye) * Alpha;
		CurAt = CurAt + (EndAt - CurAt) * Alpha;
	}
	else if (PlayTimeDuration > 0.0f)
	{
		float Alpha = PlayTimeElapsed / PlayTimeDuration;

		switch (MoveType)
		{
			case GfChainAttackCameraMoveType_SlowInSlowOut:
				Alpha = GfCameraUtil::SlowInSlowOut(Alpha);
				break;
			case GfChainAttackCameraMoveType_FastOut:
				Alpha = GfCameraUtil::FastOut(Alpha);
				break;
			case GfChainAttackCameraMoveType_SlowOut:
				Alpha = GfCameraUtil::SlowOut(Alpha);
				break;
		}

		CurEye = mm::Vec3::Lerp(StartEye, EndEye, Alpha);
		CurAt = mm::Vec3::Lerp(StartAt, EndAt, Alpha);
		PlayTimeElapsed += InUpdateInfo.ElapsedGameTime * ml::FRAME_RATE;
		PlayTimeElapsed = mm::Math::Min(PlayTimeElapsed, PlayTimeDuration);
	}

	SetLookAt(CurEye, CurAt, 0.0f);
}

void GfChainAttackCamera::SetPlayTimeRate(float InRate)
{
	PlayTimeRate = InRate;
	PlayTimeDuration = 0.0f;
	PlayTimeElapsed = 0.0f;
}

void GfChainAttackCamera::SetPlayTimeDuration(float InDuration)
{
	PlayTimeRate = 0.0f;
	PlayTimeDuration = InDuration;
	PlayTimeElapsed = 0.0f;
}

void GfChainAttackCamera::SetMoveType(GfChainAttackCameraMoveType InType)
{
	MoveType = InType;
}

void GfChainAttackCamera::SetPoint(const mm::Vec3& InStartEye, const mm::Vec3& InStartAt, const mm::Vec3& InEndEye, const mm::Vec3& InEndAt)
{
	if (not mm::Vec3::IsNearlyEqual(InStartEye, InStartAt))
	{
		StartEye = InStartEye;
		StartAt = InStartAt;
	}
	else
	{
		StartEye = CurEye;
		StartAt = CurAt;
	}

	EndEye = InEndEye;
	EndAt = InEndAt;

	mm::Vec3 HalfEye = mm::Vec3::Lerp(StartEye, EndEye, 0.5f);
	mm::Vec3 HalfAt = mm::Vec3::Lerp(StartAt, EndAt, 0.5f);
	mm::Vec3 ColiStartEye = StartEye;
	mm::Vec3 ColiHalfEye = HalfEye;
	mm::Vec3 ColiEndEye = EndEye;

	GfCameraUtil::UpdateCollision(CollisionQueryParams, ColiStartEye, StartAt, Fov, NearClip);
	GfCameraUtil::UpdateCollision(CollisionQueryParams, ColiHalfEye, HalfAt, Fov, NearClip);
	GfCameraUtil::UpdateCollision(CollisionQueryParams, ColiEndEye, EndAt, Fov, NearClip);

	float ColiStartRatio = mm::Vec3::Distance(ColiStartEye, StartAt) / mm::Vec3::Distance(StartEye, StartAt);
	float ColiHalfRatio = mm::Vec3::Distance(ColiHalfEye, HalfAt) / mm::Vec3::Distance(HalfEye, HalfAt);
	float ColiEndRatio = mm::Vec3::Distance(ColiEndEye, EndAt) / mm::Vec3::Distance(EndEye, EndAt);
	float ColiRatio = mm::Math::Min(ColiStartRatio, mm::Math::Min(ColiHalfRatio, ColiEndRatio));

	if (ColiRatio < 1.0f)
	{
		StartEye = mm::Vec3::Lerp(StartAt, StartEye, ColiRatio);
		EndEye = mm::Vec3::Lerp(EndAt, EndEye, ColiRatio);
	}

	CurEye = StartEye;
	CurAt = StartAt;
}
