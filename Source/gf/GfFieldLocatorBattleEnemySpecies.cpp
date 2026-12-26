#include "GfFieldLocatorBattleEnemySpecies.h"

#include "GfDataObjAcc.h"
#include "GfGameManager.h"
#include "GfGameUtil.h"
#include "GfObjAcc.h"
#include "GfQuestTarget.h"

#include "fw/Transform.h"

#include "gmk/Manager.h"
#include "gmk/ObjEnemy.h"
#include "gmk/ObjRoutedEnemy.h"

GfFieldLocatorEnemySpecies* GfFieldLocatorEnemySpecies::Create(GfQuestHandle InQuestHandle, uint32 InGenusId)
{
	return mm::New<GfFieldLocatorEnemySpecies>(MM_TAG_ALLOC(GfMem_Program), InQuestHandle, InGenusId);
}

GfFieldLocatorEnemySpecies::GfFieldLocatorEnemySpecies(GfQuestHandle InQuestHandle, uint32 InGenusId)
{
	QuestHandle = InQuestHandle;
	GenusId = InGenusId;
	MapId = GfGameManager::GetMapId();
	GmkSetId = gmk::Manager::Get().FindSetIdByMapId(MapId);
	IconId = GfGameUtil::GetQuestIconId(GfQuestTarget::GetIconTypeBattle(InGenusId, GfObjHandle(), InQuestHandle, true));

	if (IconId == NO_INDEX)
	{
		IconId = GfIconId_Scenario;
	}
}

GfFieldLocatorEnemySpecies::~GfFieldLocatorEnemySpecies()
{
}

void GfFieldLocatorEnemySpecies::Update()
{
	if (not GmkSetId or not GenusId)
	{
		return;
	}

	Positions.Clear();

	if (gmk::Set* GmkSet = gmk::Manager::Get().FindSetById(GmkSetId))
	{
		GmkSet->TraverseObj<gmk::ObjEnemy>([&](gmk::ObjEnemy* IterEnemyObj)
		{
			if (Positions.IsFull())
			{
				return true;
			}

			if (not IterEnemyObj->IsPopCondMatchedExceptDist())
			{
				return false;
			}

			uint32 GameObjCount = IterEnemyObj->GetGameObjCount();
			bool bAny = false;

			for (uint32 i = 0; i < GameObjCount; ++i)
			{
				GfObjHandle GameObjHandle = IterEnemyObj->GetGameObjHandle(i);
				GfObjAcc GameObjAcc(GameObjHandle);

				if (GameObjAcc.IsValidTransform() and not GfGameUtil::IsGameObjWait(GameObjHandle))
				{
					GfDataObjAcc DataAcc(GameObjHandle);

					if (DataAcc.IsValid() and DataAcc.GetGenusId() == GenusId)
					{
						Positions.Add(GameObjAcc.GetWorldTransformNoSync().Position);
					}

					bAny = true;
				}
			}

			if (not bAny and IterEnemyObj->IsRepop())
			{
				if (IterEnemyObj->HasGenusId(GenusId, true))
				{
					Positions.Add(IterEnemyObj->GetPosition());
				}
			}

			return false;
		});

		GmkSet->TraverseObj<gmk::ObjRoutedEnemy>([&](gmk::ObjRoutedEnemy* IterRoutedEnemyObj)
		{
			if (Positions.IsFull())
			{
				return true;
			}

			if (not IterRoutedEnemyObj->IsPopCondMatchedExceptDist())
			{
				return false;
			}

			uint32 GameObjCount = IterRoutedEnemyObj->GetGameObjCount();
			bool bAny = false;

			for (uint32 i = 0; i < GameObjCount; ++i)
			{
				GfObjHandle GameObjHandle = IterRoutedEnemyObj->GetGameObjHandle(i);
				GfObjAcc GameObjAcc(GameObjHandle);

				if (GameObjAcc.IsValidTransform() and not GfGameUtil::IsGameObjWait(GameObjHandle))
				{
					GfDataObjAcc DataAcc(GameObjHandle);

					if (DataAcc.IsValid() and DataAcc.GetGenusId() == GenusId)
					{
						Positions.Add(GameObjAcc.GetWorldTransformNoSync().Position);
					}

					bAny = true;
				}
			}

			if (not bAny and IterRoutedEnemyObj->IsRepop())
			{
				mm::Vec3 RoutePoint;

				if (IterRoutedEnemyObj->HasGenusId(GenusId, true) and IterRoutedEnemyObj->GetPointPos(RoutePoint, 0))
				{
					Positions.Add(RoutePoint);
				}
			}

			return false;
		});
	}
}

uint32 GfFieldLocatorEnemySpecies::GetPositionCount() const
{
	return Positions.GetSize();
}

mm::Vec3 GfFieldLocatorEnemySpecies::GetPosition(uint32 InIndex) const
{
	return Positions[InIndex];
}
