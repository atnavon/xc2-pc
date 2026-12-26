#include "GfSummonEnemyManager.h"

#include "GfComBehaviorEnemy.h"
#include "GfComTransform.h"
#include "GfDataObjAcc.h"
#include "GfGameObjManager.h"
#include "GfObj.h"
#include "GfObjAcc.h"
#include "GfObjUtil.h"
#include "GfRelativeSummonEnemy.h"

#include "gmk/Manager.h"
#include "gmk/ObjEnemy.h"
#include "gmk/Util.h"

void GfSummonEnemyManager::Update(float InDeltaTime)
{
	for (uint32 i = 0; i < This->Summons.GetSize(); ++i)
	{
		GfRelativeSummonEnemy* Summon = This->Summons[i];

		Summon->Update();

		if (not Summon->IsValid())
		{
			mm::Delete(GfMem_Program, Summon);

			This->Summons.RemoveAt(i);

			i--;
		}
	}
}

bool GfSummonEnemyManager::ExecAbsoluteSummon(GfObjHandle InObjHandle, float InRadius, uint32 InGenusId, uint32 InSummonIndex)
{
	GfObj* Obj = GfObjUtil::GetObj(InObjHandle);

	if (not Obj)
	{
		return false;
	}

	GfComTransform* TransformComponent = Obj->GetTransformComponent();

	if (not TransformComponent)
	{
		return false;
	}

	mm::Vec3 Position = TransformComponent->GetPosition();
	float RadiusSqr = mm::Math::Sqr(InRadius);

	for (GfObjHandle EnemyObjHandle : *GfGameObjManager::GetObjList(GfObjType_Enemy))
	{
		if (InGenusId)
		{
			GfDataObjAcc EnemyDataAcc(EnemyObjHandle);

			if (EnemyDataAcc.GetGenusId() != InGenusId)
			{
				continue;
			}
		}

		GfObjAcc EnemyObjAcc(EnemyObjHandle);
		GfObj* EnemyObj = EnemyObjAcc.GetObj();

		if (not EnemyObj or GfObjUtil::TestInvincible(EnemyObjHandle))
		{
			continue;
		}

		if (GfComBehaviorEnemy* BehaviorComponent = EnemyObj->GetBehaviorEnemyComponent())
		{
			if (mm::Vec3::DistanceSqr(Position, EnemyObjAcc.GetWorldTransformNoSync().Position) <= RadiusSqr)
			{
				BehaviorComponent->ChangeBattle();
			}
		}
	}

	gmk::EnemyForcePopParams ForcePopParams;

	ForcePopParams.GenusId = InGenusId;

	gmk::Manager::Get().TraverseObj<gmk::ObjEnemy>([&](gmk::ObjEnemy* IterEnemyObj)
	{
		if (IterEnemyObj->IsValid() and mm::Bit::Test(IterEnemyObj->GetSummonBitmap(), InSummonIndex))
		{
			if (mm::Vec3::DistanceSqr(Position, IterEnemyObj->GetPosition()) <= RadiusSqr and IterEnemyObj->IsPopCondMatchedOfSummon())
			{
				IterEnemyObj->RequestForcePop(ForcePopParams);
			}
		}

		return false;
	});

	return true;
}

bool GfSummonEnemyManager::ExecRelativeSummon(GfObjHandle InParentObjHandle, uint32 InSummonId)
{
	if (This->Summons.IsFull())
	{
		return false;
	}

	GfRelativeSummonEnemyParams Params;

	Params.OwnerObjHandle = InParentObjHandle;
	Params.SummonId = InSummonId;

	This->Summons.Add(mm::New<GfRelativeSummonEnemy>(MM_TAG_ALLOC(GfMem_Program), Params));

	return true;
}

uint32 GfSummonEnemyManager::GetSummonCount()
{
	return This->Summons.GetSize();
}

GfRelativeSummonEnemy* GfSummonEnemyManager::GetSummon(uint32 InIndex)
{
	return This->Summons[InIndex];
}

GfSummonEnemyManager::GfSummonEnemyManager()
{
}

GfSummonEnemyManager::~GfSummonEnemyManager()
{
	for (GfRelativeSummonEnemy* Summon : Summons)
	{
		mm::Delete(GfMem_Program, Summon);
	}

	for (GfObjHandle ObjHandle : *GfGameObjManager::GetObjList(GfObjType_Enemy))
	{
		if (gmk::ObjEnemy* GmkObj = gmk::Util::GetBoundGameObj(ObjHandle)->TryAs<gmk::ObjEnemy>())
		{
			if (GmkObj->GetSummonBitmap() != 0)
			{
				GfObjUtil::Destroy(ObjHandle);
			}
		}
	}
}
