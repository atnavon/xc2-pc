#include "GfGameMercenaries.h"

#include "GfBdat_FLD_MercenariesConfig.h"
#include "GfBdat_FLD_MercenariesMission.h"
#include "GfBdat_FLD_wildcardData.h"
#include "GfDataAchievement.h"
#include "GfDataBlade.h"
#include "GfDataDriver.h"
#include "GfDataFlags.h"
#include "GfDataHana.h"
#include "GfDataManager.h"
#include "GfDataMercenaries.h"
#include "GfDataQuest.h"
#include "GfEventManager.h"
#include "GfGameBladeKizunaRing.h"
#include "GfGameCondition.h"
#include "GfGameManager.h"
#include "GfGameParty.h"
#include "GfGameUtil.h"
#include "GfMercenariesCommon.h"
#include "GfMomoManager.h"
#include "GfQuestListAcc.h"
#include "GfQuestManager.h"
#include "GfQuestTaskUtil.h"
#include "GfQuestUtil.h"
#include "GfReqCommand.h"
#include "GfSaveData.h"
#include "GfSmallComAchievement.h"
#include "GfSmallComAddDevelop.h"
#include "GfSmallComAddExp.h"
#include "GfSmallComAddIdea.h"
#include "GfSmallComAddItem.h"
#include "GfSmallComAddMercenaryPoint.h"
#include "GfSmallComAddMoney.h"
#include "GfSmallComAddTrust.h"
#include "GfSmallComFieldSkill.h"
#include "GfSmallComPopup.h"
#include "GfSmallComSetMercenariesLevel.h"
#include "IGfEvent.h"

#include "bdat/Sheet.h"

#include "mm/Math.h"
#include "mm/Rand.h"

#include "ui/Str.h"

void GfGameMercenaries::Update(const fw::UpdateInfo& InUpdateInfo)
{
	GfGameData& GameData = GfDataManager::GetGameData();

	while (GfDataMercenaries::GetTeamCount() < GfDataMercenaries::GetTeamMax())
	{
		MM_ASSERT(GameData.MercTeamCount < mm::CountOf(GameData.MercTeams));

		GfMercenaryTeamData& TeamData = GameData.MercTeams[GameData.MercTeamCount];

		TeamData = GfMercenaryTeamData();
		TeamData.TeamId = GameData.MercTeamCount + 1;

		GameData.MercTeamCount++;
	}

	mm::InlineVector<uint32, GF_MERC_TEAM_MAX> TeamIds;

	for (uint32 i = 0; i < GfDataMercenaries::GetTeamCount(); ++i)
	{
		TeamIds.Add(GfDataMercenaries::GetTeamIdByIndex(i));
	}

	if (not GfGameManager::IsGameStarting() and not This->bStopMissionTime)
	{
		for (uint32 TeamId : TeamIds)
		{
			GfMercenaryTeamData* TeamData = GfDataMercenaries::GetTeamData(TeamId);

			if (TeamData and TeamData->MissionElapsed.Value != 0)
			{
				float Elapsed = TeamData->TimeRemainder + InUpdateInfo.ElapsedRealTime;
				uint32 ElapsedSeconds = mm::Math::Trunc(Elapsed);
				uint32 RemainingSeconds = TeamData->MissionElapsed.Hour * 3600 + TeamData->MissionElapsed.Minute * 60 + TeamData->MissionElapsed.Second;

				RemainingSeconds -= mm::Math::Min(ElapsedSeconds, RemainingSeconds);

				TeamData->TimeRemainder = Elapsed - ElapsedSeconds;
				TeamData->MissionElapsed.Hour = RemainingSeconds / 3600;
				TeamData->MissionElapsed.Minute = (RemainingSeconds / 60) % 60;
				TeamData->MissionElapsed.Second = RemainingSeconds % 60;
			}
		}
	}

	for (uint32 TeamId : TeamIds)
	{
		GfMercenaryTeamData* TeamData = GfDataMercenaries::GetTeamData(TeamId);
		uint32 MissionId = GfDataMercenaries::GetTeamMission(TeamId);

		if (not TeamData->bForceMissionComplete and GfDataMercenaries::GetMissionTime(MissionId) == 0)
		{
			continue;
		}

		if (GfDataMercenaries::GetMissionState(MissionId) == GfMercenariesMissionState_Active
			and (TeamData->MissionElapsed.Value == 0 or TeamData->bForceMissionComplete))
		{
			TeamData->bForceMissionComplete = false;

			SetMissionComplete(MissionId);

			if (GfDataMercenaries::GetTeamLeader(TeamId))
			{
				GfSmallComPopup::CreateMercenaryReturn(GfDataMercenaries::GetMissionMapId(MissionId), TeamId);
			}
		}
	}
}

