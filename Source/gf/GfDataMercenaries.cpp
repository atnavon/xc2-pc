#include "GfDataMercenaries.h"

#include "GfBdat_FLD_ConditionList.h"
#include "GfBdat_FLD_ConditionPT.h"
#include "GfBdat_FLD_FieldSkillList.h"
#include "GfBdat_FLD_MercenariesConfig.h"
#include "GfBdat_FLD_MercenariesMission.h"
#include "GfBdat_FLD_QuestHints.h"
#include "GfBdat_FLD_RequestBlade.h"
#include "GfBdat_FLD_wildcardData.h"
#include "GfBdat_MSG_fld_fieldskilltxt.h"
#include "GfDataBlade.h"
#include "GfDataFlags.h"
#include "GfDataManager.h"
#include "GfDataMap.h"
#include "GfDataObjAcc.h"
#include "GfDataQuest.h"
#include "GfFlags.h"
#include "GfGameCondition.h"
#include "GfMercenariesCommon.h"
#include "GfQuestListAcc.h"
#include "GfSaveData.h"

#include "bdat/Sheet.h"

#include "mm/InlineVector.h"

GfMercenaryTeamData* GfDataMercenaries::GetTeamData(uint32 InTeamId)
{
	if (not InTeamId)
	{
		return nullptr;
	}

	GfGameData& GameData = GfDataManager::GetGameData();

	for (uint32 i = 0; i < GameData.MercTeamCount; ++i)
	{
		if (GameData.MercTeams[i].TeamId == InTeamId)
		{
			return &GameData.MercTeams[i];
		}
	}

	return nullptr;
}

GfMercenaryTeamData* GfDataMercenaries::GetTeamDataByIndex(uint32 InIndex)
{
	GfGameData& GameData = GfDataManager::GetGameData();

	if (InIndex < GameData.MercTeamCount)
	{
		return &GameData.MercTeams[InIndex];
	}

	return nullptr;
}

uint32 GfDataMercenaries::GetTeamIdByIndex(uint32 InIndex)
{
	const GfGameData& GameData = GfDataManager::GetGameData();

	if (InIndex < GameData.MercTeamCount)
	{
		return GameData.MercTeams[InIndex].TeamId;
	}

	return 0;
}

uint32 GfDataMercenaries::GetTeamIdByBlade(uint32 InBladeId)
{
	const GfGameData& GameData = GfDataManager::GetGameData();

	for (uint32 i = 0; i < GameData.MercTeamCount; ++i)
	{
		if (mm::Algo::Any(GameData.MercTeams[i].BladeIds, InBladeId))
		{
			return GameData.MercTeams[i].TeamId;
		}
	}

	return 0;
}

uint32 GfDataMercenaries::GetMissionIdByBlade(uint32 InBladeId)
{
	const GfGameData& GameData = GfDataManager::GetGameData();

	for (uint32 i = 0; i < GameData.MercTeamCount; ++i)
	{
		if (mm::Algo::Any(GameData.MercTeams[i].BladeIds, InBladeId))
		{
			return GameData.MercTeams[i].MissionId;
		}
	}

	return 0;
}

uint32 GfDataMercenaries::GetTeamIdByMissionId(uint32 InMissionId)
{
	if (not InMissionId)
	{
		return 0;
	}

	const GfGameData& GameData = GfDataManager::GetGameData();

	for (uint32 i = 0; i < GameData.MercTeamCount; ++i)
	{
		if (GameData.MercTeams[i].MissionId == InMissionId)
		{
			return GameData.MercTeams[i].TeamId;
		}
	}

	return 0;
}

uint32 GfDataMercenaries::GetTeamLeader(uint32 InTeamId)
{
	const GfMercenaryTeamData* TeamData = GetTeamData(InTeamId);

	if (not TeamData)
	{
		return 0;
	}

	return TeamData->BladeIds[0];
}

uint32 GfDataMercenaries::GetReserveMax()
{
	return (GetLevel() + 3) * 24;
}

