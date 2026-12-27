#include "GfMenuLocation.h"

#include "GfBdat_FLD_QuestBattle.h"
#include "GfBdat_FLD_QuestCollect.h"
#include "GfBdat_FLD_QuestCondition.h"
#include "GfBdat_FLD_QuestTalk.h"
#include "GfBdat_FLD_RequestItemSet.h"
#include "GfBdat_FLD_wildcardData.h"
#include "GfFieldGimmick.h"
#include "GfFieldLocator.h"
#include "GfFieldLocatorBattleEnemy.h"
#include "GfFieldLocatorBattleEnemyGroup.h"
#include "GfFieldLocatorBattleEnemySpecies.h"
#include "GfFieldLocatorEventNotOrder.h"
#include "GfFieldLocatorGimmick.h"
#include "GfFieldLocatorPrecious.h"
#include "GfFieldLocatorPreciousNotOrder.h"
#include "GfFieldLocatorReach.h"
#include "GfFieldLocatorTalkDummyGroup.h"
#include "GfFieldLocatorTalkNpc.h"
#include "GfFieldLocatorTreasureBox.h"
#include "GfGameManager.h"
#include "GfItemUtil.h"
#include "GfMenuFullscreen.h"
#include "GfMenuObjCompass.h"
#include "GfObjAcc.h"
#include "GfQuestManager.h"
#include "GfQuestTarget.h"
#include "GfQuestTaskUtil.h"
#include "GfQuestUtil.h"

#include "fw/Transform.h"

#include "mm/Range.h"

void GfMenuLocation::PostUpdate(const fw::UpdateInfo& InUpdateInfo)
{
	if (not This)
	{
		return;
	}

	if (not GfMenuFullscreen::IsOpen() and not GfGameManager::IsEvent(false))
	{
		This->UpdateGroups();
	}
}

void GfMenuLocation::Reset()
{
	for (uint32 i = 0; i < GfMenuLocationType_COUNT; ++i)
	{
		ClearLocators((GfMenuLocationType)i);

		This->Groups[i].CompassPointCount = 0;
	}
}

void GfMenuLocation::UpdateGroups()
{
	for (uint32 i = 0; i < GfMenuLocationType_COUNT; ++i)
	{
		GfMenuLocationType Type = (GfMenuLocationType)i;
		GfMenuLocationGroup& Group = This->Groups[i];

		for (GfFieldLocator* Locator : Group.Locators)
		{
			Locator->Update();
		}

		UpdatePoints(Type);

		static constexpr uint32 CompassRangeTable[] =
		{
			0,
			0,
			50,
		};
		static constexpr uint32 CompassPointMaxTable[] =
		{
			5,
			5,
			2,
		};
		uint32 NewCompassPointCount = mm::Math::Min(Group.SortedPoints.GetSize(), CompassPointMaxTable[i]);

		for (uint32 j = Group.CompassPointCount; j < NewCompassPointCount; ++j)
		{
			GfMenuCompassLocatorParams CompassParams;

			CompassParams.Type = Type;
			CompassParams.Index = j;
			CompassParams.Range = CompassRangeTable[i];

			GfMenuObjCompass::AddLocator(CompassParams);
		}

		Group.CompassPointCount = mm::Math::Max(Group.CompassPointCount, NewCompassPointCount);
	}
}

