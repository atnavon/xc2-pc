#include "GfCameraUtil.h"

#include "GfDataObjAcc.h"
#include "GfInfo.h"
#include "GfObjAcc.h"

#include "fw/ColiQuery.h"
#include "fw/Transform.h"

bool GfCameraUtil::UpdateCollision(const fw::ColiQueryParams& InQueryParams, mm::Vec3& InOutEye, const mm::Vec3& InAt, float InFov, float InNearClip)
{
	MM_ASSERT(InQueryParams.Type != fw::ColiQueryType_Check);

	mm::Vec3 LookVec = InOutEye - InAt;
	float LookDistance = mm::Vec3::Length(LookVec);
	mm::Vec3 LookDir = mm::Vec3::Normalize(LookVec);
	float AspectRatio = mm::Math::FDiv(GfInfo::GetScreenSize().X, GfInfo::GetScreenSize().Y);
	float UpDistance = InNearClip * mm::Math::Tan(mm::Math::DegToRad(InFov) * 0.5f);
	float SideDistance = AspectRatio * UpDistance;
	mm::Vec3 SideDir = mm::Vec3::Normalize(mm::Vec3::Cross(LookDir, mm::Vec3::UnitY));
	mm::Vec3 UpDir = mm::Vec3::Normalize(mm::Vec3::Cross(SideDir, LookDir));
	mm::Vec3 SideVec = SideDir * SideDistance;
	mm::Vec3 UpVec = UpDir * UpDistance;
	mm::Vec3 LineVec = LookDir * (LookDistance + 0.5f);
	mm::Vec3 LinePos[] =
	{
		InAt + UpVec - SideVec,
		InAt + UpVec + SideVec,
		InAt - UpVec - SideVec,
		InAt - UpVec + SideVec,
	};

	float HitDistance = FLT_MAX;

	for (uint32 i = 0; i < mm::CountOf(LinePos); ++i)
	{
		fw::ColiQueryResult QueryResult;

		if (fw::ColiQuery::TestLineChar(QueryResult, LinePos[i], LinePos[i] + LineVec, InQueryParams))
		{
			if (mm::Vec3::Dot(LookDir, QueryResult.Hits[0].Normal) < 0.0f)
			{
				HitDistance = mm::Math::Min(HitDistance, mm::Vec3::Distance(LinePos[i], QueryResult.Hits[0].Position));
			}
		}
	}

	if (HitDistance == FLT_MAX)
	{
		return false;
	}

	InOutEye = InAt + (LookVec * (HitDistance / mm::Vec3::Length(InOutEye + (LookDir * 0.5f) - InAt)));

	return true;
}

mm::Vec3 GfCameraUtil::GetLookBonePosition(GfObjHandle InObjHandle)
{
	GfObjAcc ObjAcc(InObjHandle);
	GfDataObjAcc DataAcc(InObjHandle);

	if (const char* CameraBoneName = DataAcc.GetCameraBoneName())
	{
		fw::Transform BoneTransform;

		if (ObjAcc.GetBoneTransformByName(BoneTransform, CameraBoneName))
		{
			return BoneTransform.Position;
		}
	}

	mm::Vec3 Position = ObjAcc.GetWorldTransform().Position;

	Position.Y += 1.5f;

	return Position;
}

static float Curve(float InAlpha)
{
	return mm::Math::Sat(mm::Math::Sin((InAlpha * MM_HALF_PI) + (MM_HALF_PI * 3.0f)) + 1.0f);
}

float GfCameraUtil::FastOut(float InAlpha)
{
	return Curve(InAlpha);
}

float GfCameraUtil::SlowOut(float InAlpha)
{
	return 1.0f - Curve(1.0f - InAlpha);
}

float GfCameraUtil::FastInFastOut(float InAlpha)
{
	if (InAlpha < 0.5f)
	{
		return SlowOut(InAlpha * 2.0f) * 0.5f;
	}
	else
	{
		return 0.5f + (FastOut((InAlpha - 0.5f) * 2.0f) * 0.5f);
	}
}

float GfCameraUtil::SlowInSlowOut(float InAlpha)
{
	if (InAlpha < 0.5f)
	{
		return FastOut(InAlpha * 2.0f) * 0.5f;
	}
	else
	{
		return 0.5f + (SlowOut((InAlpha - 0.5f) * 2.0f) * 0.5f);
	}
}
