#include "GfQuestTarget.h"

#include "GfBdat_FLD_QuestBattle.h"
#include "GfBdat_FLD_QuestCollect.h"
#include "GfBdat_FLD_QuestCondition.h"
#include "GfBdat_FLD_QuestGimmick.h"
#include "GfBdat_FLD_QuestReach.h"
#include "GfBdat_FLD_QuestTalk.h"
#include "GfDataObjAcc.h"
#include "GfDataQuest.h"
#include "GfGameManager.h"
#include "GfInfo.h"
#include "GfObjAcc.h"
#include "GfObjSetupNpc.h"
#include "GfObjUtil.h"
#include "GfQuestListAcc.h"
#include "GfQuestManager.h"
#include "GfQuestTaskUtil.h"
#include "GfQuestUtil.h"
#include "IGfEvent.h"

#include "bdat/Sheet.h"

#include "gmk/Obj.h"
#include "gmk/ObjCollection.h"
#include "gmk/ObjEnemy.h"
#include "gmk/ObjEnemyWave.h"
#include "gmk/Util.h"

enum GfQuestTargetLookupType : uint8
{
	GfQuestTargetLookupType_None,
	GfQuestTargetLookupType_Collect,
	GfQuestTargetLookupType_Reach,
	GfQuestTargetLookupType_Battle,
	GfQuestTargetLookupType_Talk,
	GfQuestTargetLookupType_Gimmick,
};

struct GfQuestTargetLookupInfo
{
	GfObjHandle ObjHandle;
	uint32 Id = 0;
	uint32 MapId = 0;
	GfQuestHandle QuestHandle;
	gmk::Type GmkType = gmk::Type_COUNT;
	GfQuestTargetLookupType Type = GfQuestTargetLookupType_None;
	GfQuestTargetCollectType CollectType = GfQuestTargetCollectType_None;
	GfQuestReachType ReachType = GfQuestReachType_None;
	bool bCurrentQuest = false;
};

static bool GetTaskInfos(mm::InlineVector<GfQuestTaskInfo, GF_QUEST_TASK_MAX>& OutTaskInfos, const GfQuestTargetLookupInfo& InLookupInfo)
{
	for (uint32 i = 0; i < GF_QUEST_TASK_MAX; ++i)
	{
		GfQuestTaskInfo TaskInfo = GfQuestTaskUtil::GetInfo(InLookupInfo.QuestHandle, i);

		if (TaskInfo.TaskType == GfQuestTaskType_None)
		{
			break;
		}

		if (TaskInfo.TaskType == GfQuestTaskType_Battle)
		{
			if (FLD_QuestBattle_TargetOff(TaskInfo.TaskId))
			{
				continue;
			}
		}

		if (GfQuestTaskUtil::IsEnableCondition(TaskInfo) and not GfQuestTaskUtil::IsCompleteFlag(TaskInfo))
		{
			switch (InLookupInfo.Type)
			{
				case GfQuestTargetLookupType_Collect:
				{
					if (TaskInfo.TaskType == GfQuestTaskType_Collect)
					{
						OutTaskInfos.Add(TaskInfo);
					}

					break;
				}
				case GfQuestTargetLookupType_Reach:
				{
					if (TaskInfo.TaskType == GfQuestTaskType_Reach)
					{
						OutTaskInfos.Add(TaskInfo);
					}

					break;
				}
				case GfQuestTargetLookupType_Battle:
				{
					if (mm::OneOf(TaskInfo.TaskType, GfQuestTaskType_Battle, GfQuestTaskType_Collect))
					{
						OutTaskInfos.Add(TaskInfo);
					}

					break;
				}
				case GfQuestTargetLookupType_Talk:
				{
					if (mm::OneOf(TaskInfo.TaskType, GfQuestTaskType_Collect, GfQuestTaskType_Talk, GfQuestTaskType_Condition))
					{
						OutTaskInfos.Add(TaskInfo);
					}

					break;
				}
				case GfQuestTargetLookupType_Gimmick:
				{
					if (mm::OneOf(TaskInfo.TaskType, GfQuestTaskType_Collect, GfQuestTaskType_Gimmick))
					{
						OutTaskInfos.Add(TaskInfo);
					}

					break;
				}
			}
		}
	}

	return not OutTaskInfos.IsEmpty();
}