uint32 GfDataMercenaries::GetTeamMax()
{
	uint32 Level = GetLevel();

	if (Level >= 4)
	{
		return 3;
	}
	else if (Level >= 2)
	{
		return 2;
	}
	else
	{
		return 1;
	}
}

uint32 GfDataMercenaries::GetLevel()
{
	return GfDataFlags::Get(GfFlag4_MercenariesLevel);
}

void GfDataMercenaries::SetLevel(uint32 InLevel)
{
	GfDataFlags::Set(GfFlag4_MercenariesLevel, InLevel);
}

void GfDataMercenaries::SetPoint(uint32 InPoint)
{
	GfDataFlags::Set(GfFlag16_MercenariesPoint, mm::Math::Min(InPoint, GF_MERC_POINT_MAX));
}

uint32 GfDataMercenaries::GetPoint()
{
	return GfDataFlags::Get(GfFlag16_MercenariesPoint);
}

uint32 GfDataMercenaries::GetPointMax()
{
	uint32 Level = GetLevel();

	switch (Level)
	{
		case 1:
			return FLD_wildcardData_valueU2(GfFieldWildcardId_MercenariesLevel1PointMax);
		case 2:
			return FLD_wildcardData_valueU2(GfFieldWildcardId_MercenariesLevel2PointMax);
		case 3:
			return FLD_wildcardData_valueU2(GfFieldWildcardId_MercenariesLevel3PointMax);
		case 4:
			return FLD_wildcardData_valueU2(GfFieldWildcardId_MercenariesLevel4PointMax);
	}

	return 0;
}

bool GfDataMercenaries::IsValidTeamId(uint32 InTeamId)
{
	return GetTeamData(InTeamId) != nullptr;
}

uint32 GfDataMercenaries::GetTeamCount()
{
	return GfDataManager::GetGameData().MercTeamCount;
}

uint32 GfDataMercenaries::GetTeamPower(uint32 InTeamId)
{
	const GfMercenaryTeamData* TeamData = GetTeamData(InTeamId);

	if (not TeamData)
	{
		return 0;
	}

	uint32 Power = 0;

	for (uint32 BladeId : TeamData->BladeIds)
	{
		if (BladeId)
		{
			Power += GfDataBlade::GetPower(BladeId);
		}
	}

	return Power;
}

uint32 GfDataMercenaries::GetTeamMaleCount(uint32 InTeamId)
{
	const GfMercenaryTeamData* TeamData = GetTeamData(InTeamId);

	if (not TeamData)
	{
		return 0;
	}

	uint32 Count = 0;

	for (uint32 BladeId : TeamData->BladeIds)
	{
		if (GfDataBlade::IsMale(BladeId))
		{
			Count++;
		}
	}

	return Count;
}

uint32 GfDataMercenaries::GetTeamFemaleCount(uint32 InTeamId)
{
	const GfMercenaryTeamData* TeamData = GetTeamData(InTeamId);

	if (not TeamData)
	{
		return 0;
	}

	uint32 Count = 0;

	for (uint32 BladeId : TeamData->BladeIds)
	{
		if (GfDataBlade::IsFemale(BladeId))
		{
			Count++;
		}
	}

	return Count;
}

uint32 GfDataMercenaries::GetTeamAnimalCount(uint32 InTeamId)
{
	const GfMercenaryTeamData* TeamData = GetTeamData(InTeamId);

	if (not TeamData)
	{
		return 0;
	}

	uint32 Count = 0;

	for (uint32 BladeId : TeamData->BladeIds)
	{
		if (GfDataBlade::IsAnimal(BladeId))
		{
			Count++;
		}
	}

	return Count;
}

uint32 GfDataMercenaries::GetTeamMission(uint32 InTeamId)
{
	const GfMercenaryTeamData* TeamData = GetTeamData(InTeamId);

	if (not TeamData)
	{
		return 0;
	}

	return TeamData->MissionId;
}

GfElapsedTime GfDataMercenaries::GetTeamMissionTime(uint32 InTeamId)
{
	const GfMercenaryTeamData* TeamData = GetTeamData(InTeamId);

	if (not TeamData)
	{
		return GfElapsedTime();
	}

	return TeamData->MissionElapsed;
}

