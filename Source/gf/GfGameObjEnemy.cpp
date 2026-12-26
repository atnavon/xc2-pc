#include "GfGameObjEnemy.h"

#include "GfBdat_RSC_En.h"
#include "GfComBehaviorEnemy.h"
#include "GfDataObjAcc.h"
#include "GfObj.h"
#include "GfObjAcc.h"
#include "GfObjUtil.h"

#include "fw/ColiQuery.h"
#include "fw/Transform.h"

void GfGameObjEnemy::Update()
{
	uint32 UpdateCount = mm::Math::Min(This->EnemyPairs.GetSize(), 8);

	for (uint32 i = 0; i < UpdateCount; ++i)
	{
		GfGameObjEnemyPair Pair = This->EnemyPairs.PopFront();

		This->CalcGenusLink(Pair);

		This->EnemyPairs.PushBack(Pair);
	}
}

void GfGameObjEnemy::EnterEnemyObj(GfObjHandle InObjHandle)
{
	GfDataObjAcc DataAcc(InObjHandle);

	if (DataAcc.GetType() != GfObjType_Enemy or not DataAcc.IsGenusLink())
	{
		return;
	}

	GfObjAcc ObjAcc(InObjHandle);

	if (ObjAcc.IsEnemyBlade())
	{
		return;
	}

	if (This->SourceObjHandles.Contains(InObjHandle))
	{
		return;
	}

	This->SourceObjHandles.Add(InObjHandle);

	uint32 GenusId = DataAcc.GetGenusId();

	for (GfGameObjEnemyGenusInfo* GenusInfo : This->GenusInfos)
	{
		if (GenusInfo->GenusId == GenusId)
		{
			for (GfObjHandle GenusObjHandle : GenusInfo->ObjHandles)
			{
				if (This->EnemyPairs.IsFull())
				{
					break;
				}

				GfGameObjEnemyPair& Pair = This->EnemyPairs.PushBack();

				Pair.ObjHandle1 = InObjHandle;
				Pair.ObjHandle2 = GenusObjHandle;
			}

			GenusInfo->ObjHandles.Add(InObjHandle);

			return;
		}
	}

	GfGameObjEnemyGenusInfo* GenusInfo = mm::New<GfGameObjEnemyGenusInfo>(MM_TAG_ALLOC(GfMem_Program));

	GenusInfo->GenusId = GenusId;
	GenusInfo->ObjHandles.Add(InObjHandle);

	This->GenusInfos.Add(GenusInfo);
}

void GfGameObjEnemy::LeaveEnemyObj(GfObjHandle InObjHandle)
{
	GfDataObjAcc DataAcc(InObjHandle);

	if (DataAcc.GetType() != GfObjType_Enemy or not DataAcc.IsGenusLink())
	{
		return;
	}

	GfObjAcc ObjAcc(InObjHandle);

	if (ObjAcc.IsEnemyBlade())
	{
		return;
	}

	This->SourceObjHandles.Remove(InObjHandle);
	This->LinkObjHandles.Remove(InObjHandle);

	uint32 GenusId = DataAcc.GetGenusId();

	for (auto Iter = This->GenusInfos.Iter(); Iter; ++Iter)
	{
		GfGameObjEnemyGenusInfo* GenusInfo = *Iter;

		if (GenusInfo->GenusId == GenusId)
		{
			if (GenusInfo->ObjHandles.Remove(InObjHandle))
			{
				for (auto IterPair = This->EnemyPairs.Iter(); IterPair; ++IterPair)
				{
					GfGameObjEnemyPair& Pair = *IterPair;

					if (Pair.ObjHandle1 == InObjHandle or Pair.ObjHandle2 == InObjHandle)
					{
						IterPair.RemoveCurrent();
					}
				}

				if (GenusInfo->ObjHandles.IsEmpty())
				{
					Iter.RemoveCurrent();

					mm::Delete(GfMem_Program, GenusInfo);
				}
			}

			return;
		}
	}
}