static GfQuestIconType LookupIconTypeQuest(const GfQuestTargetLookupInfo& InLookupInfo)
{
	if (GfQuestUtil::IsScenario(InLookupInfo.QuestHandle))
	{
		return GfQuestIconType_Scenario;
	}

	if (not InLookupInfo.bCurrentQuest)
	{
		return GfQuestIconType_Objective;
	}

	if (mm::OneOf(InLookupInfo.QuestHandle, GfQuestManager::GetCurrentQuest(), GfQuestManager::GetProgressCurrentQuest()))
	{
		return GfQuestIconType_Objective;
	}

	GfQuestHandle LinkedQuestHandle = GfQuestUtil::MakeHandle(GfQuestListAcc::GetLinkedQuestId(InLookupInfo.QuestHandle));

	if (mm::OneOf(LinkedQuestHandle, GfQuestManager::GetCurrentQuest(), GfQuestManager::GetProgressCurrentQuest()))
	{
		return GfQuestIconType_Objective;
	}

	return GfQuestIconType_None;
}

static GfQuestIconType LookupIconTypeCollect(const GfQuestTaskInfo& InTaskInfo, const GfQuestTargetLookupInfo& InLookupInfo)
{
	if (uint32 TreasureId = FLD_QuestCollect_TresureID(InTaskInfo.TaskId))
	{
		if (InLookupInfo.CollectType == GfQuestTargetCollectType_Treasure and InLookupInfo.Id == TreasureId)
		{
			return LookupIconTypeQuest(InLookupInfo);
		}
	}
	else if (uint32 EnemyId = FLD_QuestCollect_EnemyID(InTaskInfo.TaskId))
	{
		if (InLookupInfo.CollectType == GfQuestTargetCollectType_Enemy and InLookupInfo.Id == EnemyId)
		{
			return LookupIconTypeQuest(InLookupInfo);
		}
	}
	else if (uint32 NpcId = FLD_QuestCollect_NpcID(InTaskInfo.TaskId))
	{
		if (InLookupInfo.MapId == FLD_QuestCollect_MapID(InTaskInfo.TaskId) and InLookupInfo.Id == NpcId)
		{
			return LookupIconTypeQuest(InLookupInfo);
		}
	}
	else if (uint32 ItemId = FLD_QuestCollect_ItemID(InTaskInfo.TaskId))
	{
		if (InLookupInfo.CollectType != GfQuestTargetCollectType_Enemy and InLookupInfo.Id == ItemId)
		{
			return LookupIconTypeQuest(InLookupInfo);
		}
	}

	return GfQuestIconType_None;
}