uint32 GfDataMercenaries::GetTeamMissionTime(uint32 InTeamId, uint32 InMissionId)
{
	uint32 MissionTime = GetMissionTime(InMissionId);

	if (MissionTime == 0)
	{
		return 0;
	}

	const GfMercenaryTeamData* TeamData = GetTeamData(InTeamId);

	if (not TeamData)
	{
		return MissionTime;
	}

	float TotalSkillLevel = 0.0f;

	for (uint32 i = 0; i < GF_BLADE_FIELD_SKILL_MAX; ++i)
	{
		uint32 FieldSkillId = GetMissionFieldSkill(InMissionId, i);

		if (not FieldSkillId)
		{
			continue;
		}

		for (uint32 BladeId : TeamData->BladeIds)
		{
			if (not BladeId)
			{
				continue;
			}

			GfDataObjAcc DataAcc(GfObjType_Blade, BladeId);
			float SkillLevel = 0.0f;

			for (uint32 j = 0; j < GF_BLADE_FIELD_SKILL_MAX; ++j)
			{
				if (DataAcc.GetBladeFieldSkillId(j) == FieldSkillId)
				{
					SkillLevel += DataAcc.GetBladeFieldSkillLevel(j);
				}
			}

			TotalSkillLevel += SkillLevel;
		}
	}

	float AdjustedTime = (MissionTime * ((TotalSkillLevel * -6.0f) + 100.0f)) * 0.01f;
	float MinTime = MissionTime * ((FLD_MercenariesConfig_Value(GfMercenariesConfigId_MissionTimeMinRate) / 100.0f) + 0.001f);

	return mm::Math::Trunc(mm::Math::Max(mm::Math::Max(AdjustedTime, MinTime), 1.0f));
}

bool GfDataMercenaries::IsTeamStateEmpty(uint32 InTeamId)
{
	return not GetTeamMission(InTeamId);
}

bool GfDataMercenaries::IsTeamStateReward(uint32 InTeamId)
{
	uint32 MissionId = GetTeamMission(InTeamId);

	if (not MissionId)
	{
		return false;
	}

	return GetMissionState(MissionId) == GfMercenariesMissionState_Reward;
}

GfMercenariesMissionState GfDataMercenaries::GetMissionState(uint32 InMissionId)
{
	if (not InMissionId)
	{
		return GfMercenariesMissionState_None;
	}

	return (GfMercenariesMissionState)GfDataFlags::Get(GfFlag4_MercenariesMissionState, InMissionId);
}

void GfDataMercenaries::SetMissionState(uint32 InMissionId, GfMercenariesMissionState InState)
{
	GfDataFlags::Set(GfFlag4_MercenariesMissionState, InMissionId, InState);

	uint32 QuestState = GfDataFlags::Get(GfFlag2_MercenariesQuestState, InMissionId);

	if (QuestState < GfQuestState_CompleteA)
	{
		uint32 NewQuestState = 0;

		if (mm::OneOf(InState, GfMercenariesMissionState_Active, GfMercenariesMissionState_Reward))
		{
			NewQuestState = GfQuestState_Order;
		}
		else if (InState == GfMercenariesMissionState_Complete)
		{
			NewQuestState = GfQuestState_CompleteA;
		}

		if (QuestState != NewQuestState)
		{
			GfDataFlags::Set(GfFlag2_MercenariesQuestState, InMissionId, NewQuestState);
			GfDataFlags::Set(GfFlag2_MercenariesQuestChildState, InMissionId, NewQuestState);
		}
	}
}

bool GfDataMercenaries::IsMissionComplete(uint32 InMissionId)
{
	if (not InMissionId)
	{
		return false;
	}

	return GetMissionState(InMissionId) == GfMercenariesMissionState_Complete;
}

bool GfDataMercenaries::IsMissionCompleteFlag(uint32 InMissionId)
{
	return GfDataFlags::Get(GfFlag1_MercenariesMissionComplete_Start, InMissionId) != 0;
}

