#include "GfFieldUndulator.h"

#include "GfBdat_CHR_EnArrange.h"
#include "GfBdat_CHR_EnParam.h"
#include "GfBdat_RSC_En.h"
#include "GfBdat_RSC_EnUnd.h"

#include "fw/ColiQuery.h"
#include "fw/ReferenceFrame.h"

#include "ml/WorkCpu.h"

GfFieldUndulator::GfFieldUndulator()
{
}

GfFieldUndulator::~GfFieldUndulator()
{
	Dispose();
}

void GfFieldUndulator::Create(const GfFieldUndulatorParams& InParams)
{
	Params = InParams;

	uint32 ParamId = CHR_EnArrange_ParamID(InParams.ArrangeId);
	uint32 ResourceId = CHR_EnParam_ResourceID(ParamId);
	uint32 Id = RSC_En_Unduration(ResourceId);

	bPitch = RSC_EnUnd_UndX(Id);
	bRoll = RSC_EnUnd_UndZ(Id);
	PitchMin = mm::Math::DegToRad(RSC_EnUnd_UndMinX(Id));
	PitchMax = mm::Math::DegToRad(RSC_EnUnd_UndMaxX(Id));
	RollMin = mm::Math::DegToRad(RSC_EnUnd_UndMinZ(Id));
	RollMax = mm::Math::DegToRad(RSC_EnUnd_UndMaxZ(Id));
	AngleLimit = mm::Math::DegToRad(RSC_EnUnd_UndDeg(Id)) * 0.1f;
}

void GfFieldUndulator::Dispose()
{
	bPitch = false;
	bRoll = false;
}

void GfFieldUndulator::Update(fw::ReferenceFrame* InFrame, bool bInSkipUpdateCollision)
{
	if (not IsValid())
	{
		return;
	}

	if (not bInSkipUpdateCollision)
	{
		UpdateCollision(InFrame, false);
	}

	Apply(InFrame);
}

void GfFieldUndulator::UpdateCollision(fw::ReferenceFrame* InFrame, bool bInLimitAngle)
{
	LocalGroundNormal = mm::Vec3::UnitY;
	LocalUpVector = mm::Vec3::UnitY;

	if (not IsValid())
	{
		return;
	}

	const fw::Transform& Transform = InFrame->GetWorldTransform();

	mm::Vec3 UpVector = mm::Quat::Rotate(Transform.Rotation, mm::Vec3::UnitY);
	fw::ColiQueryResult QueryResult;
	fw::ColiQueryParams QueryParams;

	QueryParams.Type = fw::ColiQueryType_ResultMany;
	QueryParams.Flags = fw::ColiQueryFlag_Grand;
	QueryParams.MaterialFlags = fw::ColiMaterialFlag_Solid | fw::ColiMaterialFlag_Slide;
	QueryParams.MinSize = Params.ColiSizeMin;

	if (not fw::ColiQuery::TestLineChar(QueryResult, Transform.Position + UpVector, Transform.Position - UpVector, QueryParams))
	{
		return;
	}

	mm::Vec3 GroundNormal = mm::Vec3::UnitY;
	float GroundAngle = 0.0f;
	float BestDistanceSqr = MM_LARGE_FLOAT;

	for (uint32 i = 0; i < QueryResult.HitCount; ++i)
	{
		float Angle = mm::Vec3::Angle(UpVector, QueryResult.Hits[i].Normal);

		if (Angle > -MM_HALF_PI and Angle < MM_HALF_PI)
		{
			float DistanceSqr = mm::Vec3::DistanceSqr(QueryResult.Hits[i].Position, Transform.Position);

			if (DistanceSqr <= BestDistanceSqr)
			{
				GroundNormal = QueryResult.Hits[i].Normal;
				GroundAngle = Angle;
				BestDistanceSqr = DistanceSqr;
			}
		}
	}

	float DeltaAngleLimit = AngleLimit * ml::TimeToFrame(ml::WorkCpu::GetFrameElapsedTime());

	if (bInLimitAngle and mm::Math::Abs(GroundAngle) > DeltaAngleLimit)
	{
		mm::Vec3 Axis = mm::Vec3::Cross(UpVector, GroundNormal);

		if (not mm::Vec3::IsNearlyZero(Axis))
		{
			GroundNormal = mm::Quat::Rotate(mm::Quat::AxisAngle(Axis, DeltaAngleLimit * mm::Math::Sign(GroundAngle)), UpVector);
		}
	}

	LocalGroundNormal = mm::Quat::InverseRotate(Transform.Rotation, GroundNormal);
	LocalUpVector = mm::Quat::InverseRotate(Transform.Rotation, mm::Vec3::UnitY);
}

void GfFieldUndulator::Apply(fw::ReferenceFrame* InFrame)
{
	float Pitch;
	float Roll;

	if (bPitch)
	{
		Pitch = mm::Math::ATan2(LocalGroundNormal.Z, LocalGroundNormal.Y);

		float PitchAbs = mm::Math::Abs(Pitch);

		if (PitchAbs < PitchMin)
		{
			Pitch = 0.0;
		}
		else if (PitchAbs > PitchMax)
		{
			Pitch = PitchMax * mm::Math::Sign(Pitch);
		}
	}
	else
	{
		Pitch = mm::Math::ATan2(LocalUpVector.Z, LocalUpVector.Y);
	}

	if (bRoll)
	{
		Roll = mm::Math::ATan2(-LocalGroundNormal.X, LocalGroundNormal.Y);

		float RollAbs = mm::Math::Abs(Roll);

		if (RollAbs < RollMin)
		{
			Roll = 0.0f;
		}
		else if (RollAbs > RollMax)
		{
			Roll = RollMax * mm::Math::Sign(Roll);
		}
	}
	else
	{
		Roll = mm::Math::ATan2(-LocalUpVector.X, LocalUpVector.Y);
	}

	InFrame->SetWorldRotation(mm::Quat::Mul(mm::Quat::YawPitchRoll(mm::Vec3(Pitch, 0.0f, Roll)), InFrame->GetWorldRotation()));
}

bool GfFieldUndulator::IsValid() const
{
	return bPitch or bRoll;
}
