#include "GfGameInsideBattleLock.h"

#include "GfObj.h"
#include "GfObjAcc.h"
#include "GfObjSetup.h"
#include "GfObjUtil.h"
#include "GfRelativeSummonEnemy.h"
#include "GfSummonEnemyManager.h"

#include "gmk/Manager.h"
#include "gmk/ObjBattleLock.h"

void GfGameInsideBattleLock::Update(const fw::UpdateInfo& InUpdateInfo)
{
	if (not gmk::Manager::GetPtr())
	{
		return;
	}

	This->UpdateInfos();
	This->bActive = false;

	gmk::Manager::Get().TraverseObj<gmk::ObjBattleLock>([](gmk::ObjBattleLock* IterBattleLockObj)
	{
		if (IterBattleLockObj->IsActive())
		{
			This->bActive = true;

			return true;
		}

		return false;
	});
}

void GfGameInsideBattleLock::UpdateInfo(GfObjHandle InObjHandle)
{
	This->Infos[InObjHandle] = IsInsideBattleLock(InObjHandle);
}

bool GfGameInsideBattleLock::IsInsideBattleLock(GfObjHandle InObjHandle)
{
	GfObjAcc ObjAcc(InObjHandle);

	if (ObjAcc.GetType() != GfObjType_Enemy)
	{
		return false;
	}

	mm::Vec3 Position;

	if (ObjAcc.IsValidTransform())
	{
		Position = ObjAcc.GetWorldTransform().Position;
	}
	else
	{
		Position = GfObjUtil::GetSetup(InObjHandle)->Position;
	}

	return IsInside(Position);
}

bool GfGameInsideBattleLock::IsInside(GfObjHandle InObjHandle)
{
	GfObjAcc ObjAcc(InObjHandle);

	if (ObjAcc.GetType() != GfObjType_Enemy)
	{
		return false;
	}

	return This->Infos[InObjHandle];
}

bool GfGameInsideBattleLock::IsInside(const mm::Vec3& InPosition)
{
	gmk::Manager& GmkManager = gmk::Manager::Get();

	if (not GmkManager.IsSetsReady())
	{
		return false;
	}

	bool bInside = false;

	gmk::Manager::Get().TraverseObj<gmk::ObjBattleLock>([&](gmk::ObjBattleLock* IterBattleLockObj)
	{
		if (IterBattleLockObj->IsActive())
		{
			bInside = IterBattleLockObj->IsInsideShape(InPosition, 0.0f);

			return true;
		}

		return false;
	});

	return bInside;
}

bool GfGameInsideBattleLock::IsActive()
{
	return This->bActive;
}

GfGameInsideBattleLock::GfGameInsideBattleLock()
{
	Infos.Initialize(fw::Mem_Proc);
}

GfGameInsideBattleLock::~GfGameInsideBattleLock()
{
}

void GfGameInsideBattleLock::UpdateInfos()
{
	Infos.Clear();

	gmk::Manager::Get().TraverseObj(gmk::Type_Enemy, [](gmk::Obj* IterGmkObj) -> bool
	{
		uint32 GameObjCount = IterGmkObj->GetGameObjCount();

		for (uint32 i = 0; i < GameObjCount; ++i)
		{
			UpdateInfo(IterGmkObj->GetGameObjHandle(i));
		}

		return false;
	});
	gmk::Manager::Get().TraverseObj(gmk::Type_RoutedEnemy, [](gmk::Obj* IterGmkObj) -> bool
	{
		uint32 GameObjCount = IterGmkObj->GetGameObjCount();

		for (uint32 i = 0; i < GameObjCount; ++i)
		{
			UpdateInfo(IterGmkObj->GetGameObjHandle(i));
		}

		return false;
	});

	uint32 SummonCount = GfSummonEnemyManager::GetSummonCount();

	for (uint32 i = 0; i < SummonCount; ++i)
	{
		if (GfRelativeSummonEnemy* Summon = GfSummonEnemyManager::GetSummon(i))
		{
			uint32 EnemyCount = Summon->GetEnemyCount();

			for (uint32 j = 0; j < EnemyCount; ++j)
			{
				UpdateInfo(Summon->GetEnemy(j));
			}
		}
	}
}