bool GfDataMercenaries::IsNewMission(uint32 InMissionId)
{
	return GfDataFlags::Get(GfFlag1_MercenariesMissionSeen_Start, InMissionId) == 0;
}

uint32 GfDataMercenaries::GetMissionCategory(uint32 InMissionId)
{
	return FLD_MercenariesMission_Category(InMissionId);
}

bool GfDataMercenaries::IsOrderOnlyOne(uint32 InMissionId)
{
	return FLD_MercenariesMission_Repeatable(InMissionId) == 0;
}

bool GfDataMercenaries::IsEnableOrder(uint32 InMissionId)
{
	if (not InMissionId)
	{
		return true;
	}

	GfMercenariesMissionState State = GetMissionState(InMissionId);

	if (State == GfMercenariesMissionState_None)
	{
		return true;
	}

	return State == GfMercenariesMissionState_Complete and not IsOrderOnlyOne(InMissionId);
}

uint32 GfDataMercenaries::GetMissionTime(uint32 InMissionId)
{
	return FLD_MercenariesMission_RequestPerformance(InMissionId);
}

GfQuestHandle GfDataMercenaries::GetMissionQuestHandle(uint32 InMissionId)
{
	GfQuestHandle QuestHandle;

	QuestHandle.Id = FLD_MercenariesMission_QuestID(InMissionId);

	return QuestHandle;
}

uint32 GfDataMercenaries::GetMissionIdByQuest(GfQuestHandle InQuestHandle)
{
	for (uint32 IterMissionId : FLD_MercenariesMission)
	{
		if (GetMissionQuestHandle(IterMissionId) == InQuestHandle)
		{
			return IterMissionId;
		}
	}

	return 0;
}

GfQuestTaskType GfDataMercenaries::GetMissionTaskType(uint32 InMissionId)
{
	uint32 PurposeId = GetMissionPurposeId(InMissionId);

	if (not PurposeId)
	{
		return GfQuestTaskType_None;
	}

	for (uint32 i = 0; i < GF_QUEST_TASK_MAX; ++i)
	{
		GfQuestTaskType TaskType = GfQuestListAcc::GetTaskType(PurposeId, i);

		if (TaskType != GfQuestTaskType_Mercenaries)
		{
			return TaskType;
		}
	}

	return GfQuestTaskType_None;
}

uint32 GfDataMercenaries::GetMissionPurposeId(uint32 InMissionId)
{
	GfQuestHandle QuestHandle = GetMissionQuestHandle(InMissionId);

	if (not QuestHandle)
	{
		return 0;
	}

	GfQuestHandle NextQuestHandle = GfDataQuest::GetNextQuestA(QuestHandle);

	if (not NextQuestHandle)
	{
		return 0;
	}

	return GfQuestListAcc::GetPurposeId(NextQuestHandle);
}

uint32 GfDataMercenaries::GetMissionMapId(uint32 InMissionId)
{
	if (not InMissionId)
	{
		return 0;
	}

	GfQuestHandle QuestHandle = GetMissionQuestHandle(InMissionId);

	if (not QuestHandle)
	{
		return 0;
	}

	uint32 HintsId = GfQuestListAcc::GetHintsId(QuestHandle);

	if (not HintsId)
	{
		return 0;
	}

	uint32 MapId = FLD_QuestHints_ZoneID(HintsId);

	if (MapId == GfMapId_Arcadia and GfDataMap::IsArcadiaDestroy())
	{
		return GfMapId_Liberalitas;
	}

	return MapId;
}

uint32 GfDataMercenaries::GetMissionZoneId(uint32 InMissionId)
{
	uint32 MapId = GetMissionMapId(InMissionId);

	if (not MapId)
	{
		return 0;
	}

	return GfDataMap::GetZoneId(MapId);
}