void GfGameMercenaries::Event_MercenariesMissionState(uint32 InMissionId, GfMercenariesMissionState InState, GfMercenariesMissionState InPrevState)
{
	if (InState == GfMercenariesMissionState_Ready and InPrevState == GfMercenariesMissionState_None and GfDataMercenaries::IsNewMission(InMissionId))
	{
		GfSmallComPopup::CreateMercenaryAdd(InMissionId);
	}
}

void GfGameMercenaries::Event_MapJump(GfEventType InType, const GfMapJumpEventParams& InParams)
{
	if (InType == GfEventType_MapJumpEnd)
	{
		This->bStopMissionTime = false;
	}
}

void GfGameMercenaries::QuestEvent_OrderQuest(GfQuestHandle InQuestHandle)
{
	uint32 MissionId = GfDataMercenaries::GetMissionIdByQuest(InQuestHandle);

	if (not MissionId)
	{
		return;
	}

	if (GfDataMercenaries::GetMissionState(MissionId) == GfMercenariesMissionState_Ready)
	{
		SetMissionState(MissionId, GfMercenariesMissionState_Active);
	}
}

void GfGameMercenaries::QuestEvent_CompleteQuest(GfQuestHandle InQuestHandle, GfQuestState InState)
{
	uint32 MissionId = GfDataMercenaries::GetMissionIdByQuest(InQuestHandle);

	if (MissionId and GfDataMercenaries::GetMissionState(MissionId) == GfMercenariesMissionState_Active)
	{
		SetMissionComplete(MissionId);
	}

	ApplyMercenariesLevel(InQuestHandle);
	ApplyDestroyMission();
}

void GfGameMercenaries::UpdateMissionAutoStart()
{
	for (uint32 MissionId : This->AutoStartMissionIds)
	{
		if (not GfDataMercenaries::IsEnableOrder(MissionId))
		{
			continue;
		}

		if (GfGameCondition::IsCondition(FLD_MercenariesMission_AutoStart(MissionId)))
		{
			SetMissionState(MissionId, GfMercenariesMissionState_Ready);
		}
	}
}

bool GfGameMercenaries::IsQuestMission(GfQuestHandle InQuestHandle)
{
	uint32 MissionId = GfDataMercenaries::GetMissionIdByQuest(InQuestHandle);

	return MissionId and GfDataMercenaries::GetMissionState(MissionId) != GfMercenariesMissionState_None;
}

void GfGameMercenaries::AddPoint(uint32 InAmount)
{
	uint32 Level = GfDataMercenaries::GetLevel();

	if (Level != 0 and Level < GF_MERC_LEVEL_MAX)
	{
		uint32 PrevPoint = GfDataMercenaries::GetPoint();
		uint32 Point = mm::Math::Min(PrevPoint + InAmount, GfDataMercenaries::GetPointMax());

		if (Point != PrevPoint)
		{
			GfDataMercenaries::SetPoint(Point);
		}
	}
}

void GfGameMercenaries::SetLevel(uint32 InLevel)
{
	GfDataMercenaries::SetLevel(mm::Math::Min(InLevel, GF_MERC_LEVEL_MAX));
}

void GfGameMercenaries::SetMissionState(uint32 InMissionId, GfMercenariesMissionState InState)
{
	GfMercenariesMissionState PrevState = GfDataMercenaries::GetMissionState(InMissionId);

	GfDataMercenaries::SetMissionState(InMissionId, InState);

	if (InState == GfMercenariesMissionState_Complete and not GfDataMercenaries::IsMissionCompleteFlag(InMissionId))
	{
		GfDataFlags::Set(GfFlag1_MercenariesMissionComplete_Start, InMissionId, 1);
	}

	GfEventManager::CallMercenariesMissionState(InMissionId, InState, PrevState);
}

void GfGameMercenaries::SetMissionComplete(uint32 InMissionId)
{
	SetMissionState(InMissionId, GfMercenariesMissionState_Reward);

	if (GfDataMercenaries::GetMissionTaskType(InMissionId) == GfQuestTaskType_ItemSet)
	{
		SetMissionState(InMissionId, GfMercenariesMissionState_Complete);
	}
}