static GfQuestIconType LookupIconTypeGimmick(const GfQuestTaskInfo& InTaskInfo, const GfQuestTargetLookupInfo& InLookupInfo)
{
	if (InLookupInfo.MapId != FLD_QuestGimmick_MapID(InTaskInfo.TaskId))
	{
		return GfQuestIconType_None;
	}

	if (uint32 DoorId = FLD_QuestGimmick_DoorGimmickID(InTaskInfo.TaskId))
	{
		if (InLookupInfo.GmkType == gmk::Type_Door and DoorId == InLookupInfo.Id)
		{
			return LookupIconTypeQuest(InLookupInfo);
		}
	}
	else if (uint32 ElevatorId = FLD_QuestGimmick_ElevatorGimmickID(InTaskInfo.TaskId))
	{
		if (InLookupInfo.GmkType == gmk::Type_Elevator and ElevatorId == InLookupInfo.Id)
		{
			return LookupIconTypeQuest(InLookupInfo);
		}
	}
	else if (uint32 JumpId = FLD_QuestGimmick_JumpGimmickID(InTaskInfo.TaskId))
	{
		if (InLookupInfo.GmkType == gmk::Type_Jump and JumpId == InLookupInfo.Id)
		{
			return LookupIconTypeQuest(InLookupInfo);
		}
	}
	else if (uint32 WarpId = FLD_QuestGimmick_WarpGimmickID(InTaskInfo.TaskId))
	{
		if (InLookupInfo.GmkType == gmk::Type_Warp and WarpId == InLookupInfo.Id)
		{
			return LookupIconTypeQuest(InLookupInfo);
		}
	}
	else if (uint32 SalvageId = FLD_QuestGimmick_SalvagePointID(InTaskInfo.TaskId))
	{
		if (InLookupInfo.GmkType == gmk::Type_Salvage and SalvageId == InLookupInfo.Id)
		{
			return LookupIconTypeQuest(InLookupInfo);
		}
	}
	else if (uint32 TreasureBoxId = FLD_QuestGimmick_TboxPopID(InTaskInfo.TaskId))
	{
		if (InLookupInfo.GmkType == gmk::Type_TreasureBox and TreasureBoxId == InLookupInfo.Id)
		{
			return LookupIconTypeQuest(InLookupInfo);
		}
	}
	else if (uint32 MapGimmickId = FLD_QuestGimmick_MapGimmickID(InTaskInfo.TaskId))
	{
		if (InLookupInfo.GmkType == gmk::Type_MapGimmick and MapGimmickId == InLookupInfo.Id and not FLD_QuestGimmick_MapGmkIconOff(InTaskInfo.TaskId))
		{
			return LookupIconTypeQuest(InLookupInfo);
		}
	}
	else if (uint32 EnemyWaveId = FLD_QuestGimmick_EnemyWaveID(InTaskInfo.TaskId))
	{
		if (InLookupInfo.GmkType == gmk::Type_EnemyWave and EnemyWaveId == InLookupInfo.Id)
		{
			if (gmk::ObjEnemyWave* GmkEnemyWaveObj = gmk::Util::GetBoundGameObj(InLookupInfo.ObjHandle)->TryAs<gmk::ObjEnemyWave>())
			{
				uint32 GameObjCount = 0;

				for (uint32 i = 0; i < GmkEnemyWaveObj->GetEnemyCount(); ++i)
				{
					if (gmk::ObjEnemy* GmkEnemyObj = GmkEnemyWaveObj->GetEnemy(i))
					{
						GameObjCount += GmkEnemyObj->GetGameObjCount();
					}
				}

				if (GameObjCount == 0)
				{
					return LookupIconTypeQuest(InLookupInfo);
				}
			}
		}
	}

	return GfQuestIconType_None;
}

static GfQuestIconType LookupIconTypeBattle(const GfQuestTargetLookupInfo& InLookupInfo)
{
	mm::InlineVector<GfQuestTaskInfo, GF_QUEST_TASK_MAX> TaskInfos;

	GetTaskInfos(TaskInfos, InLookupInfo);

	for (const GfQuestTaskInfo& TaskInfo : TaskInfos)
	{
		switch (TaskInfo.TaskType)
		{
			case GfQuestTaskType_Battle:
			{
				uint32 EnemyId = FLD_QuestBattle_EnemyID(TaskInfo.TaskId);
				uint32 GroupId = FLD_QuestBattle_EnemyGroupID(TaskInfo.TaskId);
				uint32 GenusId = FLD_QuestBattle_EnemySpeciesID(TaskInfo.TaskId);

				if (GenusId)
				{
					if (InLookupInfo.ObjHandle)
					{
						GfDataObjAcc DataAcc(InLookupInfo.ObjHandle);

						if (DataAcc.GetHp() == 0)
						{
							break;
						}

						if (DataAcc.GetGenusId() != GenusId)
						{
							break;
						}

						if (GfQuestIconType IconType = LookupIconTypeQuest(InLookupInfo))
						{
							return IconType;
						}
					}
					else if (InLookupInfo.Id == GenusId)
					{
						if (GfQuestIconType IconType = LookupIconTypeQuest(InLookupInfo))
						{
							return IconType;
						}
					}
				}
				else if (GroupId)
				{
					if (InLookupInfo.ObjHandle)
					{
						GfDataObjAcc DataAcc(InLookupInfo.ObjHandle);

						if (DataAcc.GetHp() == 0)
						{
							break;
						}

						if (not GfQuestUtil::IsEnemyGroup(GroupId, DataAcc.GetId()))
						{
							break;
						}

						if (GfQuestIconType IconType = LookupIconTypeQuest(InLookupInfo))
						{
							return IconType;
						}
					}
					else if (InLookupInfo.Id == GroupId)
					{
						if (GfQuestIconType IconType = LookupIconTypeQuest(InLookupInfo))
						{
							return IconType;
						}
					}
				}
				else if (EnemyId)
				{
					if (InLookupInfo.ObjHandle)
					{
						GfDataObjAcc DataAcc(InLookupInfo.ObjHandle);

						if (DataAcc.GetHp() == 0)
						{
							break;
						}

						if (DataAcc.GetId() != EnemyId)
						{
							break;
						}

						if (GfQuestIconType IconType = LookupIconTypeQuest(InLookupInfo))
						{
							return IconType;
						}
					}
					else if (InLookupInfo.Id == EnemyId)
					{
						if (GfQuestIconType IconType = LookupIconTypeQuest(InLookupInfo))
						{
							return IconType;
						}
					}
				}

				break;
			}
			case GfQuestTaskType_Collect:
			{
				if (GfQuestIconType IconType = LookupIconTypeCollect(TaskInfo, InLookupInfo))
				{
					return IconType;
				}

				break;
			}
		}
	}

	return GfQuestIconType_None;
}