bool GfGameObjEnemy::IsGenusLink(GfObjHandle InObjHandle)
{
	GfObjAcc ObjAcc(InObjHandle);

	if (ObjAcc.IsBattle())
	{
		return false;
	}

	return This->LinkObjHandles.Contains(InObjHandle);
}

GfGameObjEnemy::GfGameObjEnemy()
{
}

GfGameObjEnemy::~GfGameObjEnemy()
{
	for (GfGameObjEnemyGenusInfo* GenusInfo : GenusInfos)
	{
		mm::Delete(GfMem_Program, GenusInfo);
	}
}

static bool IsLure(GfObjHandle InObjHandle)
{
	if (GfObj* Obj = GfObjUtil::GetObj(InObjHandle))
	{
		if (GfComBehaviorEnemy* BehaviorEnemyComponent = Obj->GetBehaviorEnemyComponent())
		{
			return BehaviorEnemyComponent->IsLure();
		}
	}

	return false;
}

void GfGameObjEnemy::CalcGenusLink(GfGameObjEnemyPair& InPair)
{
	bool bPrevLineOfSight = InPair.bLineOfSight;

	InPair.bLineOfSight = false;

	GfObjAcc ObjAcc1(InPair.ObjHandle1);
	GfObjAcc ObjAcc2(InPair.ObjHandle2);

	if (not ObjAcc1 or not ObjAcc2)
	{
		return;
	}

	if (ObjAcc1.IsBattle() == ObjAcc2.IsBattle())
	{
		return;
	}

	if (IsLure(InPair.ObjHandle1) or IsLure(InPair.ObjHandle2))
	{
		return;
	}

	GfDataObjAcc DataAcc1(InPair.ObjHandle1);
	GfDataObjAcc DataAcc2(InPair.ObjHandle2);

	if (DataAcc1.GetHp() == 0 or DataAcc2.GetHp() == 0)
	{
		return;
	}

	float LinkRadiusSqr = mm::Math::Sqr(DataAcc1.GetGenusLinkRadius());

	if (LinkRadiusSqr <= MM_SMALL_FLOAT)
	{
		return;
	}

	if (mm::Vec3::DistanceSqr(ObjAcc1.GetWorldTransform().Position, ObjAcc2.GetWorldTransform().Position) < LinkRadiusSqr)
	{
		if (InPair.SearchBoneIndex1 == NO_INDEX)
		{
			InPair.SearchBoneIndex1 = ObjAcc1.GetBoneIndex(RSC_En_SearchBaseBone(ObjAcc1.GetEnemyResourceId()));
		}

		if (InPair.SearchBoneIndex2 == NO_INDEX)
		{
			InPair.SearchBoneIndex2 = ObjAcc2.GetBoneIndex(RSC_En_SearchBaseBone(ObjAcc2.GetEnemyResourceId()));
		}

		fw::Transform SearchBoneTransform1;
		fw::Transform SearchBoneTransform2;

		if (ObjAcc1.GetBoneTransformByIndex(SearchBoneTransform1, InPair.SearchBoneIndex1) and ObjAcc2.GetBoneTransformByIndex(SearchBoneTransform2, InPair.SearchBoneIndex2))
		{
			fw::ColiQueryResult QueryResult;
			fw::ColiQueryParams QueryParams;

			QueryParams.Type = fw::ColiQueryType_ResultOne;
			QueryParams.Flags = fw::ColiQueryFlag_Grand | fw::ColiQueryFlag_GrandChar;

			InPair.bLineOfSight = not fw::ColiQuery::TestLine(QueryResult, SearchBoneTransform1.Position, SearchBoneTransform2.Position, QueryParams);
		}
	}

	if (not bPrevLineOfSight and InPair.bLineOfSight)
	{
		GfObjHandle LinkObjHandle = ObjAcc1.IsBattle() ? InPair.ObjHandle2 : InPair.ObjHandle1;

		if (not LinkObjHandles.Contains(LinkObjHandle))
		{
			LinkObjHandles.Add(LinkObjHandle);
		}
	}
}