void GfGameMercenaries::ApplyMercenariesLevel(GfQuestHandle InQuestHandle)
{
	uint32 Level = GfDataMercenaries::GetLevel();

	if (InQuestHandle.Id == FLD_wildcardData_valueU2(GfFieldWildcardId_MercenariesLevel2QuestId) and Level < 2)
	{
		Level = 2;
	}

	if (InQuestHandle.Id == FLD_wildcardData_valueU2(GfFieldWildcardId_MercenariesLevel3QuestId) and Level < 3)
	{
		Level = 3;
	}

	if (InQuestHandle.Id == FLD_wildcardData_valueU2(GfFieldWildcardId_MercenariesLevel4QuestId) and Level < 4)
	{
		Level = 4;
	}

	if (InQuestHandle.Id == FLD_wildcardData_valueU2(GfFieldWildcardId_MercenariesLevel5QuestId) and Level < 5)
	{
		Level = 5;
	}

	if (Level > GfDataMercenaries::GetLevel())
	{
		GfSmallComSetMercenariesLevel::Create(Level);
	}
}

void GfGameMercenaries::ApplyDestroyMission()
{
	for (uint32 IterMissionId : FLD_MercenariesMission)
	{
		if (GfDataMercenaries::GetMissionState(IterMissionId) != GfMercenariesMissionState_Ready)
		{
			continue;
		}

		uint32 CancelCondition = GfQuestListAcc::GetCancelCondition(GfDataMercenaries::GetMissionQuestHandle(IterMissionId));

		if (GfGameCondition::IsCondition(CancelCondition))
		{
			SetMissionState(IterMissionId, GfMercenariesMissionState_None);
		}
	}
}

void GfGameMercenaries::RebuildAutoStartList()
{
	This->AutoStartMissionIds.Clear();

	for (uint32 IterMissionId : FLD_MercenariesMission)
	{
		if (FLD_MercenariesMission_AutoStart(IterMissionId))
		{
			This->AutoStartMissionIds.Add(IterMissionId);
		}
	}
}

void GfGameMercenaries::ExecMissionReward(uint32 InMissionId)
{
	if (GfDataMercenaries::GetMissionState(InMissionId) != GfMercenariesMissionState_Reward)
	{
		return;
	}

	GfMercenaryTeamData* TeamData = GfDataMercenaries::GetTeamData(GfDataMercenaries::GetTeamIdByMissionId(InMissionId));
	GfQuestReward Reward;

	GfQuestUtil::GetReward(Reward, GfDataMercenaries::GetMissionRewardId(InMissionId), false);

	uint32 Money = Reward.Money + GetRewardGoldBonus(InMissionId);

	if (Money != 0)
	{
		GfSmallComAddMoney::Create(Money);
	}

	uint32 Exp = Reward.Exp + GetRewardExpBonus(InMissionId);

	if (Exp != 0)
	{
		GfSmallComAddExp::CreateInnExp(Exp);
	}

	uint32 DevelopPoints = Reward.DevelopPoints + GetRewardDevelopBonus(InMissionId);

	if (DevelopPoints != 0)
	{
		GfSmallComAddDevelop::Create(Reward.DevelopZoneId, DevelopPoints);
	}

	if (Reward.TrustPoints != 0)
	{
		for (uint16 BladeId : TeamData->BladeIds)
		{
			if (BladeId)
			{
				GfSmallComAddTrust::Create(BladeId, Reward.TrustPoints);
			}
		}
	}

	if (Reward.IdeaValue != 0)
	{
		GfSmallComAddIdea::Create(NO_INDEX, Reward.Idea, Reward.IdeaValue);
	}

	if (Reward.MercenaryPoints != 0)
	{
		GfSmallComAddMercenaryPoint::Create(Reward.MercenaryPoints);
	}

	for (uint32 i = 0; i < GF_QUEST_REWARD_ITEM_MAX; ++i)
	{
		if (Reward.ItemIds[i])
		{
			GfSmallComAddItem::Create(Reward.ItemIds[i], Reward.ItemAmounts[i]);
		}
	}

	ExecMissionRewardAchievementBonusForBlade(InMissionId);
	ExecMissionAchievementForBlade(InMissionId);

	TeamData->MissionId = 0;
	TeamData->MissionQuestHandle = GfQuestHandle();

	SetMissionState(InMissionId, GfMercenariesMissionState_Complete);

	GfQuestManager::RequestOrderAchievementQuestForce();
	GfQuestManager::RequestOrderQuestForce();
}