void GfMenuLocation::UpdatePoints(GfMenuLocationType InType)
{
	GfObjHandle LeaderObjHandle = GfGameManager::GetPartyLeader();

	if (not LeaderObjHandle)
	{
		return;
	}

	GfMenuLocationGroup& Group = This->Groups[InType];
	mm::Vec3 LeaderPos = GfObjAcc(LeaderObjHandle).GetWorldTransform().Position;
	uint32 MapId = GfGameManager::GetMapId();

	Group.SortedPoints.Clear();

	for (uint32 i = 0; i < Group.Locators.GetSize(); ++i)
	{
		GfFieldLocator* Locator = Group.Locators[i];

		if (uint32 PositionCount = Locator->GetPositionCount())
		{
			for (uint32 j = 0; j < PositionCount; ++j)
			{
				mm::Vec3 Position = Locator->GetPosition(j);
				float Distance = mm::Vec3::Distance(LeaderPos, Position);

				GfMenuLocationSortedPoint& SortedPoint = Group.SortedPoints.Add();

				SortedPoint.LocatorIndex = i;
				SortedPoint.InstanceIndex = j;
				SortedPoint.Distance = Distance;
			}
		}
		else if (Locator->GetMapId() != MapId)
		{
			GfMenuLocationSortedPoint& SortedPoint = Group.SortedPoints.Add();

			SortedPoint.LocatorIndex = i;
			SortedPoint.InstanceIndex = UINT32_MAX;
			SortedPoint.Distance = FLT_MAX;
		}
	}

	Group.SortedPoints.Sort([](const GfMenuLocationSortedPoint& Point1, const GfMenuLocationSortedPoint& Point2)
	{
		if (Point1.Distance < Point2.Distance)
		{
			return true;
		}
		else if (Point1.Distance > Point2.Distance)
		{
			return false;
		}

		if (Point1.LocatorIndex < Point2.LocatorIndex)
		{
			return true;
		}
		else if (Point1.LocatorIndex > Point2.LocatorIndex)
		{
			return false;
		}

		return Point1.InstanceIndex < Point2.InstanceIndex;
	});
}

void GfMenuLocation::ClearLocators(GfMenuLocationType InType)
{
	GfMenuLocationGroup& Group = This->Groups[InType];

	for (GfFieldLocator* Locator : Group.Locators)
	{
		mm::SafeDelete(GfMem_Program, Locator);
	}

	Group.Locators.Clear();
	Group.SortedPoints.Clear();
}

void GfMenuLocation::RefreshLocators(GfMenuLocationType InType)
{
	ClearLocators(InType);

	switch (InType)
	{
		case GfMenuLocationType_Scenario:
		case GfMenuLocationType_Objective:
			RefreshObjectiveLocators(InType);
			break;
		case GfMenuLocationType_Quest:
			RefreshQuestLocators(InType);
			break;
	}

	UpdatePoints(InType);
}

void GfMenuLocation::RefreshObjectiveLocators(GfMenuLocationType InType)
{
	GfMenuLocationGroup& Group = This->Groups[InType];
	GfQuestHandle ProgressQuestHandle;

	if (InType == GfMenuLocationType_Scenario)
	{
		ProgressQuestHandle = GfQuestManager::GetProgressCurrentQuest(GfQuestCategory_Scenario);
	}
	else if (InType == GfMenuLocationType_Objective)
	{
		ProgressQuestHandle = GfQuestManager::GetProgressCurrentQuest(GfQuestCategory_Side);

		if (not ProgressQuestHandle)
		{
			ProgressQuestHandle = GfQuestManager::GetProgressCurrentQuest(GfQuestCategory_Blade);
		}
	}

	if (not ProgressQuestHandle or not GfQuestUtil::IsOrder(ProgressQuestHandle))
	{
		return;
	}

	mm::InlineVector<GfQuestHandle, 16> LinkQuestHandles;

	GfQuestManager::GetLinkQuest(LinkQuestHandles, ProgressQuestHandle);

	for (GfQuestHandle QuestHandle : LinkQuestHandles)
	{
		if (not GfQuestUtil::IsComplete(QuestHandle))
		{
			for (uint32 i = 0; i < GF_QUEST_TASK_MAX; ++i)
			{
				GfQuestTaskInfo TaskInfo = GfQuestTaskUtil::GetInfo(QuestHandle, i);

				if (TaskInfo.TaskType != GfQuestTaskType_None and not GfQuestTaskUtil::IsCompleteFlag(TaskInfo) and GfQuestTaskUtil::IsEnableCondition(TaskInfo))
				{
					if (GfFieldLocator* Locator = CreateLocatorFromQuest(QuestHandle, TaskInfo.TaskType, TaskInfo.TaskId))
					{
						Group.Locators.Add(Locator);
					}
				}
			}
		}
	}
}