static GfQuestIconType LookupIconTypeTalk(const GfQuestTargetLookupInfo& InLookupInfo)
{
	mm::InlineVector<GfQuestTaskInfo, GF_QUEST_TASK_MAX> TaskInfos;

	GetTaskInfos(TaskInfos, InLookupInfo);

	for (const GfQuestTaskInfo& TaskInfo : TaskInfos)
	{
		switch (TaskInfo.TaskType)
		{
			case GfQuestTaskType_Collect:
			{
				if (GfQuestIconType IconType = LookupIconTypeCollect(TaskInfo, InLookupInfo))
				{
					return IconType;
				}

				break;
			}
			case GfQuestTaskType_Talk:
			{
				if (InLookupInfo.MapId == FLD_QuestTalk_MapID(TaskInfo.TaskId) and InLookupInfo.Id == FLD_QuestTalk_NpcID(TaskInfo.TaskId))
				{
					if (GfQuestUtil::IsNotOrder(InLookupInfo.QuestHandle))
					{
						if (GfQuestUtil::IsParent(InLookupInfo.QuestHandle))
						{
							return GfQuestIconType_Quest;
						}
					}
					else if (not GfQuestUtil::IsOrder(InLookupInfo.QuestHandle))
					{
						continue;
					}
				}
				else
				{
					uint32 DummyGroupId;
					uint32 DummyGroupIndex;

					if (not GfQuestUtil::GetDummyTalkGroup(DummyGroupId, DummyGroupIndex, InLookupInfo.MapId, InLookupInfo.Id, InLookupInfo.QuestHandle))
					{
						continue;
					}

					if (GfQuestUtil::IsDummyTalkGroupFlag(DummyGroupId, DummyGroupIndex) or not GfQuestUtil::IsOrder(InLookupInfo.QuestHandle))
					{
						continue;
					}
				}

				if (GfQuestIconType IconType = LookupIconTypeQuest(InLookupInfo))
				{
					return IconType;
				}

				break;
			}
			case GfQuestTaskType_Condition:
			{
				if (uint32 MapId = FLD_QuestCondition_MapID(TaskInfo.TaskId))
				{
					if (InLookupInfo.MapId != MapId)
					{
						continue;
					}
				}

				uint32 NpcId = FLD_QuestCondition_NpcID(TaskInfo.TaskId);

				if (not NpcId or InLookupInfo.Id != NpcId)
				{
					continue;
				}

				if (GfObjSetupNpc* ObjSetup = GfObjUtil::GetSetupNpc(InLookupInfo.ObjHandle))
				{
					if (GfObjUseIsEvent(ObjSetup->Use))
					{
						continue;
					}
				}

				if (GfQuestIconType IconType = LookupIconTypeQuest(InLookupInfo))
				{
					return IconType;
				}

				break;
			}
		}
	}

	return GfQuestIconType_None;
}