void GfGameMercenaries::ExecMissionRewardAchievementBonusForBlade(uint32 InMissionId)
{
	GfMercenaryTeamData* TeamData = GfDataMercenaries::GetTeamData(GfDataMercenaries::GetTeamIdByMissionId(InMissionId));

	if (not TeamData)
	{
		return;
	}

	for (uint16 BladeId : TeamData->BladeIds)
	{
		if (not BladeId)
		{
			continue;
		}

		uint32 RemainingCount = 3;

		for (uint32 i = 0; i < GF_BLADE_ACHIEV_LEVEL_MAX; ++i)
		{
			bool bOrderQuest = false;

			for (uint32 j = 0; j < GF_BLADE_ACHIEV_LINE_MAX; ++j)
			{
				GfBladeAchievementData& Column = GfDataBlade::GetAchievementData(BladeId, j);
				GfBladeAchievementQuestData& Quest = Column.Quests[i];

				if (Column.SetId
					and Quest.QuestHandle
					and not GfDataAchievement::IsQuestCountComplete(Quest)
					and GfQuestUtil::IsOrder(Quest.QuestHandle)
					and not GfQuestUtil::IsComplete(Quest.QuestHandle))
				{
					bOrderQuest = true;

					break;
				}
			}

			if (not bOrderQuest)
			{
				continue;
			}

			uint32 Ratio = GfDataMercenaries::GetRewardAchievementRatio();
			mm::InlineVector<GfBladeAchievementQuestData*, GF_BLADE_ACHIEV_LINE_MAX> Quests;

			for (uint32 j = 0; j < GF_BLADE_ACHIEV_LINE_MAX; ++j)
			{
				GfBladeAchievementData& Column = GfDataBlade::GetAchievementData(BladeId, j);
				GfBladeAchievementQuestData& Quest = Column.Quests[i];
				uint32 Count = 0;
				uint32 Max = 0;

				if (Column.SetId
					and GfQuestUtil::GetDispCount(Count, Max, Quest)
					and Max > 1
					and Count < Max
					and not GfDataAchievement::IsQuestCountComplete(Quest)
					and GfQuestUtil::IsOrder(Quest.QuestHandle)
					and GfDataAchievement::IsAddAchievementBonusCount(Quest)
					and GfGameBladeKizunaRing::IsDispConditionOk(BladeId, j, i + 1)
					and GfGameBladeKizunaRing::IsCompleteLevel(Quest))
				{
					Quests.Add(&Quest);
				}
			}

			while (Quests.GetSize() > RemainingCount)
			{
				Quests.RemoveAt(mm::ThreadRand::IntExc(Quests.GetSize()));
			}

			for (GfBladeAchievementQuestData* Quest : Quests)
			{
				uint32 Count = 0;
				uint32 Max = 0;

				if (GfQuestUtil::GetDispCount(Count, Max, *Quest))
				{
					uint32 Amount = (Max * Ratio) / 100;

					if ((Max * Ratio) % 100 != 0)
					{
						Amount++;
					}

					GfDataAchievement::IncreaseQuestCount(*Quest, Amount);

					if (GfDataAchievement::IsQuestCountComplete(*Quest))
					{
						GfQuestHandle ChildQuest = GfDataQuest::GetNextQuestA(Quest->QuestHandle);

						GfQuestTaskUtil::SetCompleteFlag(GfQuestTaskUtil::GetInfo(ChildQuest), true);
					}

					RemainingCount--;
				}
			}

			if (RemainingCount < 1)
			{
				break;
			}
		}

		for (uint32 i = 0; i < GF_BLADE_FIELD_SKILL_MAX; ++i)
		{
			if (uint32 FieldSkillId = GfDataMercenaries::GetMissionFieldSkill(InMissionId, i))
			{
				GfSmallComFieldSkill::CreateWithBlade(FieldSkillId, BladeId);
			}
		}
	}
}

void GfGameMercenaries::ExecMissionAchievementForBlade(uint32 InMissionId)
{
	GfSmallComAchievement::CreateTotal(GfStatsId_MissionClear, 1);

	if (GfMercenaryTeamData* TeamData = GfDataMercenaries::GetTeamData(GfDataMercenaries::GetTeamIdByMissionId(InMissionId)))
	{
		for (uint16 BladeId : TeamData->BladeIds)
		{
			if (BladeId)
			{
				GfSmallComAchievement::Create(GfStatsId_MissionBlade, 1, BladeId);
			}
		}
	}
}