void GfMenuLocation::RefreshQuestLocators(GfMenuLocationType InType)
{
	GfMenuLocationGroup& Group = This->Groups[InType];
	uint32 MapId = GfGameManager::GetMapId();
	uint32 GmkSetCount = gmk::Manager::Get().GetSetCount();

	gmk::Manager::Get().TraverseObj<gmk::ObjPrecious>([&Group](gmk::ObjPrecious* IterPreciousObj)
	{
		if (GfQuestHandle QuestHandle = IterPreciousObj->GetQuestHandle())
		{
			if (GfQuestUtil::IsParent(QuestHandle) and not GfQuestUtil::IsScenario(QuestHandle) and GfQuestUtil::IsNotOrder(QuestHandle))
			{
				Group.Locators.Add(GfFieldLocatorPreciousNotOrder::Create(IterPreciousObj));
			}
		}

		return false;
	});

	for (uint32 i = 0; i < GmkSetCount; ++i)
	{
		gmk::Set* GmkSet = gmk::Manager::Get().GetSet(i);
		uint32 NpcGroupCount = GmkSet->GetNpcManager().GetGroupCount();

		for (uint32 j = 0; j < NpcGroupCount; ++j)
		{
			gmk::NpcGroup& NpcGroup = GmkSet->GetNpcManager().GetGroup(j);

			if (GfQuestHandle QuestHandle = NpcGroup.GetQuestHandle())
			{
				if (GfQuestUtil::IsParent(QuestHandle) and not GfQuestUtil::IsScenario(QuestHandle) and GfQuestUtil::IsNotOrder(QuestHandle))
				{
					if (GfQuestTarget::GetIconTypeTalk(NpcGroup.GetNpcId(), MapId, GfQuestUtil::GetProgressQuest(QuestHandle), true) == GfQuestIconType_None)
					{
						Group.Locators.Add(GfFieldLocatorTalkNpc::Create(MapId, NpcGroup.GetNpcId()));
					}
				}
			}
		}
	}

	gmk::Manager::Get().TraverseObj<gmk::ObjEvent>([&Group](gmk::ObjEvent* IterEventObj)
	{
		if (IterEventObj->IsPopCondMatched() and IterEventObj->GetIconId() == FLD_wildcardData_valueU2(GfFieldWildcardId_QuestIconId))
		{
			Group.Locators.Add(GfFieldLocatorEventNotOrder::Create(IterEventObj));
		}

		return false;
	});
}

GfFieldLocator* GfMenuLocation::CreateLocatorFromQuest(GfQuestHandle InQuestHandle, GfQuestTaskType InTaskType, uint32 InTaskId)
{
	switch (InTaskType)
	{
		case GfQuestTaskType_Battle:
		{
			uint32 EnemyId = FLD_QuestBattle_EnemyID(InTaskId);
			uint32 GroupId = FLD_QuestBattle_EnemyGroupID(InTaskId);
			uint32 GenusId = FLD_QuestBattle_EnemySpeciesID(InTaskId);

			if (EnemyId)
			{
				return GfFieldLocatorEnemy::Create(InQuestHandle, EnemyId);
			}
			else if (GroupId)
			{
				return GfFieldLocatorEnemyGroup::Create(InQuestHandle, GroupId);
			}
			else if (GenusId)
			{
				return GfFieldLocatorEnemySpecies::Create(InQuestHandle, GenusId);
			}

			break;
		}
		case GfQuestTaskType_ItemSet:
		{
			uint32 MapId = FLD_RequestItemSet_MapID(InTaskId);
			uint32 NpcId = FLD_RequestItemSet_NpcID(InTaskId);

			if (MapId and NpcId)
			{
				return GfFieldLocatorTalkNpc::Create(InQuestHandle, MapId, NpcId);
			}

			break;
		}
		case GfQuestTaskType_Collect:
		{
			uint32 MapId = FLD_QuestCollect_MapID(InTaskId);
			uint32 TreasureBoxId = FLD_QuestCollect_TresureID(InTaskId);
			uint32 EnemyId = FLD_QuestCollect_EnemyID(InTaskId);
			uint32 NpcId = FLD_QuestCollect_NpcID(InTaskId);
			uint32 ItemId = FLD_QuestCollect_ItemID(InTaskId);

			if (TreasureBoxId)
			{
				return GfFieldLocatorTreasureBox::Create(InQuestHandle, TreasureBoxId);
			}
			else if (EnemyId)
			{
				return GfFieldLocatorEnemy::Create(InQuestHandle, EnemyId);
			}
			else if (MapId and NpcId)
			{
				return GfFieldLocatorTalkNpc::Create(InQuestHandle, MapId, NpcId);
			}
			else if (ItemId and GfItemUtil::IsPrecious(ItemId))
			{
				return GfFieldLocatorPrecious::Create(InQuestHandle, ItemId);
			}

			break;
		}
		case GfQuestTaskType_Reach:
		{
			return GfFieldLocatorReach::Create(InQuestHandle, InTaskId);
		}
		case GfQuestTaskType_Talk:
		{
			uint32 MapId = FLD_QuestTalk_MapID(InTaskId);
			uint32 NpcId = FLD_QuestTalk_NpcID(InTaskId);
			uint32 DummyGroupId = FLD_QuestTalk_DummyGroup(InTaskId);

			if (DummyGroupId)
			{
				return GfFieldLocatorTalkDummyGroup::Create(InQuestHandle, MapId, NpcId, DummyGroupId);
			}
			else if (MapId and NpcId)
			{
				return GfFieldLocatorTalkNpc::Create(InQuestHandle, MapId, NpcId);
			}

			break;
		}
		case GfQuestTaskType_Gimmick:
		{
			if (InTaskId)
			{
				return GfFieldLocatorGimmick::Create(InQuestHandle, InTaskId);
			}

			break;
		}
		case GfQuestTaskType_Condition:
		{
			uint32 MapId = FLD_QuestCondition_MapID(InTaskId);
			uint32 NpcId = FLD_QuestCondition_NpcID(InTaskId);

			if (MapId and NpcId)
			{
				return GfFieldLocatorTalkNpc::Create(InQuestHandle, MapId, NpcId);
			}

			break;
		}
	}

	return nullptr;
}

