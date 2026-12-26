#include "GfFieldEnemySensor.h"

#include "GfBdat_CHR_EnArrange.h"
#include "GfBdat_RSC_En.h"
#include "GfComEnvSensor.h"
#include "GfDataObjAcc.h"
#include "GfGameManager.h"
#include "GfGameObjEnemy.h"
#include "GfObj.h"
#include "GfObjAcc.h"

#include "gmk/Util.h"

GfFieldEnemySensor::GfFieldEnemySensor()
{
}

GfFieldEnemySensor::~GfFieldEnemySensor()
{
}

void GfFieldEnemySensor::Create(const GfFieldEnemySensorParams& InParams)
{
	Dispose();

	Params = InParams;
	bSee = CHR_EnArrange_Detects(InParams.ArrangeId) & 0x1;
	bHear = CHR_EnArrange_Detects(InParams.ArrangeId) & 0x2;
	bSearchBone = RSC_En_UseSearchBone(InParams.ResourceId);

	mm::Vec3 SearchBoneAngles;

	SearchBoneAngles.X = mm::Math::DegToRad(RSC_En_SearchBoneRX(InParams.ResourceId));
	SearchBoneAngles.Y = mm::Math::DegToRad(RSC_En_SearchBoneRY(InParams.ResourceId));
	SearchBoneAngles.Z = mm::Math::DegToRad(RSC_En_SearchBoneRZ(InParams.ResourceId));

	SearchBoneRotation = mm::Quat::YawPitchRoll(SearchBoneAngles);

	if (IsBattleLock())
	{
		gmk::AccParams AccParams;

		AccParams.SetId = InParams.BattleLockSetId;
		AccParams.Type = gmk::Type_BattleLock;
		AccParams.ObjIndex = InParams.BattleLockObjIndex;

		GmkBattleLockAcc.Create(AccParams);
	}
	else
	{
		if (bSee)
		{
			if (uint32 Range = CHR_EnArrange_SearchRange(InParams.ArrangeId))
			{
				SeeRangeSqr = mm::Math::Sqr(Range);
				SeeCosHalfAngle = mm::Math::Cos(mm::Math::DegToRad(CHR_EnArrange_SearchAngle(InParams.ArrangeId)) * 0.5f);
			}
		}

		if (bHear)
		{
			if (uint32 Range = CHR_EnArrange_SearchRadius(InParams.ArrangeId))
			{
				HearRadiusSqr = mm::Math::Sqr(Range);
			}
		}
	}
}

void GfFieldEnemySensor::Dispose()
{
	SeeRangeSqr = 0.0f;
	HearRadiusSqr = 0.0f;
	bSee = false;
	bHear = false;
	bSeeAngle = false;
	bSeeRange = false;
	bHearRadius = false;
	bInsideBattleLock = false;
	bGenusLink = false;
	Params = GfFieldEnemySensorParams();
}

void GfFieldEnemySensor::Update(const fw::Transform& InSearchTransform)
{
	bSeeRange = false;
	bSeeAngle = false;
	bHearRadius = false;
	bInsideBattleLock = false;

	if (not IsValid())
	{
		return;
	}

	GfObjAcc ObjAcc(Params.ObjHandle);

	if (not ObjAcc.IsValidTransform())
	{
		return;
	}

	if (not GmkBattleLockAcc.IsValid())
	{
		if (not CHR_EnArrange_AlwaysAttack(Params.ArrangeId))
		{
			uint32 LeaderLevel = GfDataObjAcc(GfGameManager::GetPartyLeader()).GetLevel();

			if (LeaderLevel == 0)
			{
				return;
			}

			uint32 EnemyLevel = GfDataObjAcc(Params.ObjHandle).GetLevel();

			if ((EnemyLevel + 8) <= LeaderLevel)
			{
				return;
			}

			if (GfGameManager::IsEnableEnemyAggression() and CHR_EnArrange_Detects(Params.ArrangeId))
			{
				return;
			}
		}
	}

	bGenusLink = GfGameObjEnemy::IsGenusLink(Params.ObjHandle);

	bool bSightBlock = false;

	if (GfComEnvSensor* EnvSensorComponent = ObjAcc.GetObj()->GetEnvSensorComponent())
	{
		bSightBlock = EnvSensorComponent->IsPlayerSightBlock();
	}

	mm::Vec3 PlayerPosition = gmk::Util::GetPlayerPos();

	if (not bSightBlock)
	{
		const fw::Transform& SearchTransform = bSearchBone ? InSearchTransform : ObjAcc.GetWorldTransform();
		mm::Vec3 PlayerVec = PlayerPosition - SearchTransform.Position;
		float PlayerDistanceSqr = mm::Vec3::LengthSqr(PlayerVec);
		float EyeRate = mm::Math::Clamp(1.0f - (GfGameManager::GetOwnerBonus().Values[GfOwnerBonusType_EnemyDetectDown] / 100.0f), 0.5f, 1.0f);

		bSeeRange = PlayerDistanceSqr <= (SeeRangeSqr * mm::Math::Sqr(EyeRate));

		if (PlayerDistanceSqr > MM_SMALL_FLOAT)
		{
			mm::Vec3 PlayerDir = mm::Vec3::Normalize(PlayerVec);
			mm::Quat SearchRotation = mm::Quat::Mul(SearchBoneRotation, SearchTransform.Rotation);
			mm::Vec3 SearchDir = mm::Quat::Rotate(SearchRotation, bSearchBone ? mm::Vec3::UnitX : mm::Vec3::UnitZ);

			bSeeAngle = SeeCosHalfAngle < mm::Vec3::Dot(PlayerDir, SearchDir);
		}
		else
		{
			bSeeAngle = true;
		}

		bHearRadius = PlayerDistanceSqr <= HearRadiusSqr;
	}

	if ((bSee or bHear) and GmkBattleLockAcc.IsValid())
	{
		bInsideBattleLock = GmkBattleLockAcc.GetObj()->IsInsideShape(PlayerPosition, 0.0f);
	}
}

bool GfFieldEnemySensor::IsDetect() const
{
	return (bSeeAngle and bSeeRange) or bHearRadius or bInsideBattleLock;
}

bool GfFieldEnemySensor::IsGenusLink() const
{
	return bGenusLink;
}

bool GfFieldEnemySensor::IsBattleLock() const
{
	return Params.BattleLockSetId and Params.BattleLockObjIndex != NO_INDEX;
}

const gmk::Acc& GfFieldEnemySensor::GetGmkBattleLockAcc() const
{
	return GmkBattleLockAcc;
}

bool GfFieldEnemySensor::IsValid() const
{
	return Params.ObjHandle != GfObjHandle() and gmk::Util::IsPlayerExist();
}
