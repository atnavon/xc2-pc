#include "GfFieldLocatorBattleEnemy.h"

#include "GfBdat_CHR_EnArrange.h"
#include "GfGameUtil.h"
#include "GfObjAcc.h"
#include "GfQuestTarget.h"

#include "fw/Transform.h"

#include "gmk/Manager.h"
#include "gmk/ObjEnemy.h"
#include "gmk/ObjRoutedEnemy.h"

GfFieldLocatorEnemy* GfFieldLocatorEnemy::Create(GfQuestHandle InQuestHandle, uint32 InEnemyId)
{
	return mm::New<GfFieldLocatorEnemy>(MM_TAG_ALLOC(GfMem_Program), InQuestHandle, InEnemyId);
}

GfFieldLocatorEnemy::GfFieldLocatorEnemy(GfQuestHandle InQuestHandle, uint32 InArrangeId)
{
	QuestHandle = InQuestHandle;
	ArrangeId = InArrangeId;
	MapId = CHR_EnArrange_ZoneID(InArrangeId);

	if (not MapId)
	{
		ArrangeId = 0;

		return;
	}

	GmkSetId = gmk::Manager::Get().FindSetIdByMapId(MapId);
	IconId = GfGameUtil::GetQuestIconId(GfQuestTarget::GetIconTypeBattle(InArrangeId, GfObjHandle(), InQuestHandle, true));

	if (IconId == NO_INDEX)
	{
		IconId = GfIconId_Scenario;
	}
}

GfFieldLocatorEnemy::~GfFieldLocatorEnemy()
{
}

void GfFieldLocatorEnemy::Update()
{
	if (not GmkSetId or not ArrangeId)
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

			if (not IterEnemyObj->HasArrangeId(ArrangeId, true))
			{
				return false;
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
					Positions.Add(GameObjAcc.GetWorldTransformNoSync().Position);

					bAny = true;
				}
			}

			if (not bAny and IterEnemyObj->IsRepop())
			{
				Positions.Add(IterEnemyObj->GetPosition());
			}

			return false;
		});

		GmkSet->TraverseObj<gmk::ObjRoutedEnemy>([&](gmk::ObjRoutedEnemy* IterRoutedEnemyObj)
		{
			if (Positions.IsFull())
			{
				return true;
			}

			if (not IterRoutedEnemyObj->HasArrangeId(ArrangeId, true))
			{
				return false;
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
					Positions.Add(GameObjAcc.GetWorldTransformNoSync().Position);

					bAny = true;
				}
			}

			if (not bAny and IterRoutedEnemyObj->IsRepop())
			{
				mm::Vec3 RoutePoint;

				if (IterRoutedEnemyObj->GetPointPos(RoutePoint, 0))
				{
					Positions.Add(RoutePoint);
				}
			}

			return false;
		});
	}
}

uint32 GfFieldLocatorEnemy::GetPositionCount() const
{
	return Positions.GetSize();
}

mm::Vec3 GfFieldLocatorEnemy::GetPosition(uint32 InIndex) const
{
	return Positions[InIndex];
}
