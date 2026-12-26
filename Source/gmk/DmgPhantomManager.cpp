#include "DmgPhantomManager.h"

#include "ObjDmgGimmick.h"

#include "fw/ColiObj.h"
#include "fw/ColiQuery.h"
#include "fw/Framework.h"

#include "gf/GfComCollider.h"
#include "gf/GfDataObjAcc.h"
#include "gf/GfEventManager.h"
#include "gf/GfFieldDamageManager.h"
#include "gf/GfGameManager.h"
#include "gf/GfGamePlayerFormation.h"
#include "gf/GfMessage.h"
#include "gf/GfObj.h"
#include "gf/GfObjManager.h"
#include "gf/GfObjUtil.h"
#include "gf/GfSaveData.h"

gmk::DmgPhantomManager::DmgPhantomManager()
{
	Create();
}

gmk::DmgPhantomManager::~DmgPhantomManager()
{
	Dispose();
}

void gmk::DmgPhantomManager::IGfObjListener_OnEvent(GfObjEventType InType, GfObjHandle InObjHandle, GfObjType InObjType)
{
	if (mm::OneOf(InObjType, GfObjType_Driver, GfObjType_Blade))
	{
		uint32 MemberIndex = GfGamePlayerFormation::FindMember(InObjHandle);

		if (MemberIndex == NO_INDEX or not GfGamePlayerFormation::IsMainChar(MemberIndex))
		{
			return;
		}
	}
	else if (InObjType == GfObjType_Enemy)
	{
		GfDataObjAcc DataAcc(InObjHandle);
		const GfEnemyData* EnemyData = DataAcc.GetEnemyData();

		if (not EnemyData or not (EnemyData->Flags & GfEnemyDataFlag_FieldDamage))
		{
			return;
		}
	}
	else
	{
		return;
	}

	if (InType == GfObjEventType_DestroyBegin)
	{
		RemoveTargetInfo(InObjHandle);
	}
	else if (InType == GfObjEventType_CreateEnd)
	{
		AddTargetInfo(InObjHandle);
	}
}

void gmk::DmgPhantomManager::IGfEvent_PartyMover(GfObjHandle InObjHandle, bool bInEnable)
{
	GfObjType ObjType = GfObjUtil::GetType(InObjHandle);

	if (not mm::OneOf(ObjType, GfObjType_Driver, GfObjType_Blade))
	{
		return;
	}

	if (bInEnable)
	{
		if (GfGameManager::IsPartyMover(InObjHandle))
		{
			AddTargetInfo(InObjHandle);
		}
	}
	else
	{
		RemoveTargetInfo(InObjHandle);
	}
}

void gmk::DmgPhantomManager::Create()
{
	GfObjManager::AddListener(this, GfObjEventType_All);
	GfEventManager::AddListener(this);

	TargetInfos.Initialize(GfMem_Program, GfObjManager::GetObjCapacity(GfObjType_Enemy) + GF_PARTY_ACTIVE_MAX);
}

void gmk::DmgPhantomManager::Dispose()
{
	TargetInfos.Finalize();

	GfEventManager::RemoveListener(this);
	GfObjManager::RemoveListener(this);
}

