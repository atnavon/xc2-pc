#include "ObjRoutedEnemy.h"

#include "Binary.h"
#include "Set.h"
#include "Squad.h"
#include "Util.h"

#include "bdat/Sheet.h"

#include "gf/GfComBehaviorEnemy.h"
#include "gf/GfObj.h"
#include "gf/GfObjAcc.h"
#include "gf/GfObjUtil.h"
#include "gf/IGfObjListener.h"

gmk::ObjRoutedEnemy::ObjRoutedEnemy()
{
}

gmk::ObjRoutedEnemy::~ObjRoutedEnemy()
{
	gmk::ObjRoutedEnemy::Dispose();
}

void gmk::ObjRoutedEnemy::Create(const gmk::ObjParams& InParams)
{
	gmk::ObjRoute::Create(InParams);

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

void gmk::ObjRoutedEnemy::Dispose()
{
	DisposeRouteNavis();

	Enemy.Dispose();

	gmk::ObjRoute::Dispose();
}

void gmk::ObjRoutedEnemy::Update(float InDeltaTime)
{
	if (not IsValid())
	{
		return;
	}

	Enemy.Update(InDeltaTime);
}

void gmk::ObjRoutedEnemy::OnGameObjEvent(GfObjEventType InType, GfObjHandle InGameObjHandle)
{
	gmk::Obj::OnGameObjEvent(InType, InGameObjHandle);

	if (InType == GfObjEventType_DestroyBegin)
	{
		UnbindRouteNavi(InGameObjHandle, false);

		Enemy.RemoveGameObj(InGameObjHandle);
	}
}

void gmk::ObjRoutedEnemy::SetDisp(bool bInDisp)
{
	Enemy.SetDisp(bInDisp);
}

void gmk::ObjRoutedEnemy::ApplyDisp()
{
	Enemy.ApplyDisp();
}

bool gmk::ObjRoutedEnemy::IsValid() const
{
	if (not gmk::ObjRoute::IsValid())
	{
		return false;
	}

	if (not Enemy.IsValid())
	{
		return false;
	}

	return true;
}

bool gmk::ObjRoutedEnemy::IsValidView() const
{
	if (not Enemy.IsValidView())
	{
		return false;
	}

	return true;
}

uint32 gmk::ObjRoutedEnemy::GetGameObjCount() const
{
	return Enemy.GetGameObjCount();
}

GfObjHandle gmk::ObjRoutedEnemy::GetGameObjHandle(uint32 InIndex) const
{
	if (InIndex < Enemy.GetGameObjCount())
	{
		return Enemy.GetGameObjHandle(InIndex);
	}

	return GfObjHandle();
}

gmk::IObjList* gmk::ObjRoutedEnemy::GetPointList() const
{
	return GetSet()->GetList(gmk::Type_RoutedEnemyPoint);
}

bool gmk::ObjRoutedEnemy::IEnemy_GetCheckPos(mm::Vec3& OutPosition)
{
	if (not gmk::Util::IsPlayerExist())
	{
		return false;
	}

	return GetNearestPos(OutPosition, gmk::Util::GetPlayerPos());
}

bool gmk::ObjRoutedEnemy::IEnemy_FindPopPosRot(mm::Vec3& OutPosition, mm::Vec3& OutRotation, GfObjHandle InGameObjHandle, const gmk::EnemyPopTypeInfo& InTypeInfo)
{
	PopRouteNavi = FindFreeRouteNavi();

	if (not PopRouteNavi)
	{
		return false;
	}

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
						Enemy.GetSquad()->GetPosRot(OutPosition, OutRotation.Y, SquadMemberIndex);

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
	}
	else
	{
		gmk::RouteNaviParams RouteNaviParams;

		RouteNaviParams.RouteObjSetId = GetSet()->GetId();
		RouteNaviParams.RouteObjType = GetType();
		RouteNaviParams.RouteObjIndex = BaseParams.Index;
		RouteNaviParams.SideOffset = mm::ThreadRand::Float(-1.0f, 1.0f);

		PopRouteNavi->Create(RouteNaviParams);

		if (not PopRouteNavi->IsValid())
		{
			return false;
		}

		const gmk::bin::ObjRoutedEnemy& BinRoutedEnemy = GetBinData();
		gmk::RouteInitResult InitResult;

		if (BinRoutedEnemy.PopPointIndex >= 0)
		{
			if (IsPopPointRouteEnd(PopRouteNavi))
			{
				if (not (BinRoutedEnemy.Flags & gmk::bin::RoutedEnemyFlag_Closed))
				{
					uint32 StartPointIndex;
					uint32 EndPointIndex;
					bool bDir;

					if (BinRoutedEnemy.PopPointIndex == BinRoutedEnemy.PointIndexStart)
					{
						if (PopRouteNavi->IsReverse())
						{
							StartPointIndex = BinRoutedEnemy.PointIndexStart + 1;
							EndPointIndex = BinRoutedEnemy.PointIndexStart;
							bDir = false;
						}
						else
						{
							StartPointIndex = BinRoutedEnemy.PointIndexStart;
							EndPointIndex = BinRoutedEnemy.PointIndexStart + 1;
							bDir = true;
						}
					}
					else if (BinRoutedEnemy.PopPointIndex == BinRoutedEnemy.PointIndexEnd - 1)
					{
						if (PopRouteNavi->IsReverse())
						{
							StartPointIndex = BinRoutedEnemy.PopPointIndex;
							EndPointIndex = BinRoutedEnemy.PopPointIndex - 1;
							bDir = true;
						}
						else
						{
							StartPointIndex = BinRoutedEnemy.PopPointIndex - 1;
							EndPointIndex = BinRoutedEnemy.PopPointIndex;
							bDir = false;
						}
					}
					else
					{
						return false;
					}

					mm::Vec3 StartPos;
					mm::Vec3 EndPos;

					if (not GetPointPos(StartPos, StartPointIndex - BinRoutedEnemy.PointIndexStart))
					{
						return false;
					}

					if (not GetPointPos(EndPos, EndPointIndex - BinRoutedEnemy.PointIndexStart))
					{
						return false;
					}

					InitResult.Pos = bDir ? StartPos : EndPos;
					InitResult.Dir = mm::Vec3::Normalize(EndPos - StartPos);
				}
				else
				{
					return false;
				}
			}
			else
			{
				if (not PopRouteNavi->Init(InitResult, BinRoutedEnemy.PopPointIndex - BinRoutedEnemy.PointIndexStart, 0.0f))
				{
					return false;
				}
			}
		}
		else
		{
			if (not PopRouteNavi->InitAtRandom(InitResult))
			{
				return false;
			}
		}

		OutPosition = InitResult.Pos;
		OutRotation.Y = mm::Math::ATan2(InitResult.Dir.X, InitResult.Dir.Z);
	}

	OutRotation.X = 0.0f;
	OutRotation.Z = 0.0f;

	if (InTypeInfo.bNavi)
	{
		if (not gmk::Util::GetPositionYSnap(OutPosition, OutPosition + mm::Vec3(0.0f, 3.0f, 0.0f), 6.0f))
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

bool gmk::ObjRoutedEnemy::IEnemy_IsYSnap()
{
	return false;
}

bool gmk::ObjRoutedEnemy::IEnemy_OnPopGameObj(GfObjHandle InGameObjHandle)
{
	uint32 SquadMemberIndex;

	if (GetSquadMemberIndex(SquadMemberIndex, InGameObjHandle))
	{
		return true;
	}

	if (PopRouteNavi)
	{
		BindRouteNavi(InGameObjHandle, PopRouteNavi);

		PopRouteNavi = nullptr;

		return true;
	}

	return false;
}

void gmk::ObjRoutedEnemy::IEnemy_OnCreateGameObjs(uint32 InCount)
{
	CreateRouteNavis(InCount);
}

void gmk::ObjRoutedEnemy::OnEnemyDead(GfObjHandle InGameObjHandle)
{
	UnbindRouteNavi(InGameObjHandle, true);

	Enemy.OnEnemyDead(InGameObjHandle);
}

void gmk::ObjRoutedEnemy::SetTriggerPopCondMatched(bool bInMatched)
{
	Enemy.SetTriggerPopCondMatched(bInMatched);
}

void gmk::ObjRoutedEnemy::ClearRepopCounter()
{
	Enemy.ClearRepopCounter();
}

bool gmk::ObjRoutedEnemy::RequestForcePop(const gmk::EnemyForcePopParams& InParams)
{
	return Enemy.RequestForcePop(InParams);
}

bool gmk::ObjRoutedEnemy::IsForcePopRequested() const
{
	return Enemy.IsForcePopRequested();
}

void gmk::ObjRoutedEnemy::CreateRouteNavis(uint32 InCount)
{
	DisposeRouteNavis();

	NaviInfos.Initialize(GfMem_Program);
	NaviInfos.Resize(InCount);
}

void gmk::ObjRoutedEnemy::DisposeRouteNavis()
{
	NaviInfos.Finalize();
}

void gmk::ObjRoutedEnemy::BindRouteNavi(GfObjHandle InGameObjHandle, gmk::RouteNavi* InRouteNavi)
{
	if (not InGameObjHandle)
	{
		return;
	}

	UnbindRouteNavi(InGameObjHandle, true);

	for (gmk::RoutedEnemyNaviInfo& NaviInfo : NaviInfos)
	{
		if (&NaviInfo.RouteNavi == InRouteNavi)
		{
			NaviInfo.GameObjHandle = InGameObjHandle;

			break;
		}
	}
}

void gmk::ObjRoutedEnemy::UnbindRouteNavi(GfObjHandle InGameObjHandle, bool bInDispose)
{
	if (not InGameObjHandle)
	{
		return;
	}

	for (gmk::RoutedEnemyNaviInfo& NaviInfo : NaviInfos)
	{
		if (NaviInfo.GameObjHandle == InGameObjHandle)
		{
			NaviInfo.GameObjHandle = GfObjHandle();

			if (bInDispose)
			{
				NaviInfo.RouteNavi.Dispose();
			}

			break;
		}
	}
}

gmk::RouteNavi* gmk::ObjRoutedEnemy::FindRouteNavi(GfObjHandle InGameObjHandle)
{
	for (gmk::RoutedEnemyNaviInfo& NaviInfo : NaviInfos)
	{
		if (NaviInfo.GameObjHandle == InGameObjHandle)
		{
			return &NaviInfo.RouteNavi;
		}
	}

	return nullptr;
}

gmk::RouteNavi* gmk::ObjRoutedEnemy::FindFreeRouteNavi()
{
	for (gmk::RoutedEnemyNaviInfo& NaviInfo : NaviInfos)
	{
		if (not NaviInfo.GameObjHandle)
		{
			return &NaviInfo.RouteNavi;
		}
	}

	return nullptr;
}

bool gmk::ObjRoutedEnemy::IsStopAtEnd() const
{
	return GetBinData().Flags & gmk::bin::RoutedEnemyFlag_StopAtEnd;
}

bool gmk::ObjRoutedEnemy::IsPopPointRouteEnd(gmk::RouteNavi* InRouteNavi) const
{
	if (not InRouteNavi->IsValid())
	{
		return false;
	}

	const gmk::bin::ObjRoutedEnemy& BinRoutedEnemy = GetBinData();

	if (BinRoutedEnemy.Flags & gmk::bin::RoutedEnemyFlag_StopAtEnd)
	{
		if (BinRoutedEnemy.PopPointIndex == BinRoutedEnemy.PointIndexStart)
		{
			if (InRouteNavi->IsReverse())
			{
				return true;
			}
		}
		else if (BinRoutedEnemy.PopPointIndex == BinRoutedEnemy.PointIndexEnd - 1)
		{
			if (not InRouteNavi->IsReverse())
			{
				return true;
			}
		}
	}

	return false;
}

bool gmk::ObjRoutedEnemy::GetSquadMemberIndex(uint32& OutIndex, GfObjHandle InGameObjHandle) const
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

gmk::Squad* gmk::ObjRoutedEnemy::GetSquad() const
{
	return Enemy.GetSquad();
}

const gmk::DistHeightCond& gmk::ObjRoutedEnemy::GetDepopDistance() const
{
	return Enemy.GetDepopDistance();
}

bool gmk::ObjRoutedEnemy::HasArrangeId(uint32 InArrangeId, bool bInGuaranteeOnly)
{
	return Enemy.HasArrangeId(InArrangeId, bInGuaranteeOnly);
}

bool gmk::ObjRoutedEnemy::HasGenusId(uint32 InGenusId, bool bInGuaranteeOnly)
{
	return Enemy.HasGenusId(InGenusId, bInGuaranteeOnly);
}

bool gmk::ObjRoutedEnemy::IsPopCondMatchedExceptDist() const
{
	return Enemy.IsPopCondMatchedExceptDist();
}

bool gmk::ObjRoutedEnemy::IsRepop() const
{
	return Enemy.IsRepop();
}

bool gmk::ObjRoutedEnemy::IsInvincible() const
{
	return Enemy.IsInvincibleCondMatched();
}