static GfQuestIconType LookupIconTypeReach(const GfQuestTargetLookupInfo& InLookupInfo)
{
	mm::InlineVector<GfQuestTaskInfo, GF_QUEST_TASK_MAX> TaskInfos;

	GetTaskInfos(TaskInfos, InLookupInfo);

	for (const GfQuestTaskInfo& TaskInfo : TaskInfos)
	{
		if (InLookupInfo.MapId == FLD_QuestReach_MapID(TaskInfo.TaskId)
			and InLookupInfo.ReachType == FLD_QuestReach_Category(TaskInfo.TaskId)
			and InLookupInfo.Id == FLD_QuestReach_PlaceID(TaskInfo.TaskId))
		{
			if (GfQuestIconType IconType = LookupIconTypeQuest(InLookupInfo))
			{
				return IconType;
			}
		}
	}

	return GfQuestIconType_None;
}

static GfQuestIconType LookupIconTypeGimmick(const GfQuestTargetLookupInfo& InLookupInfo)
{
	mm::InlineVector<GfQuestTaskInfo, GF_QUEST_TASK_MAX> TaskInfos;

	GetTaskInfos(TaskInfos, InLookupInfo);

	for (const GfQuestTaskInfo& TaskInfo : TaskInfos)
	{
		switch (TaskInfo.TaskType)
		{
			case GfQuestTaskType_Collect:
			{
				GfQuestTargetLookupInfo CollectLookupInfo;

				CollectLookupInfo.Type = GfQuestTargetLookupType_Collect;
				CollectLookupInfo.Id = InLookupInfo.Id;
				CollectLookupInfo.QuestHandle = InLookupInfo.QuestHandle;
				CollectLookupInfo.MapId = InLookupInfo.MapId;
				CollectLookupInfo.bCurrentQuest = InLookupInfo.bCurrentQuest;

				if (FLD_QuestCollect_TresureID(TaskInfo.TaskId))
				{
					CollectLookupInfo.CollectType = GfQuestTargetCollectType_Treasure;
				}
				else if (FLD_QuestCollect_EnemyID(TaskInfo.TaskId))
				{
					CollectLookupInfo.CollectType = GfQuestTargetCollectType_Enemy;
				}
				else
				{
					CollectLookupInfo.CollectType = GfQuestTargetCollectType_Collection;
				}

				if (GfQuestIconType IconType = LookupIconTypeCollect(TaskInfo, CollectLookupInfo))
				{
					return IconType;
				}

				break;
			}
			case GfQuestTaskType_Gimmick:
			{
				if (GfQuestIconType IconType = LookupIconTypeGimmick(TaskInfo, InLookupInfo))
				{
					return IconType;
				}

				break;
			}
		}
	}

	return GfQuestIconType_None;
}

static GfQuestIconType LookupIconType(GfObjHandle InObjHandle, GfQuestHandle InQuestHandle)
{
	GfObjAcc ObjAcc(InObjHandle);

	if (not ObjAcc)
	{
		return GfQuestIconType_None;
	}

	switch (ObjAcc.GetType())
	{
		case GfObjType_Enemy:
		{
			return GfQuestTarget::GetIconTypeBattle(0, InObjHandle, InQuestHandle, false);
		}
		case GfObjType_Npc:
		{
			return GfQuestTarget::GetIconTypeTalk(InObjHandle, 0, InQuestHandle, false);
		}
		case GfObjType_Gimmick:
		{
			return GfQuestTarget::GetIconTypeGimmick(InObjHandle, 0, InQuestHandle, false);
		}
		case GfObjType_FieldObj:
		{
			return GfQuestTarget::GetIconTypeFieldObj(InObjHandle, 0, InQuestHandle, false);
		}
	}

	return GfQuestIconType_None;
}

void GfQuestTarget::Update()
{
	for (GfQuestTargetEntry& Entry : This->Entries)
	{
		if (not Entry.bDestroy)
		{
			Entry.TimeoutElapsed += ml::TimeToFrame(GfInfo::GetFrameTime());

			if (Entry.TimeoutElapsed > 300.0f)
			{
				Entry.bDestroy = true;
			}
		}
	}

	for (auto Iter = This->Entries.Iter(); Iter; ++Iter)
	{
		const GfQuestTargetEntry& Entry = *Iter;

		if (Entry.bDestroy)
		{
			Iter.RemoveCurrent();

			break;
		}
	}
}

void GfQuestTarget::Event_MapJump(GfEventType InType, const GfMapJumpEventParams& InParams)
{
	if (InType == GfEventType_MapJumpBeforeCreate)
	{
		This->Entries.Clear();
	}
}

