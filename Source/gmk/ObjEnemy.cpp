#include "ObjEnemy.h"

#include "Binary.h"
#include "Squad.h"
#include "Util.h"

#include "bdat/Sheet.h"

#include "gf/GfComBehaviorEnemy.h"
#include "gf/GfObj.h"
#include "gf/GfObjAcc.h"
#include "gf/GfObjUtil.h"
#include "gf/IGfObjListener.h"

gmk::ObjEnemy::ObjEnemy()
{
}

gmk::ObjEnemy::~ObjEnemy()
{
	gmk::ObjEnemy::Dispose();
}

void gmk::ObjEnemy::Create(const gmk::ObjParams& InParams)
{
	gmk::Obj::Create(InParams);

	if (not InParams.Id)
	{
		Dispose();

		return;
	}

	gmk::EnemyParams EnemyParams;

	EnemyParams.Obj = this;
	EnemyParams.Interface = this;
	EnemyParams.Sheet = GetSheet();
	EnemyParams.Id = InParams.Id;

	Enemy.Create(EnemyParams);
}

void gmk::ObjEnemy::Dispose()
{
	Enemy.Dispose();

	gmk::Obj::Dispose();
}

void gmk::ObjEnemy::Update(float InDeltaTime)
{
	if (not IsValid())
	{
		return;
	}

	Enemy.Update(InDeltaTime);
}

void gmk::ObjEnemy::OnGameObjEvent(GfObjEventType InType, GfObjHandle InGameObjHandle)
{
	gmk::Obj::OnGameObjEvent(InType, InGameObjHandle);

	if (InType == GfObjEventType_DestroyBegin)
	{
		Enemy.RemoveGameObj(InGameObjHandle);
	}
}

void gmk::ObjEnemy::SetDisp(bool bInDisp)
{
	Enemy.SetDisp(bInDisp);
}

void gmk::ObjEnemy::ApplyDisp()
{
	Enemy.ApplyDisp();
}

bool gmk::ObjEnemy::IsValid() const
{
	if (not gmk::Obj::IsValid())
	{
		return false;
	}

	if (not Enemy.IsValid())
	{
		return false;
	}

	return true;
}

bool gmk::ObjEnemy::IsValidView() const
{
	if (not Enemy.IsValidView())
	{
		return false;
	}

	return true;
}

uint32 gmk::ObjEnemy::GetGameObjCount() const
{
	return Enemy.GetGameObjCount();
}

GfObjHandle gmk::ObjEnemy::GetGameObjHandle(uint32 InIndex) const
{
	if (InIndex < Enemy.GetGameObjCount())
	{
		return Enemy.GetGameObjHandle(InIndex);
	}

	return GfObjHandle();
}

bool gmk::ObjEnemy::IEnemy_GetCheckPos(mm::Vec3& OutPosition)
{
	OutPosition = GetPosition();

	return true;
}

bool gmk::ObjEnemy::IEnemy_FindPopPosRot(mm::Vec3& OutPosition, mm::Vec3& OutRotation, GfObjHandle InGameObjHandle, const gmk::EnemyPopTypeInfo& InTypeInfo)
{
	uint32 SquadMemberIndex;

	if (GetSquadMemberIndex(SquadMemberIndex, InGameObjHandle))
	{
		bool bFoundLeader = false;
		uint32 GameObjCount = Enemy.GetGameObjCount();

		for (uint32 i = 0; i < GameObjCount; ++i)
		{
			GfObjAcc ObjAcc(Enemy.GetGameObjHandle(i));

			if (GfObj* GameObj = ObjAcc.GetObj())
			{
				if (GfComBehaviorEnemy* BehaviorComponent = GameObj->GetBehaviorEnemyComponent())
				{
					if (BehaviorComponent->IsSquadLeader() and ObjAcc.IsValidTransform())
					{
						bFoundLeader = true;

						break;
					}
				}
			}
		}

		if (not bFoundLeader)
		{
			return false;
		}

		Enemy.GetSquad()->GetPosRot(OutPosition, OutRotation.Y, SquadMemberIndex);

		OutRotation.X = 0.0f;
		OutRotation.Z = 0.0f;
	}
	else if (IsAreaShape())
	{
		OutPosition = GetPositionInShape(false);
		OutRotation = mm::Vec3(0.0f, mm::ThreadRand::Float(-MM_PI, MM_PI), 0.0f);
	}
	else
	{
		OutPosition = GetPosition();
		OutRotation = GetRotation();
	}

	if (InTypeInfo.bNavi and GetBinData().bSnapToGround)
	{
		if (not GetPositionSnapToGround(OutPosition, OutPosition, false))
		{
			return false;
		}

		if (not gmk::Util::IsNaviMeshExist(OutPosition))
		{
			return false;
		}
	}

	return true;
}

bool gmk::ObjEnemy::IEnemy_IsYSnap()
{
	return GetBinData().bSnapToGround;
}

