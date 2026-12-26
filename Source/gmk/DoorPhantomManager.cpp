#include "DoorPhantomManager.h"

#include "ObjDoor.h"

#include "fw/ColiObj.h"
#include "fw/ColiQuery.h"

#include "gf/GfComCollider.h"
#include "gf/GfDataObjAcc.h"
#include "gf/GfObj.h"
#include "gf/GfObjManager.h"
#include "gf/GfObjUtil.h"
#include "gf/GfSaveData.h"

gmk::DoorPhantomManager::DoorPhantomManager()
{
	Create();
}

gmk::DoorPhantomManager::~DoorPhantomManager()
{
	Dispose();
}

void gmk::DoorPhantomManager::IGfObjListener_OnEvent(GfObjEventType InType, GfObjHandle InObjHandle, GfObjType InObjType)
{
	bool bTrack = false;

	if (mm::OneOf(InObjType, GfObjType_Driver, GfObjType_Blade))
	{
		bTrack = true;
	}
	else if (InObjType == GfObjType_Enemy)
	{
		GfDataObjAcc DataAcc(InObjHandle);

		if (const GfEnemyData* EnemyData = DataAcc.GetEnemyData())
		{
			if (EnemyData->Flags & GfEnemyDataFlag_OpenAutoDoor)
			{
				bTrack = true;
			}
		}
	}

	if (bTrack)
	{
		if (InType == GfObjEventType_CreateEnd)
		{
			AddTargetInfo(InObjHandle);
		}
		else if (InType == GfObjEventType_DestroyBegin)
		{
			RemoveTargetInfo(InObjHandle);
		}
	}
}

void gmk::DoorPhantomManager::Create()
{
	GfObjManager::AddListener(this, GfObjEventType_All);

	GameObjHandles.Initialize(GfMem_Program, GfObjManager::GetObjCapacity(GfObjType_Enemy) + GF_PARTY_ACTIVE_MAX);
}

void gmk::DoorPhantomManager::Dispose()
{
	GameObjHandles.Finalize();

	GfObjManager::RemoveListener(this);
}

void gmk::DoorPhantomManager::Update(float InDeltaTime)
{
	fw::ColiQueryResult QueryResult;
	fw::ColiQueryParams QueryParams;

	QueryParams.Type = fw::ColiQueryType_Check;
	QueryParams.Flags = fw::ColiQueryFlag_Phantom;
	QueryParams.MaterialFlags = fw::ColiMaterialFlag_Trigger;

	for (GfObjHandle GameObjHandle : GameObjHandles)
	{
		if (GfObj* Obj = GfObjUtil::GetObj(GameObjHandle))
		{
			if (GfComCollider* ColliderComponent = Obj->GetColliderComponent())
			{
				if (fw::ColiObj* ColiObj = ColliderComponent->GetColiObj(0))
				{
					if (fw::ColiQuery::TestObjectPhantom(QueryResult, ColiObj, QueryParams))
					{
						for (uint32 i = 0; i < QueryResult.HitCount; ++i)
						{
							if (fw::ColiObj* HitColiObj = QueryResult.Hits[i].ColiObj)
							{
								if (gmk::ObjDoor* DoorObj = mm::RTTI::Cast<gmk::ObjDoor>(HitColiObj->GetUserData()))
								{
									if (DoorObj->IsValid() and (DoorObj->IsOpenToPc() or Obj->GetType() != GfObjType_Enemy))
									{
										DoorObj->NotifyPhantomSimpleEnter();
									}
								}
							}
						}
					}
				}
			}
		}
	}
}

void gmk::DoorPhantomManager::AddTargetInfo(GfObjHandle InGameObjHandle)
{
	if (not GameObjHandles.IsFull())
	{
		GameObjHandles.Add(InGameObjHandle);
	}
}

void gmk::DoorPhantomManager::RemoveTargetInfo(GfObjHandle InGameObjHandle)
{
	if (InGameObjHandle)
	{
		GameObjHandles.Remove(InGameObjHandle);
	}
}