bool GfDataMercenaries::GetZoneMission(mm::InlineVector<uint16, 500>& OutMissionIds, uint32 InZoneId)
{
	if (not InZoneId)
	{
		return false;
	}

	for (uint32 IterMissionId : FLD_MercenariesMission)
	{
		if (GetMissionState(IterMissionId) != GfMercenariesMissionState_None and GetMissionZoneId(IterMissionId) == InZoneId)
		{
			OutMissionIds.Add(IterMissionId);
		}
	}

	return not OutMissionIds.IsEmpty();
}

bool GfDataMercenaries::IsMissionOrderTeam(uint32 InMissionId)
{
	if (not InMissionId)
	{
		return false;
	}

	uint32 TeamId = GetTeamIdByMissionId(InMissionId);

	return TeamId != 0;
}

bool GfDataMercenaries::IsMissionOrderParty(uint32 InMissionId)
{
	if (not InMissionId)
	{
		return false;
	}

	if (IsMissionOrderTeam(InMissionId))
	{
		return false;
	}

	return mm::OneOf(GetMissionState(InMissionId), GfMercenariesMissionState_Active, GfMercenariesMissionState_Reward);
}

ui::Str GfDataMercenaries::GetMissionZoneName(uint32 InMissionId)
{
	uint32 MapId = GetMissionMapId(InMissionId);

	if (not MapId)
	{
		return ui::Str();
	}

	return GfDataMap::GetName(MapId);
}

ui::Str GfDataMercenaries::GetMissionTitle(uint32 InMissionId)
{
	if (not InMissionId)
	{
		return ui::Str();
	}

	GfQuestHandle QuestHandle = GetMissionQuestHandle(InMissionId);

	return ui::Str(GfDataQuest::GetTextSheet(QuestHandle), GfQuestListAcc::GetTitleTextId(QuestHandle));
}

ui::Str GfDataMercenaries::GetMissionSummary(uint32 InMissionId)
{
	if (not InMissionId)
	{
		return ui::Str();
	}

	GfQuestHandle QuestHandle = GetMissionQuestHandle(InMissionId);

	return ui::Str(GfDataQuest::GetTextSheet(QuestHandle), GfQuestListAcc::GetSummaryTextId(QuestHandle));
}

uint32 GfDataMercenaries::GetMissionFieldSkill(uint32 InMissionId, uint32 InIndex)
{
	GfQuestHandle QuestHandle = GetMissionQuestHandle(InMissionId);

	if (not QuestHandle)
	{
		return 0;
	}

	uint32 HintsId = GfQuestListAcc::GetHintsId(QuestHandle);

	if (not HintsId)
	{
		return 0;
	}

	return FLD_QuestHints_FSkillID(HintsId, InIndex);
}

ui::Str GfDataMercenaries::GetMissionFieldSkillName(uint32 InMissionId, uint32 InSkillIndex)
{
	uint32 FieldSkillId = GetMissionFieldSkill(InMissionId, InSkillIndex);

	if (not FieldSkillId)
	{
		return ui::Str();
	}

	return ui::Str(fld_fieldskilltxt, FLD_FieldSkillList_Name(FieldSkillId));
}

