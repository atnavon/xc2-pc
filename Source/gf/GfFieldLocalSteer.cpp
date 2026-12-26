#include "GfFieldLocalSteer.h"

#include "GfAssetManager.h"
#include "GfComCollider.h"
#include "GfComColliderUserData.h"
#include "GfObj.h"
#include "GfObjAcc.h"
#include "GfObjUtil.h"

#include "fw/ColiObj.h"

#include "gmk/RouteNavi.h"

#include "idcoli/ObjChar.h"

GfFieldLocalSteer::GfFieldLocalSteer()
{
}

GfFieldLocalSteer::~GfFieldLocalSteer()
{
}

void GfFieldLocalSteer::Create(const GfFieldLocalSteerParams& InParams)
{
	Dispose();

	if (not IsUseLocalSteer(InParams.ObjHandle))
	{
		return;
	}

	Params = InParams;
	AngleTween.Clear();
}

void GfFieldLocalSteer::Dispose()
{
	Params = GfFieldLocalSteerParams();
}

void GfFieldLocalSteer::Reset()
{
	AngleTween.Setup(0.0f, 0.0f, 0.0f);
}

void GfFieldLocalSteer::Update(float InDeltaTime)
{
	if (not Params.ObjHandle)
	{
		return;
	}

	GfObjAcc ObjAcc(Params.ObjHandle);

	if (not ObjAcc)
	{
		return;
	}

	bCollide = false;

	mm::Vec3 Depenetration = mm::Vec3::Zero;

	for (uint32 i = 0; i < CollisionQueryResult.HitCount; ++i)
	{
		const fw::ColiQueryHit& Hit = CollisionQueryResult.Hits[i];

		if (GfComColliderUserData* UserData = mm::RTTI::Cast<GfComColliderUserData>(Hit.ColiObj->GetUserData()))
		{
			GfObjHandle CollideObjHandle = UserData->GetCollider()->GetObjHandle();

			if (CollideObjHandle != Params.ObjHandle)
			{
				if (not Params.IgnoreCallback or not Params.IgnoreCallback.Invoke(CollideObjHandle))
				{
					GfObjAcc CollideObjAcc(CollideObjHandle);

					if (CollideObjAcc.IsValidTransform())
					{
						Depenetration = mm::Vec3::NormalizeXZ(Hit.Position - CollideObjAcc.GetWorldTransform().Position);

						if (not mm::Vec3::IsNearlyZero(Depenetration))
						{
							bCollide = true;

							break;
						}
					}
				}
			}
		}
	}

	if (bCollide)
	{
		CollideElapsed += InDeltaTime;

		mm::Vec3 LocalDepenetration = mm::Quat::InverseRotate(mm::Quat::Normalize(ObjAcc.GetWorldTransform().Rotation), Depenetration);
		float Angle = mm::Math::ATan2(LocalDepenetration.X, LocalDepenetration.Z);

		AngleTween.Setup(AngleTween.GetValue(), Angle, Params.Duration);
	}
	else
	{
		CollideElapsed = 0.0f;
		AngleTween.Setup(AngleTween.GetValue(), 0.0f, Params.Duration);
	}

	AngleTween.Update(InDeltaTime);

	if (mm::Math::IsNearlyZero(AngleTween.GetValue()))
	{
		AngleTween.Clear();
	}
}

void GfFieldLocalSteer::UpdateCollision(const mm::Vec3& InTargetPos)
{
	CollisionQueryResult = fw::ColiQueryResult();

	if (not Params.ObjHandle)
	{
		return;
	}

	GfObjAcc ObjAcc(Params.ObjHandle);

	if (not ObjAcc)
	{
		return;
	}

	const fw::Transform& WorldTransform = ObjAcc.GetWorldTransform();
	mm::Vec3 Vector = InTargetPos - WorldTransform.Position;

	if (not mm::Vec3::IsNearlyZero(Vector))
	{
		float Length = mm::Vec3::Length(Vector);

		if (Length > Params.DistanceHorz)
		{
			Vector *= (Params.DistanceHorz / Length);
		}

		idcoli::ObjChar* IDCharObj = nullptr;

		if (GfComCollider* ColliderComponent = ObjAcc.GetObj()->GetColliderComponent())
		{
			if (fw::ColiObj* ColiObj = ColliderComponent->GetColiObj(0))
			{
				IDCharObj = ColiObj->GetIDObjChar();

				if (IDCharObj)
				{
					if (IDCharObj->IsState(idcoli::ObjState_CollisionChar))
					{
						IDCharObj->SetState(idcoli::ObjState_CollisionChar, false);
					}
					else
					{
						IDCharObj = nullptr;
					}
				}
			}
		}

		fw::ColiQueryParams QueryParams;

		QueryParams.Type = Params.IgnoreCallback ? fw::ColiQueryType_ResultMany : fw::ColiQueryType_ResultOne;
		QueryParams.Flags = fw::ColiQueryFlag_Char | fw::ColiQueryFlag_GrandChar;

		mm::Vec3 LineStart = WorldTransform.Position + mm::Vec3(0.0f, MM_SMALL_FLOAT, 0.0f);
		mm::Vec3 LineEnd = LineStart + Vector + mm::Vec3(0.0f, Params.DistanceVert, 0.0f);

		fw::ColiQuery::TestLineChar(CollisionQueryResult, LineStart, LineEnd, QueryParams);

		if (IDCharObj)
		{
			IDCharObj->SetState(idcoli::ObjState_CollisionChar, true);
		}
	}
}

void GfFieldLocalSteer::ClearCollision()
{
	CollisionQueryResult = fw::ColiQueryResult();
}

mm::Vec3 GfFieldLocalSteer::Apply(const mm::Vec3& InVelocity)
{
	float Angle = AngleTween.GetValue();

	if (Angle == 0.0f)
	{
		return InVelocity;
	}

	return mm::Quat::Rotate(mm::Quat::YawPitchRoll(mm::Vec3(0.0f, Angle, 0.0f)), InVelocity);
}

void GfFieldLocalSteer::UpdateGmkRouteNavi(gmk::RouteNavi& InGmkRouteNavi, const mm::Vec3& InPosition)
{
	if (InGmkRouteNavi.IsValid() and InGmkRouteNavi.IsValidGoalPoint() and Params.ObjHandle and bCollide)
	{
		if (mm::Vec3::DistanceXZ(InPosition, InGmkRouteNavi.GetGoalPosition()) < Params.DistanceHorz)
		{
			InGmkRouteNavi.UpdateGoalPos();
		}
	}
}

float GfFieldLocalSteer::GetAngle() const
{
	return AngleTween.GetValue();
}

bool GfFieldLocalSteer::IsUseLocalSteer(GfObjHandle InObjHandle) const
{
	if (const char* ModelResource = GfAssetManager::GetModelResourceName(GfObjUtil::GetAssetHandle(InObjHandle)))
	{
		if (mm::String::Equals(ModelResource, "np510301") or mm::String::Equals(ModelResource, "np510311") or mm::String::Equals(ModelResource, "np550401"))
		{
			return false;
		}
	}

	return true;
}

bool GfFieldLocalSteer::IsTimeoutCollide() const
{
	return Params.ObjHandle and CollideElapsed > 5.0f;
}

bool GfFieldLocalSteer::IsValid() const
{
	return Params.ObjHandle != GfObjHandle();
}