GfQuestIconType GfQuestTarget::GetIconType(GfObjHandle InObjHandle, GfQuestHandle InQuestHandle)
{
	if (InQuestHandle)
	{
		if (GfQuestUtil::IsDispUI(InQuestHandle) or GfQuestUtil::IsScenario(InQuestHandle))
		{
			if (not GfQuestUtil::IsParent(InQuestHandle))
			{
				InQuestHandle = GfQuestUtil::GetParent(InQuestHandle);
			}

			GfObjType ObjType = GfObjUtil::GetType(InObjHandle);

			if (ObjType == GfObjType_FieldObj)
			{
				if (GfQuestUtil::IsNotOrder(InQuestHandle) and not GfGameManager::IsEvent(false))
				{
					return GfQuestIconType_Quest;
				}
			}
			else if (ObjType == GfObjType_Npc)
			{
				if (GfQuestUtil::IsNotOrder(InQuestHandle))
				{
					return GfQuestIconType_Quest;
				}
				else if (GfQuestUtil::IsComplete(InQuestHandle))
				{
					return GetIconTypeTalk(InObjHandle, 0, GfQuestUtil::GetProgressQuest(InQuestHandle), false);
				}
			}
		}
	}
	else if (GfQuestTargetEntry* Entry = This->FindEntry(InObjHandle))
	{
		Entry->TimeoutElapsed = 0.0f;

		if (not Entry->QuestHandle)
		{
			Entry->QuestElapsed += ml::TimeToFrame(GfInfo::GetFrameTime());

			if (Entry->QuestElapsed > 30.0f)
			{
				Entry->QuestElapsed = 0.0f;
				Entry->QuestHandle = GfQuestManager::GetProgressCurrentQuest();
			}
			else
			{
				return GfQuestIconType_None;
			}
		}

		if (Entry->QuestHandle != GfQuestManager::GetProgressCurrentQuest()
			or GfQuestUtil::IsDispUI(Entry->QuestHandle)
			or GfQuestUtil::IsScenario(Entry->QuestHandle))
		{
			return LookupIconType(InObjHandle, Entry->QuestHandle);
		}
	}
	else
	{
		if (GfQuestHandle QuestHandle = GfQuestManager::GetProgressCurrentQuest())
		{
			if (GfQuestUtil::IsDispUI(QuestHandle) or GfQuestUtil::IsScenario(QuestHandle))
			{
				if (GfQuestIconType IconType = LookupIconType(InObjHandle, QuestHandle))
				{
					This->AddEntry(InObjHandle, QuestHandle);

					return IconType;
				}
			}
		}

		for (uint32 i = 0; i < GfQuestManager::GetOrderQuestCount(); ++i)
		{
			GfQuestHandle QuestHandle = GfQuestManager::GetOrderQuest(i);

			if (GfQuestIconType IconType = LookupIconType(InObjHandle, QuestHandle))
			{
				This->AddEntry(InObjHandle, QuestHandle);

				return IconType;
			}
		}

		This->AddEntry(InObjHandle, GfQuestHandle());
	}

	return GfQuestIconType_None;
}

GfQuestIconType GfQuestTarget::GetIconTypeBattle(uint32 InId, GfObjHandle InObjHandle, GfQuestHandle InQuestHandle, bool bInCurrentQuest)
{
	GfQuestTargetLookupInfo LookupInfo;

	LookupInfo.Type = GfQuestTargetLookupType_Battle;
	LookupInfo.ObjHandle = InObjHandle;
	LookupInfo.Id = InId;
	LookupInfo.QuestHandle = InQuestHandle;
	LookupInfo.bCurrentQuest = bInCurrentQuest;

	return LookupIconTypeBattle(LookupInfo);
}

GfQuestIconType GfQuestTarget::GetIconTypeTalk(GfObjHandle InObjHandle, uint32 InMapId, GfQuestHandle InQuestHandle, bool bInCurrentQuest)
{
	GfQuestTargetLookupInfo LookupInfo;

	LookupInfo.Type = GfQuestTargetLookupType_Talk;
	LookupInfo.ObjHandle = InObjHandle;
	LookupInfo.Id = GfDataObjAcc(InObjHandle).GetId();
	LookupInfo.QuestHandle = InQuestHandle;

	if (InMapId)
	{
		LookupInfo.MapId = InMapId;
	}
	else
	{
		LookupInfo.MapId = GfGameManager::GetMapId();
	}

	LookupInfo.bCurrentQuest = bInCurrentQuest;

	return LookupIconTypeTalk(LookupInfo);
}