bool gmk::ObjEnemy::IEnemy_OnPopGameObj(GfObjHandle InGameObjHandle)
{
	return true;
}

void gmk::ObjEnemy::IEnemy_OnCreateGameObjs(uint32 InCount)
{
}

void gmk::ObjEnemy::OnEnemyDead(GfObjHandle InGameObjHandle)
{
	Enemy.OnEnemyDead(InGameObjHandle);
}

void gmk::ObjEnemy::SetTriggerPopCondMatched(bool bInMatched)
{
	Enemy.SetTriggerPopCondMatched(bInMatched);
}

void gmk::ObjEnemy::ClearRepopCounter()
{
	Enemy.ClearRepopCounter();
}

void gmk::ObjEnemy::SetWaveBound()
{
	Enemy.SetWaveBound();
}

void gmk::ObjEnemy::SetWaveJustPop()
{
	Enemy.SetWaveJustPop();
}

bool gmk::ObjEnemy::RequestForcePop(const gmk::EnemyForcePopParams& InParams)
{
	return Enemy.RequestForcePop(InParams);
}

bool gmk::ObjEnemy::IsForcePopRequested() const
{
	return Enemy.IsForcePopRequested();
}

bool gmk::ObjEnemy::GetSquadMemberIndex(uint32& OutIndex, GfObjHandle InGameObjHandle) const
{
	if (GfObj* GameObj = GfObjUtil::GetObj(InGameObjHandle))
	{
		if (GfComBehaviorEnemy* BehaviorComponent = GameObj->GetBehaviorEnemyComponent())
		{
			if (BehaviorComponent->IsSquadMember())
			{
				OutIndex = BehaviorComponent->GetSquadIndex();

				return true;
			}
		}
	}

	return false;
}

gmk::Squad* gmk::ObjEnemy::GetSquad() const
{
	return Enemy.GetSquad();
}

bool gmk::ObjEnemy::HasArrangeId(uint32 InArrangeId, bool bInGuaranteeOnly)
{
	return Enemy.HasArrangeId(InArrangeId, bInGuaranteeOnly);
}

bool gmk::ObjEnemy::HasGenusId(uint32 InGenusId, bool bInGuaranteeOnly)
{
	return Enemy.HasGenusId(InGenusId, bInGuaranteeOnly);
}

float gmk::ObjEnemy::GetWalkDistance() const
{
	return GetBinData().WalkDistance;
}

bool gmk::ObjEnemy::IsPointInsideRandomWalk(const mm::Vec3& InPoint) const
{
	return mm::Vec3::DistanceSqrXZ(GetPosition(), InPoint) <= mm::Math::Sqr(GetBinData().WalkDistance);
}

mm::Vec3 gmk::ObjEnemy::GetRandomWalkOffset(float InAngleMin, float InAngleMax, float InDistanceMin, float InDistanceMax) const
{
	float Angle = mm::ThreadRand::Float(InAngleMin, InAngleMax);
	float Distance = mm::ThreadRand::Float(InDistanceMin, InDistanceMax) * GetBinData().WalkDistance;

	return mm::Quat::Rotate(mm::Quat::Yaw(Angle), mm::Vec3::UnitZ * Distance);
}

mm::Vec3 gmk::ObjEnemy::GetRandomWalkPoint(float InAngleMin, float InAngleMax, float InDistanceMin, float InDistanceMax) const
{
	return GetPosition() + GetRandomWalkOffset(InAngleMin, InAngleMax, InDistanceMin, InDistanceMax);
}

uint32 gmk::ObjEnemy::GetPopCountMax() const
{
	return Enemy.GetPopCountMax();
}

const gmk::EnemyWavePopInfo& gmk::ObjEnemy::GetWavePopInfo() const
{
	return Enemy.GetWavePopInfo();
}

const gmk::DistHeightCond& gmk::ObjEnemy::GetDepopDistance() const
{
	return Enemy.GetDepopDistance();
}

uint8 gmk::ObjEnemy::GetSummonBitmap() const
{
	return Enemy.GetSummonBitmap();
}

bool gmk::ObjEnemy::IsPopCondMatchedExceptDist() const
{
	return Enemy.IsPopCondMatchedExceptDist();
}

bool gmk::ObjEnemy::IsPopCondMatchedOfSummon() const
{
	return Enemy.IsPopCondMatchedOfSummon();
}

bool gmk::ObjEnemy::IsPopFinished() const
{
	return Enemy.IsPopFinished();
}

bool gmk::ObjEnemy::IsPopInfoValid() const
{
	return Enemy.IsPopInfoValid();
}

bool gmk::ObjEnemy::IsPopWaveRequest() const
{
	return Enemy.IsPopWaveRequest();
}

bool gmk::ObjEnemy::IsRepop() const
{
	return Enemy.IsRepop();
}

bool gmk::ObjEnemy::IsInvincible() const
{
	return Enemy.IsInvincibleCondMatched();
}