void GfGameMercenaries::SetMissionCompleteForce(uint32 InMissionId)
{
	if (GfMercenaryTeamData* TeamData = GfDataMercenaries::GetTeamData(GfDataMercenaries::GetTeamIdByMissionId(InMissionId)))
	{
		TeamData->MissionElapsed.Value = 0;
		TeamData->MissionDuration.Value = 0;
		TeamData->bForceMissionComplete = true;
	}
}

void GfGameMercenaries::CancelMission(uint32 InMissionId)
{
	if (not InMissionId)
	{
		return;
	}

	GfMercenariesMissionState State = GfDataMercenaries::GetMissionState(InMissionId);

	if (State == GfMercenariesMissionState_None)
	{
		return;
	}

	GfMercenaryTeamData* TeamData = GfDataMercenaries::GetTeamData(GfDataMercenaries::GetTeamIdByMissionId(InMissionId));

	if (TeamData)
	{
		if (GfDataMercenaries::GetMissionState(InMissionId) == GfMercenariesMissionState_Reward)
		{
			GfSmallComPopup::CancelMercenaryReturn(GfDataMercenaries::GetMissionMapId(InMissionId), TeamData->TeamId);
		}

		TeamData->MissionQuestHandle = GfQuestHandle();
		TeamData->MissionId = 0;
		TeamData->TimeRemainder = 0.0f;
		TeamData->MissionElapsed.Value = 0;
		TeamData->MissionDuration.Value = 0;
	}

	if (GfDataMercenaries::IsEnableOrder(InMissionId) or State != GfMercenariesMissionState_Complete)
	{
		SetMissionState(InMissionId, GfMercenariesMissionState_Ready);
	}
}

bool GfGameMercenaries::OrderMission(uint32 InTeamId, uint32 InMissionId)
{
	GfMercenaryTeamData* TeamData = GfDataMercenaries::GetTeamData(InTeamId);

	if (not TeamData)
	{
		return false;
	}

	if (GfDataMercenaries::GetMissionState(InMissionId) != GfMercenariesMissionState_Ready)
	{
		return false;
	}

	uint32 MissionTime = GfDataMercenaries::GetTeamMissionTime(TeamData->TeamId, InMissionId);
	GfQuestHandle QuestHandle = GfDataMercenaries::GetMissionQuestHandle(InMissionId);

	if (not QuestHandle)
	{
		return false;
	}

	GfElapsedTime MissionElapsed;

	MissionElapsed.Hour = MissionTime / 60;
	MissionElapsed.Minute = MissionTime % 60;

	TeamData->MissionId = InMissionId;
	TeamData->MissionQuestHandle = QuestHandle;
	TeamData->TimeRemainder = 0.0f;
	TeamData->MissionElapsed = MissionElapsed;
	TeamData->MissionDuration = MissionElapsed;

	GfDataMercenaries::ClearNewMission(InMissionId);

	SetMissionState(InMissionId, GfMercenariesMissionState_Active);

	return true;
}

bool GfGameMercenaries::AddTeamMember(uint32 InTeamId, uint32 InBladeId)
{
	GfMercenaryTeamData* TeamData = GfDataMercenaries::GetTeamData(InTeamId);
	uint32 SlotIndex = NO_INDEX;

	for (uint32 i = 0; i < GF_MERC_TEAM_BLADE_MAX; ++i)
	{
		if (not TeamData->BladeIds[i])
		{
			SlotIndex = i;

			break;
		}
	}

	if (SlotIndex == NO_INDEX)
	{
		return false;
	}

	TeamData->BladeIds[SlotIndex] = InBladeId;

	GfGameUtil::ExecBladeActivateMercenaryTeam(InBladeId);

	if (uint32 OtherBladeId = GfMomoManager::GetOtherBladeId(InBladeId))
	{
		GfDataDriver::UnsetBlade(OtherBladeId);
		GfDataBlade::SetActivateUnuse(OtherBladeId);
	}

	return true;
}