uint32 GfMenuLocation::GetLocationCount(GfMenuLocationType InType)
{
	return This->Groups[InType].SortedPoints.GetSize();
}

bool GfMenuLocation::GetLocationData(GfMenuLocationData& OutData, GfMenuLocationType InType, uint32 InIndex, bool bInCurrentZoneOnly)
{
	GfMenuLocationGroup& Group = This->Groups[InType];

	if (InIndex >= Group.SortedPoints.GetSize())
	{
		return false;
	}

	const GfMenuLocationSortedPoint& SortedPoint = Group.SortedPoints[InIndex];
	GfFieldLocator* Locator = Group.Locators[SortedPoint.LocatorIndex];

	if (SortedPoint.InstanceIndex == UINT32_MAX)
	{
		if (bInCurrentZoneOnly)
		{
			return false;
		}

		OutData.Position = mm::Vec3::Zero;
	}
	else
	{
		if (SortedPoint.InstanceIndex >= Locator->GetPositionCount())
		{
			return false;
		}

		OutData.Position = Locator->GetPosition(SortedPoint.InstanceIndex);

		if (bInCurrentZoneOnly and not GfFieldGimmick::GetLocatorAtlas().IsInCurrentZone(OutData.Position))
		{
			return false;
		}
	}

	OutData.MapId = Locator->GetMapId();
	OutData.IconId = Locator->GetIconId();
	OutData.Distance = mm::Math::Trunc(SortedPoint.Distance);
	OutData.QuestHandle = Locator->GetQuestHandle();

	switch (OutData.IconId)
	{
		case GfIconId_Scenario:
			OutData.IconId = GfIconId_ScenarioMini;
			break;
		case GfIconId_Quest:
			OutData.IconId = GfIconId_QuestMini;
			break;
		case GfIconId_Objective:
			OutData.IconId = GfIconId_ObjectiveMini;
			break;
	}

	return true;
}

GfMenuLocation::GfMenuLocation()
{
	Groups[GfMenuLocationType_Scenario].Locators.Initialize(GfMem_Program, 4);
	Groups[GfMenuLocationType_Objective].Locators.Initialize(GfMem_Program, 4);
	Groups[GfMenuLocationType_Quest].Locators.Initialize(GfMem_Program, 16);
}

GfMenuLocation::~GfMenuLocation()
{
	Reset();
}