GfQuestIconType GfQuestTarget::GetIconTypeTalk(uint32 InObjId, uint32 InMapId, GfQuestHandle InQuestHandle, bool bInCurrentQuest)
{
	GfQuestTargetLookupInfo LookupInfo;

	LookupInfo.Type = GfQuestTargetLookupType_Talk;
	LookupInfo.Id = InObjId;
	LookupInfo.QuestHandle = InQuestHandle;

	if (InMapId)
	{
		LookupInfo.MapId = InMapId;
	}
	else
	{
		LookupInfo.MapId = GfGameManager::GetMapId();
	}

	LookupInfo.bCurrentQuest = bInCurrentQuest;

	return LookupIconTypeTalk(LookupInfo);
}

GfQuestIconType GfQuestTarget::GetIconTypeReach(GfQuestReachType InType, uint32 InPlaceId, uint32 InMapId, GfQuestHandle InQuestHandle, bool bInCurrentQuest)
{
	GfQuestTargetLookupInfo LookupInfo;

	LookupInfo.Type = GfQuestTargetLookupType_Reach;
	LookupInfo.Id = InPlaceId;
	LookupInfo.QuestHandle = InQuestHandle;

	if (InMapId)
	{
		LookupInfo.MapId = InMapId;
	}
	else
	{
		LookupInfo.MapId = GfGameManager::GetMapId();
	}

	LookupInfo.ReachType = InType;
	LookupInfo.bCurrentQuest = bInCurrentQuest;

	return LookupIconTypeReach(LookupInfo);
}

GfQuestIconType GfQuestTarget::GetIconTypeCollect(GfQuestTargetCollectType InCollectType, uint32 InId, GfQuestHandle InQuestHandle, uint32 InMapId, bool bInCurrentQuest)
{
	GfQuestTargetLookupInfo LookupInfo;

	LookupInfo.Type = GfQuestTargetLookupType_Collect;
	LookupInfo.CollectType = InCollectType;
	LookupInfo.Id = InId;
	LookupInfo.QuestHandle = InQuestHandle;

	if (InMapId)
	{
		LookupInfo.MapId = InMapId;
	}
	else
	{
		LookupInfo.MapId = GfGameManager::GetMapId();
	}

	LookupInfo.bCurrentQuest = bInCurrentQuest;

	mm::InlineVector<GfQuestTaskInfo, GF_QUEST_TASK_MAX> TaskInfos;

	GetTaskInfos(TaskInfos, LookupInfo);

	for (const GfQuestTaskInfo& TaskInfo : TaskInfos)
	{
		if (GfQuestIconType IconType = LookupIconTypeCollect(TaskInfo, LookupInfo))
		{
			return IconType;
		}
	}

	return GfQuestIconType_None;
}

GfQuestIconType GfQuestTarget::GetIconTypeGimmick(GfObjHandle InObjHandle, uint32 InMapId, GfQuestHandle InQuestHandle, bool bInCurrentQuest)
{
	GfQuestTargetLookupInfo LookupInfo;

	gmk::Obj* GmkObj = gmk::Util::GetBoundGameObj(InObjHandle);

	if (not GmkObj)
	{
		return GfQuestIconType_None;
	}

	LookupInfo.Type = GfQuestTargetLookupType_Gimmick;
	LookupInfo.ObjHandle = InObjHandle;
	LookupInfo.Id = GmkObj->GetId();
	LookupInfo.QuestHandle = InQuestHandle;
	LookupInfo.GmkType = GmkObj->GetType();

	if (InMapId)
	{
		LookupInfo.MapId = InMapId;
	}
	else
	{
		LookupInfo.MapId = GfGameManager::GetMapId();
	}

	LookupInfo.bCurrentQuest = bInCurrentQuest;

	return LookupIconTypeGimmick(LookupInfo);
}