void GfGameMercenaries::ClearTeamMember(uint32 InTeamId)
{
	if (GfMercenaryTeamData* TeamData = GfDataMercenaries::GetTeamData(InTeamId))
	{
		for (uint32 i = 0; i < GF_MERC_TEAM_BLADE_MAX; ++i)
		{
			if (uint32 BladeId = TeamData->BladeIds[i])
			{
				GfGameUtil::ExecBladeActivateReserve(BladeId);

				if (uint32 OtherBladeId = GfMomoManager::GetOtherBladeId(BladeId))
				{
					GfGameUtil::ExecBladeActivateReserve(OtherBladeId);
				}

				TeamData->BladeIds[i] = 0;
			}
		}
	}
}

void GfGameMercenaries::ClearTeamMemberForHana(uint32 InTeamId)
{
	if (GfMercenaryTeamData* TeamData = GfDataMercenaries::GetTeamData(InTeamId))
	{
		for (uint32 i = 0; i < GF_MERC_TEAM_BLADE_MAX; ++i)
		{
			if (uint32 BladeId = TeamData->BladeIds[i])
			{
				GfGameUtil::ExecBladeActivateReserve(BladeId);

				if (uint32 OtherBladeId = GfMomoManager::GetOtherBladeId(BladeId))
				{
					GfGameUtil::ExecBladeActivateReserve(OtherBladeId);
				}

				TeamData->BladeIds[i] = 0;
			}
		}
	}
}

void GfGameMercenaries::StopMissionTime(bool bInEnable)
{
	This->bStopMissionTime = bInEnable;
}

static float GetRewardBonusRate()
{
	uint32 Level = GfDataMercenaries::GetLevel();

	if (Level == 0)
	{
		return 0.0f;
	}

	return FLD_MercenariesConfig_Value(GfMercenariesConfigId_RewardBonusRateLevel1 + Level - 1) / 100.0f;
}

uint32 GfGameMercenaries::GetRewardGold(uint32 InMissionId)
{
	GfQuestReward Reward;

	GfQuestUtil::GetReward(Reward, GfDataMercenaries::GetMissionRewardId(InMissionId), false);

	return Reward.Money + GetRewardGoldBonus(InMissionId);
}

uint32 GfGameMercenaries::GetRewardGoldBonus(uint32 InMissionId)
{
	GfQuestReward Reward;

	GfQuestUtil::GetReward(Reward, GfDataMercenaries::GetMissionRewardId(InMissionId), false);

	return mm::Math::Trunc(Reward.Money * GetRewardBonusRate());
}

uint32 GfGameMercenaries::GetRewardExp(uint32 InMissionId)
{
	GfQuestReward Reward;

	GfQuestUtil::GetReward(Reward, GfDataMercenaries::GetMissionRewardId(InMissionId), false);

	return Reward.Exp + GetRewardExpBonus(InMissionId);
}

uint32 GfGameMercenaries::GetRewardExpBonus(uint32 InMissionId)
{
	GfQuestReward Reward;

	GfQuestUtil::GetReward(Reward, GfDataMercenaries::GetMissionRewardId(InMissionId), false);

	return mm::Math::Trunc(Reward.Exp * GetRewardBonusRate());
}

uint32 GfGameMercenaries::GetRewardDevelop(uint32 InMissionId)
{
	GfQuestReward Reward;

	GfQuestUtil::GetReward(Reward, GfDataMercenaries::GetMissionRewardId(InMissionId), false);

	return Reward.DevelopPoints + GetRewardDevelopBonus(InMissionId);
}

uint32 GfGameMercenaries::GetRewardDevelopBonus(uint32 InMissionId)
{
	GfQuestReward Reward;

	GfQuestUtil::GetReward(Reward, GfDataMercenaries::GetMissionRewardId(InMissionId), false);

	return mm::Math::Trunc(Reward.DevelopPoints * GetRewardBonusRate());
}

uint32 GfGameMercenaries::GetRewardTrust(uint32 InMissionId)
{
	GfQuestReward Reward;

	GfQuestUtil::GetReward(Reward, GfDataMercenaries::GetMissionRewardId(InMissionId), false);

	return Reward.TrustPoints;
}

uint32 GfGameMercenaries::GetRewardMercenariesPoint(uint32 InMissionId)
{
	GfQuestReward Reward;

	GfQuestUtil::GetReward(Reward, GfDataMercenaries::GetMissionRewardId(InMissionId), false);

	return Reward.MercenaryPoints;
}

GfGameMercenaries::GfGameMercenaries()
{
	RebuildAutoStartList();
}

GfGameMercenaries::~GfGameMercenaries()
{
}