bool GfDataMercenaries::GetMissionCondition(GfMercenariesMissionConditionInfo& OutConditionInfo, uint32 InMissionId, uint32 InConditionIndex)
{
	uint32 PurposeId = GetMissionPurposeId(InMissionId);

	if (not PurposeId)
	{
		return false;
	}

	if (InConditionIndex >= GF_QUEST_TASK_MAX)
	{
		return false;
	}

	if (GfQuestListAcc::GetTaskType(PurposeId, InConditionIndex) != GfQuestTaskType_Mercenaries)
	{
		return false;
	}

	uint32 RequestId = GfQuestListAcc::GetTaskId(PurposeId, InConditionIndex);

	if (not RequestId)
	{
		return false;
	}

	OutConditionInfo.RequiredBladeCount = FLD_RequestBlade_RequestNumber(RequestId);

	if (OutConditionInfo.RequiredBladeCount == 0)
	{
		OutConditionInfo.RequiredBladeCount = 1;
	}

	if (uint32 WeaponTypeId = FLD_RequestBlade_RequestCategory(RequestId))
	{
		OutConditionInfo.ConditionType = GfMercenariesRequestConditionType_WeaponType;
		OutConditionInfo.Param1 = WeaponTypeId;

		return true;
	}

	if (uint32 Attribute = FLD_RequestBlade_RequestAtr(RequestId))
	{
		OutConditionInfo.ConditionType = GfMercenariesRequestConditionType_Attribute;
		OutConditionInfo.Param1 = Attribute;

		return true;
	}

	if (uint32 Power = FLD_RequestBlade_RequestPerformance(RequestId))
	{
		OutConditionInfo.ConditionType = GfMercenariesRequestConditionType_Power;
		OutConditionInfo.Param2 = Power;

		return true;
	}

	if (uint32 Race = FLD_RequestBlade_RequestRace(RequestId))
	{
		OutConditionInfo.ConditionType = GfMercenariesRequestConditionType_Race;
		OutConditionInfo.Param1 = Race;

		return true;
	}

	if (uint32 Gender = FLD_RequestBlade_RequestGender(RequestId))
	{
		OutConditionInfo.ConditionType = GfMercenariesRequestConditionType_Gender;
		OutConditionInfo.Param1 = Gender;

		return true;
	}

	if (uint32 ArtsId = FLD_RequestBlade_RequestArts(RequestId))
	{
		OutConditionInfo.ConditionType = GfMercenariesRequestConditionType_Arts;
		OutConditionInfo.Param1 = ArtsId;
		OutConditionInfo.Param2 = FLD_RequestBlade_RequestArtsLevel(RequestId);

		return true;
	}

	if (uint32 FieldSkillId = FLD_RequestBlade_RequestFSkill(RequestId))
	{
		OutConditionInfo.ConditionType = GfMercenariesRequestConditionType_FieldSkill;
		OutConditionInfo.Param1 = FieldSkillId;
		OutConditionInfo.Param2 = FLD_RequestBlade_RequestFSLevel(RequestId);

		return true;
	}

	return false;
}

void GfDataMercenaries::ClearNewMission(uint32 InMissionId)
{
	GfDataFlags::Set(GfFlag1_MercenariesMissionSeen_Start, InMissionId, true);
}

uint32 GfDataMercenaries::GetMissionRewardId(uint32 InMissionId)
{
	GfQuestHandle QuestHandle = GetMissionQuestHandle(InMissionId);

	if (IsMissionCompleteFlag(InMissionId) and FLD_MercenariesMission_Repeatable(InMissionId) != 0)
	{
		return GfQuestListAcc::GetRewardSetB(QuestHandle);
	}

	return GfQuestListAcc::GetRewardSetA(QuestHandle);
}

uint32 GfDataMercenaries::GetRewardAchievementRatio()
{
	return FLD_MercenariesConfig_Value(GfMercenariesConfigId_RewardAchievementRate) + 5 * GetLevel();
}

uint32 GfDataMercenaries::GetBladeWithLeader(uint32 InMissionId)
{
	uint32 PurposeId = GetMissionPurposeId(InMissionId);

	for (uint32 i = 0; i < GF_QUEST_TASK_MAX; ++i)
	{
		uint32 ConditionId = GfQuestListAcc::GetTaskConditionId(PurposeId, i);

		for (uint32 j = 0; j < FLD_ConditionList_ConditionType_COUNT; ++j)
		{
			if (FLD_ConditionList_ConditionType(ConditionId, j) != GfCondType_Party)
			{
				continue;
			}

			uint32 PartyConditionId = FLD_ConditionList_Condition(ConditionId, j);

			if (FLD_ConditionPT_Category(PartyConditionId) != 4)
			{
				continue;
			}

			for (uint32 k = 0; k < FLD_ConditionPT_PCID_COUNT; ++k)
			{
				uint32 BladeId = FLD_ConditionPT_PCID(PartyConditionId, k);

				if (GfDataBlade::IsValidId(BladeId))
				{
					return BladeId;
				}
			}
		}
	}

	return 0;
}