void gmk::DmgPhantomManager::Update(float InDeltaTime)
{
	float DeltaTime = InDeltaTime;

	if (GfGameManager::IsBattle())
	{
		DeltaTime *= fw::Framework::Get().GetLayerSpeed(GfObjLayer_Game1);
	}

	fw::ColiQueryResult QueryResult;
	fw::ColiQueryParams QueryParams;

	QueryParams.Type = fw::ColiQueryType_Check;
	QueryParams.Flags = fw::ColiQueryFlag_Phantom;
	QueryParams.MaterialFlags = fw::ColiMaterialFlag_Trigger;

	for (gmk::DmgPhantomTargetInfo& TargetInfo : TargetInfos)
	{
		GfObj* Obj = GfObjUtil::GetObj(TargetInfo.ObjHandle);

		if (not Obj)
		{
			continue;
		}

		GfComCollider* ColliderComponent = Obj->GetColliderComponent();

		if (not ColliderComponent)
		{
			continue;
		}

		fw::ColiObj* ColiObj = ColliderComponent->GetColiObj(0);

		if (not ColiObj or not ColiObj->IsActivate())
		{
			continue;
		}

		gmk::ObjDmgGimmick* DmgGimmickObj = nullptr;

		if (fw::ColiQuery::TestObjectPhantom(QueryResult, ColiObj, QueryParams))
		{
			for (uint32 i = 0; i < QueryResult.HitCount; ++i)
			{
				if (fw::ColiObj* HitColiObj = QueryResult.Hits[i].ColiObj)
				{
					DmgGimmickObj = mm::RTTI::Cast<gmk::ObjDmgGimmick>(HitColiObj->GetUserData());

					if (DmgGimmickObj)
					{
						break;
					}
				}
			}
		}

		if (not DmgGimmickObj or not DmgGimmickObj->IsValid())
		{
			TargetInfo.DmgGimmickId = 0;
			TargetInfo.Elapsed = 0.0f;

			continue;
		}

		float DamageInterval = DmgGimmickObj->GetDamageInterval();

		if (TargetInfo.DmgGimmickId != DmgGimmickObj->GetId())
		{
			TargetInfo.DmgGimmickId = DmgGimmickObj->GetId();
			TargetInfo.Elapsed = DamageInterval;
		}

		TargetInfo.Elapsed += DeltaTime;

		if (TargetInfo.Elapsed < DamageInterval)
		{
			continue;
		}

		TargetInfo.Elapsed = 0.0f;

		if (not GfGameManager::IsEnableGimmickPhantomDamage() or not TargetInfo.ObjHandle or not TargetInfo.DmgGimmickId)
		{
			continue;
		}

		switch (GfObjUtil::GetType(TargetInfo.ObjHandle))
		{
			case GfObjType_Driver:
			case GfObjType_Blade:
			{
				GfMsgPcApplyFieldDamage DamageMsg;

				DamageMsg.DamageRate = DmgGimmickObj->GetPlayerDamageRate();

				Obj->ReceiveMessage(DamageMsg);

				break;
			}
			case GfObjType_Enemy:
			{
				GfFieldDamageManager::ApplyDamage(TargetInfo.ObjHandle, DmgGimmickObj->GetEnemyDamageRate());

				break;
			}
		}
	}
}

void gmk::DmgPhantomManager::AddTargetInfo(GfObjHandle InGameObjHandle)
{
	if (TargetInfos.IsFull())
	{
		return;
	}

	if (TargetInfos.ContainsWhere([InGameObjHandle](const gmk::DmgPhantomTargetInfo& IterTargetInfo)
	{
		return IterTargetInfo.ObjHandle == InGameObjHandle;
	}))
	{
		return;
	}

	gmk::DmgPhantomTargetInfo& TargetInfo = TargetInfos.Add();

	TargetInfo.ObjHandle = InGameObjHandle;
}

void gmk::DmgPhantomManager::RemoveTargetInfo(GfObjHandle InGameObjHandle)
{
	if (InGameObjHandle)
	{
		TargetInfos.RemoveWhere([InGameObjHandle](const gmk::DmgPhantomTargetInfo& IterTargetInfo)
		{
			return IterTargetInfo.ObjHandle == InGameObjHandle;
		});
	}
}

bool gmk::DmgPhantomManager::IsObjInside(GfObjHandle InGameObjHandle) const
{
	return TargetInfos.ContainsWhere([InGameObjHandle](const gmk::DmgPhantomTargetInfo& IterTargetInfo)
	{
		return IterTargetInfo.ObjHandle and IterTargetInfo.DmgGimmickId and IterTargetInfo.ObjHandle == InGameObjHandle;
	});
}
