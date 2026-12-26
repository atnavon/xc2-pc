#include "GfFieldLocatorBattleEnemyGroup.h"

#include "GfBdat_CHR_EnArrange.h"
#include "GfBdat_FLD_EnemyGroup.h"
#include "GfGameUtil.h"
#include "GfObjAcc.h"
#include "GfObjSetupEnemy.h"
#include "GfObjUtil.h"
#include "GfQuestTarget.h"

#include "fw/Transform.h"

#include "gmk/Manager.h"
#include "gmk/ObjEnemy.h"
#include "gmk/ObjRoutedEnemy.h"

GfFieldLocatorEnemyGroup* GfFieldLocatorEnemyGroup::Create(GfQuestHandle InQuestHandle, uint32 InGroupId)
{
	return mm::New<GfFieldLocatorEnemyGroup>(MM_TAG_ALLOC(GfMem_Program), InQuestHandle, InGroupId);
}

GfFieldLocatorEnemyGroup::GfFieldLocatorEnemyGroup(GfQuestHandle InQuestHandle, uint32 InGroupId)
{
	QuestHandle = InQuestHandle;
	GroupId = InGroupId;

	for (uint32 i = 0; i < ArrangeIds.GetCapacity(); ++i)
	{
		if (uint32 ArrangeId = FLD_EnemyGroup_EnemyID(InGroupId, i))
		{
			ArrangeIds.Add(ArrangeId);
		}
	}

	if (ArrangeIds.IsEmpty())
	{
		GroupId = 0;

		return;
	}

	MapId = CHR_EnArrange_ZoneID(ArrangeIds[0]);

	if (not MapId)
	{
		ArrangeIds.Clear();
		GroupId = 0;

		return;
	}

	GmkSetId = gmk::Manager::Get().FindSetIdByMapId(MapId);
	IconId = GfGameUtil::GetQuestIconId(GfQuestTarget::GetIconTypeBattle(InGroupId, GfObjHandle(), InQuestHandle, true));

	if (IconId == NO_INDEX)
	{
		IconId = GfIconId_Scenario;
	}
}

GfFieldLocatorEnemyGroup::~GfFieldLocatorEnemyGroup()
{
}

void GfFieldLocatorEnemyGroup::Update()
{
	if (not GmkSetId or not GroupId)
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
					if (GfObjSetupEnemy* ObjSetup = GfObjUtil::GetSetupEnemy(GameObjHandle))
					{
						for (uint32 ArrangeId : ArrangeIds)
						{
							if (ObjSetup->ArrangeId == ArrangeId)
							{
								Positions.Add(GameObjAcc.GetWorldTransformNoSync().Position);

								break;
							}
						}
					}

					bAny = true;
				}
			}

			if (not bAny and IterEnemyObj->IsRepop())
			{
				for (uint32 ArrangeId : ArrangeIds)
				{
					if (IterEnemyObj->HasArrangeId(ArrangeId, true))
					{
						Positions.Add(IterEnemyObj->GetPosition());

						break;
					}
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
					if (GfObjSetupEnemy* ObjSetup = GfObjUtil::GetSetupEnemy(GameObjHandle))
					{
						for (uint32 ArrangeId : ArrangeIds)
						{
							if (ObjSetup->ArrangeId == ArrangeId)
							{
								Positions.Add(GameObjAcc.GetWorldTransformNoSync().Position);

								break;
							}
						}
					}

					bAny = true;
				}
			}

			if (not bAny and IterRoutedEnemyObj->IsRepop())
			{
				for (uint32 ArrangeId : ArrangeIds)
				{
					mm::Vec3 RoutePoint;

					if (IterRoutedEnemyObj->HasArrangeId(ArrangeId, true) and IterRoutedEnemyObj->GetPointPos(RoutePoint, 0))
					{
						Positions.Add(RoutePoint);

						break;
					}
				}
			}

			return false;
		});
	}
}

uint32 GfFieldLocatorEnemyGroup::GetPositionCount() const
{
	return Positions.GetSize();
}

mm::Vec3 GfFieldLocatorEnemyGroup::GetPosition(uint32 InIndex) const
{
	return Positions[InIndex];
}