GfQuestIconType GfQuestTarget::GetIconTypeFieldObj(GfObjHandle InObjHandle, uint32 InMapId, GfQuestHandle InQuestHandle, bool bInCurrentQuest)
{
	GfQuestTargetLookupInfo LookupInfo;

	gmk::Obj* GmkObj = gmk::Util::GetBoundGameObj(InObjHandle);

	if (not GmkObj)
	{
		return GfQuestIconType_None;
	}

	LookupInfo.Type = GfQuestTargetLookupType_Collect;
	LookupInfo.ObjHandle = InObjHandle;
	LookupInfo.Id = GmkObj->GetId();
	LookupInfo.QuestHandle = InQuestHandle;
	LookupInfo.bCurrentQuest = bInCurrentQuest;

	mm::InlineVector<GfQuestTaskInfo, GF_QUEST_TASK_MAX> TaskInfos;

	GetTaskInfos(TaskInfos, LookupInfo);

	for (const GfQuestTaskInfo& TaskInfo : TaskInfos)
	{
		if (GfQuestIconType IconType = LookupIconTypeCollect(TaskInfo, LookupInfo))
		{
			return IconType;
		}
	}

	return GfQuestIconType_None;
}

GfQuestTarget::GfQuestTarget()
{
	GfQuestManager::AddEventListener(this);
}

GfQuestTarget::~GfQuestTarget()
{
	GfQuestManager::RemoveEventListener(this);
}

void GfQuestTarget::IGfQuestEvent_OrderQuest(GfQuestHandle InQuestHandle)
{
	GfQuestHandle NextQuestHandle = GfDataQuest::GetNextQuestA(InQuestHandle);

	DestroyTargetQuest(NextQuestHandle);
}

void GfQuestTarget::IGfQuestEvent_CompleteChildQuest(GfQuestHandle InQuestHandle)
{
	DestroyTargetQuest(InQuestHandle);

	GfQuestHandle CurrentQuestHandle = GfQuestManager::GetProgressCurrentQuest();

	if (CurrentQuestHandle != InQuestHandle)
	{
		DestroyTargetQuest(CurrentQuestHandle);
	}
}

void GfQuestTarget::IGfQuestEvent_ChangeCurrentQuest(GfQuestHandle InPrevQuestHandle, GfQuestHandle InNewQuestHandle)
{
	DestroyTargetQuest(InPrevQuestHandle);
	DestroyTargetQuest(InNewQuestHandle);

	GfQuestHandle CurrentQuestHandle = GfQuestManager::GetProgressCurrentQuest();

	if (InPrevQuestHandle != CurrentQuestHandle and InNewQuestHandle != CurrentQuestHandle)
	{
		DestroyTargetQuest(CurrentQuestHandle);
	}
}

void GfQuestTarget::IGfQuestEvent_ChangeQuestState(GfQuestHandle InQuestHandle, GfQuestState InPrevState, GfQuestState InNextState)
{
	DestroyTargetQuest(InQuestHandle);
}

void GfQuestTarget::IGfQuestEvent_ChangeTaskState(const GfQuestTaskInfo& InTaskInfo)
{
	DestroyTargetQuest(InTaskInfo.QuestHandle);
}

void GfQuestTarget::IGfQuestEvent_ChangeTaskCondition(const GfQuestTaskInfo& InTaskInfo)
{
	DestroyTargetQuest(InTaskInfo.QuestHandle);
}

void GfQuestTarget::AddEntry(GfObjHandle InObjHandle, GfQuestHandle InQuestHandle)
{
	if (Entries.IsFull())
	{
		return;
	}

	GfQuestTargetEntry& Entry = Entries.Add();

	Entry.ObjHandle = InObjHandle;
	Entry.QuestHandle = InQuestHandle;
}

GfQuestTargetEntry* GfQuestTarget::FindEntry(GfObjHandle InObjHandle)
{
	for (GfQuestTargetEntry& Entry : This->Entries)
	{
		if (Entry.ObjHandle == InObjHandle)
		{
			return &Entry;
		}
	}

	return nullptr;
}

void GfQuestTarget::DestroyTargetQuest(GfQuestHandle InQuestHandle)
{
	for (GfQuestTargetEntry& Entry : This->Entries)
	{
		if (Entry.QuestHandle == InQuestHandle)
		{
			Entry.bDestroy = true;
		}
	}
}
