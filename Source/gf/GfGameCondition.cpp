#include "GfGameCondition.h"

#include "GfBdat_FLD_AchievementList.h"
#include "GfBdat_FLD_AchievementSet.h"
#include "GfBdat_FLD_ConditionAchievement.h"
#include "GfBdat_FLD_ConditionEnv.h"
#include "GfBdat_FLD_ConditionFieldSkiiLevel.h"
#include "GfBdat_FLD_ConditionFlag.h"
#include "GfBdat_FLD_ConditionIdea.h"
#include "GfBdat_FLD_ConditionItem.h"
#include "GfBdat_FLD_ConditionLevel.h"
#include "GfBdat_FLD_ConditionList.h"
#include "GfBdat_FLD_ConditionMapGimmick.h"
#include "GfBdat_FLD_ConditionNamed.h"
#include "GfBdat_FLD_ConditionPT.h"
#include "GfBdat_FLD_ConditionQuest.h"
#include "GfBdat_FLD_ConditionScenario.h"
#include "GfDataBlade.h"
#include "GfDataDriver.h"
#include "GfDataEnemy.h"
#include "GfDataFlags.h"
#include "GfDataIdea.h"
#include "GfDataMercenaries.h"
#include "GfDataObjAcc.h"
#include "GfDataParty.h"
#include "GfDataUtil.h"
#include "GfFieldTime.h"
#include "GfFieldWeather.h"
#include "GfGameAchievement.h"
#include "GfGameManager.h"
#include "GfGameUtil.h"
#include "GfItemUtil.h"
#include "GfObjCommon.h"
#include "GfQuestUtil.h"
#include "GfSaveData.h"

#include "mm/InlineVector.h"

bool GfGameCondition::IsCondition(uint32 InConditionId)
{
	GfGameCondParams Params;

	Params.Id = InConditionId;

	return CheckGameCond(Params);
}

bool GfGameCondition::IsConditionWithBlade(uint32 InConditionId, uint32 InBladeId)
{
	GfGameCondParams Params;

	Params.Id = InConditionId;
	Params.BladeId = InBladeId;

	return CheckGameCond(Params);
}

bool GfGameCondition::IsConditionWithMap(uint32 InConditionId, uint32 InMapId)
{
	GfGameCondParams Params;

	Params.Id = InConditionId;
	Params.MapId = InMapId;

	return CheckGameCond(Params);
}

bool GfGameCondition::IsConditionWithoutEnv(uint32 InConditionId)
{
	GfGameCondParams Params;

	Params.Id = InConditionId;
	Params.bIgnoreEnv = true;

	return CheckGameCond(Params);
}

bool GfGameCondition::HasEnvCondition(uint32 InConditionId)
{
	for (uint32 i = 0; i < FLD_ConditionList_ConditionType_COUNT; ++i)
	{
		uint32 ConditionType = FLD_ConditionList_ConditionType(InConditionId, i);
		uint32 EnvConditionId = FLD_ConditionList_Condition(InConditionId, i);

		if (ConditionType == GfCondType_Env and EnvConditionId)
		{
			return true;
		}
	}

	return false;
}

bool GfGameCondition::CheckGameCond(const GfGameCondParams& InParams)
{
	if (not InParams.Id)
	{
		return false;
	}

	if (mm::OneOf(InParams.Id, 1789, 2926, 3172))
	{
		return GfGameManager::IsClearGame();
	}
	else if (InParams.Id == 2925)
	{
		return not GfGameManager::IsClearGame();
	}
	else if (InParams.Id == 2849)
	{
		return GfDataFlags::Get(GfFlag1_MinstrelEnable) and GfGameManager::IsClearGame();
	}
	else if (InParams.ListIndex == NO_INDEX and mm::OneOf(InParams.Id, 2035, 2840))
	{
		GfGameCondParams Params = InParams;

		for (uint32 i = 1; i < FLD_ConditionList_ConditionType_COUNT and FLD_ConditionList_Condition(InParams.Id, i); ++i)
		{
			Params.ListIndex = i;

			if (not CheckGameCond(Params))
			{
				return false;
			}
		}

		return true;
	}

	if (not FLD_ConditionList_Condition(InParams.Id, 0))
	{
		return true;
	}

	uint32 Op = FLD_ConditionList_Premise(InParams.Id);

	for (uint32 i = 0; i < FLD_ConditionList_ConditionType_COUNT; ++i)
	{
		if (InParams.ListIndex == NO_INDEX or i == InParams.ListIndex)
		{
			uint32 ConditionType = FLD_ConditionList_ConditionType(InParams.Id, i);
			uint32 ConditionTableId = FLD_ConditionList_Condition(InParams.Id, i);

			if (not ConditionTableId)
			{
				return Op == GfCondOp_And and ConditionType != GfCondType_Never;
			}

			if (ConditionType != GfCondType_None)
			{
				bool bPass = false;

				switch (ConditionType)
				{
					case GfCondType_Scenario:
					{
						bPass = IsScenario(ConditionTableId);

						break;
					}
					case GfCondType_Quest:
					{
						bPass = IsQuest(ConditionTableId);

						break;
					}
					case GfCondType_Env:
					{
						bPass = InParams.bIgnoreEnv or IsEnv(ConditionTableId, InParams.MapId);

						break;
					}
					case GfCondType_Flag:
					{
						bPass = IsFlag(ConditionTableId);

						break;
					}
					case GfCondType_Item:
					{
						bPass = IsItem(ConditionTableId);

						break;
					}
					case GfCondType_Party:
					{
						bPass = IsParty(ConditionTableId);

						break;
					}
					case GfCondType_Idea:
					{
						bPass = IsIdea(ConditionTableId, InParams.BladeId);

						break;
					}
					case GfCondType_Level:
					{
						bPass = IsLevel(ConditionTableId);

						break;
					}
					case GfCondType_Achievement:
					{
						bPass = IsAchievement(ConditionTableId, InParams.BladeId);

						break;
					}
					case GfCondType_FieldSkillLevel:
					{
						bPass = IsFieldSkillLevel(ConditionTableId, InParams.BladeId);

						break;
					}
					case GfCondType_MapGimmick:
					{
						bPass = IsMapGimmick(ConditionTableId);

						break;
					}
					case GfCondType_NamedEnemy:
					{
						bPass = IsNamedEnemy(ConditionTableId);

						break;
					}
				}

				if (bPass and Op == GfCondOp_Or)
				{
					return true;
				}
				else if (not bPass and Op == GfCondOp_And)
				{
					return false;
				}
			}
		}
	}

	return true;
}

bool GfGameCondition::IsScenario(uint32 InId)
{
	uint32 Scenario = GfDataUtil::GetScenario();
	uint32 ScenarioMin = FLD_ConditionScenario_ScenarioMin(InId);
	uint32 ScenarioMax = FLD_ConditionScenario_ScenarioMax(InId);

	if (ScenarioMax and not mm::Math::IsWithin(Scenario, ScenarioMin, ScenarioMax))
	{
		return false;
	}

	uint32 NotScenarioMin = FLD_ConditionScenario_NotScenarioMin(InId);
	uint32 NotScenarioMax = FLD_ConditionScenario_NotScenarioMax(InId);

	if (NotScenarioMax and mm::Math::IsWithin(Scenario, NotScenarioMin, NotScenarioMax))
	{
		return false;
	}

	if (ScenarioMin == 0 and ScenarioMax == 0 and NotScenarioMin == 0 and NotScenarioMax == 0)
	{
		return false;
	}

	return true;
}

bool GfGameCondition::IsQuest(uint32 InId)
{
	uint32 EmptyCount = 0;

	for (uint32 i = 0; i < FLD_ConditionQuest_NotQuestFlag_COUNT; ++i)
	{
		if (GfQuestHandle NotQuestHandle = GfQuestUtil::MakeHandle(FLD_ConditionQuest_NotQuestFlag(InId, i)))
		{
			uint32 NotQuestFlagMin = FLD_ConditionQuest_NotQuestFlagMin(InId, i);
			uint32 NotQuestFlagMax = FLD_ConditionQuest_NotQuestFlagMax(InId, i);

			if (mm::Math::IsWithin(GfQuestUtil::GetState(NotQuestHandle), NotQuestFlagMin, NotQuestFlagMax))
			{
				return false;
			}
		}
		else
		{
			EmptyCount++;
		}
	}

	for (uint32 i = 0; i < FLD_ConditionQuest_QuestFlag_COUNT; ++i)
	{
		if (GfQuestHandle QuestHandle = GfQuestUtil::MakeHandle(FLD_ConditionQuest_QuestFlag(InId, i)))
		{
			uint32 QuestFlagMin = FLD_ConditionQuest_QuestFlagMin(InId, i);
			uint32 QuestFlagMax = FLD_ConditionQuest_QuestFlagMax(InId, i);

			if (not mm::Math::IsWithin(GfQuestUtil::GetState(QuestHandle), QuestFlagMin, QuestFlagMax))
			{
				return false;
			}
		}
		else
		{
			EmptyCount++;
		}
	}

	return EmptyCount != (FLD_ConditionQuest_NotQuestFlag_COUNT + FLD_ConditionQuest_QuestFlag_COUNT);
}

bool GfGameCondition::IsEnv(uint32 InId, uint32 InMapId)
{
	if (GfTimeRangeFlags TimeRange = (GfTimeRangeFlags)FLD_ConditionEnv_TimeRange(InId))
	{
		if (not (TimeRange & GfFieldTime::GetTimeRangeFlags()))
		{
			return false;
		}
	}

	if (GfWeatherPresetFlags Weather = (GfWeatherPresetFlags)FLD_ConditionEnv_Weather(InId))
	{
		if (not (Weather & GfFieldWeather::GetCurrentWeatherPresetFlags()))
		{
			return false;
		}
	}

	if (uint32 CloudHeight = FLD_ConditionEnv_CloudHeight(InId))
	{
		if ((CloudHeight - 1) != GfFieldWeather::GetCloudSea(InMapId))
		{
			return false;
		}
	}

	return true;
}

bool GfGameCondition::IsFlag(uint32 InId)
{
	uint32 FlagSize = FLD_ConditionFlag_FlagType(InId);
	uint32 FlagIndex = FLD_ConditionFlag_FlagID(InId);
	uint32 FlagMin = FLD_ConditionFlag_FlagMin(InId);
	uint32 FlagMax = FLD_ConditionFlag_FlagMax(InId);

	uint32 Value = GfDataFlags::GetSize(FlagSize, FlagIndex);

	return Value >= FlagMin and Value <= FlagMax;
}

bool GfGameCondition::IsItem(uint32 InId)
{
	uint32 ItemId = FLD_ConditionItem_ItemID(InId);
	uint32 ItemCategory = FLD_ConditionItem_ItemCategory(InId);
	uint32 ItemCountMin = FLD_ConditionItem_Number(InId);
	uint32 ItemCount;

	if (ItemId)
	{
		ItemCount = GfItemUtil::GetBoxItemCount(ItemId);
	}
	else
	{
		ItemCount = GfItemUtil::GetBoxItemCountByCategory(ItemCategory);
	}

	if (ItemCountMin)
	{
		return ItemCount >= ItemCountMin;
	}
	else
	{
		return ItemCount == 0;
	}
}

bool GfGameCondition::IsParty(uint32 InId)
{
	uint32 Category = FLD_ConditionPT_Category(InId);

	for (uint32 i = 0; i < FLD_ConditionPT_PCID_COUNT; ++i)
	{
		uint32 ObjId = FLD_ConditionPT_PCID(InId, i);

		if (not ObjId)
		{
			break;
		}

		uint32 AltObjId = 0;

		switch (ObjId)
		{
			case GfBladeId_Hikari:
				AltObjId = GfBladeId_Homura;
				break;
			case GfBladeId_Nia:
				AltObjId = GfDriverId_Nia;
				break;
			case GfBladeId_Kubira:
				AltObjId = GfBladeId_Kubira_Powered;
				break;
			case GfBladeId_Kubira_Powered:
				AltObjId = GfBladeId_Kubira;
				break;
			case GfBladeId_Momo:
				AltObjId = GfBladeId_MomoImaginary;
				break;
			case GfBladeId_MomoImaginary:
				AltObjId = GfBladeId_Momo;
				break;
		}

		switch (Category)
		{
			case 0:
			{
				if (GfDataParty::IsActivateMember(ObjId))
				{
					continue;
				}

				if (AltObjId)
				{
					if (GfDataParty::IsActivateMember(AltObjId))
					{
						continue;
					}
				}

				return false;
			}
			case 1:
			{
				if (GfDataParty::IsPartyMember(ObjId))
				{
					continue;
				}

				if (AltObjId)
				{
					if (GfDataParty::IsPartyMember(AltObjId))
					{
						continue;
					}
				}

				return false;
			}
			case 2:
			{
				if (ObjId == GfDataParty::GetDriverId(0))
				{
					continue;
				}

				if (AltObjId)
				{
					if (AltObjId == GfDataParty::GetDriverId(0))
					{
						continue;
					}
				}

				return false;
			}
			case 3:
			{
				if (GfDataParty::IsPartyBattleMember(ObjId))
				{
					continue;
				}

				if (AltObjId)
				{
					if (GfDataParty::IsPartyBattleMember(AltObjId))
					{
						continue;
					}
				}

				return false;
			}
			case 4:
			{
				if (uint32 MercTeamId = GfDataMercenaries::GetTeamIdByBlade(ObjId))
				{
					if (ObjId == GfDataMercenaries::GetTeamLeader(MercTeamId))
					{
						continue;
					}
				}

				if (AltObjId)
				{
					if (uint32 MercTeamId = GfDataMercenaries::GetTeamIdByBlade(AltObjId))
					{
						if (AltObjId == GfDataMercenaries::GetTeamLeader(MercTeamId))
						{
							continue;
						}
					}
				}

				return false;
			}
			case 5:
			{
				if (GfDataDriver::IsValidId(ObjId))
				{
					if (not GfDataDriver::IsActivateUnuse(ObjId))
					{
						continue;
					}
				}
				else if (GfDataBlade::IsValidId(ObjId))
				{
					if (not GfDataBlade::IsActivateUnuse(ObjId))
					{
						continue;
					}
				}

				if (AltObjId)
				{
					if (GfDataDriver::IsValidId(AltObjId))
					{
						if (not GfDataDriver::IsActivateUnuse(AltObjId))
						{
							continue;
						}
					}
					else if (GfDataBlade::IsValidId(AltObjId))
					{
						if (not GfDataBlade::IsActivateUnuse(AltObjId))
						{
							continue;
						}
					}
				}

				return false;
			}
			case 6:
			{
				if (GfDataBlade::IsValidId(ObjId))
				{
					if (uint32 CreatorDriverId = GfDataBlade::GetCreatorDriverId(ObjId))
					{
						if (GfDataBlade::IsIraBlade(ObjId)
							or not GfDataDriver::IsActivateUnuse(CreatorDriverId)
							or (CreatorDriverId == GfDriverId_Nia and (GfDataBlade::IsActivateParty(GfBladeId_Nia) or GfDataBlade::IsActivateReserve(GfBladeId_Nia))))
						{
							continue;
						}
					}
				}

				if (AltObjId)
				{
					if (GfDataBlade::IsValidId(AltObjId))
					{
						if (uint32 CreatorDriverId = GfDataBlade::GetCreatorDriverId(AltObjId))
						{
							if (GfDataBlade::IsIraBlade(AltObjId)
								or not GfDataDriver::IsActivateUnuse(CreatorDriverId)
								or (CreatorDriverId == GfDriverId_Nia and (GfDataBlade::IsActivateParty(GfBladeId_Nia) or GfDataBlade::IsActivateReserve(GfBladeId_Nia))))
							{
								continue;
							}
						}
					}
				}

				return false;
			}
			case 7:
			{
				if ((GfDataBlade::IsRegularBlade(ObjId) or GfDataBlade::IsRareBlade(ObjId))
					and GfDataBlade::IsAttachedParty(ObjId)
					and GfDataBlade::IsActivateUnuse(ObjId))
				{
					continue;
				}

				if (AltObjId)
				{
					if ((GfDataBlade::IsRegularBlade(AltObjId) or GfDataBlade::IsRareBlade(AltObjId))
						and GfDataBlade::IsAttachedParty(AltObjId)
						and GfDataBlade::IsActivateUnuse(AltObjId))
					{
						continue;
					}
				}

				return false;
			}
			case 8:
			{
				if (GfDataBlade::IsValidId(ObjId))
				{
					if (not GfDataBlade::IsActivateUnuse(ObjId)
						and not GfDataBlade::IsActivateParty(ObjId)
						and not GfDataBlade::IsActivateMercenaryTeam(ObjId))
					{
						continue;
					}
				}

				if (AltObjId)
				{
					if (GfDataBlade::IsValidId(AltObjId))
					{
						if (not GfDataBlade::IsActivateUnuse(AltObjId)
							and not GfDataBlade::IsActivateParty(AltObjId)
							and not GfDataBlade::IsActivateMercenaryTeam(AltObjId))
						{
							continue;
						}
					}
				}

				return false;
			}
		}
	}

	return true;
}

bool GfGameCondition::IsIdea(uint32 InId, uint32 InBladeId)
{
	uint32 CharacterId = FLD_ConditionIdea_PCID(InId);

	if (not CharacterId)
	{
		CharacterId = InBladeId;
	}

	if (not CharacterId)
	{
		return false;
	}

	if (GfDataDriver::IsValidId(CharacterId))
	{
		GfDriverIdeagramData& IdeagramData = GfDataDriver::GetIdeagramData(CharacterId);

		if (GfDataIdea::GetLevel(IdeagramData, GfIdea_Bravery) < FLD_ConditionIdea_IdeaLevelBlue(InId))
		{
			return false;
		}

		if (GfDataIdea::GetLevel(IdeagramData, GfIdea_Truth) < FLD_ConditionIdea_IdeaLevelRed(InId))
		{
			return false;
		}

		if (GfDataIdea::GetLevel(IdeagramData, GfIdea_Compassion) < FLD_ConditionIdea_IdeaLevelWhite(InId))
		{
			return false;
		}

		if (GfDataIdea::GetLevel(IdeagramData, GfIdea_Justice) < FLD_ConditionIdea_IdeaLevelBlack(InId))
		{
			return false;
		}
	}
	else if (GfDataBlade::IsValidId(CharacterId))
	{
		if (GfGameUtil::GetTrustRank(CharacterId) < FLD_ConditionIdea_Compatibility(InId))
		{
			return false;
		}

		if (GfDataBlade::GetTrustPoint(CharacterId) < FLD_ConditionIdea_TrustPoint(InId))
		{
			return false;
		}
	}

	return true;
}

bool GfGameCondition::IsLevel(uint32 InId)
{
	uint32 DriverId = FLD_ConditionLevel_PCID(InId);
	uint32 Level = FLD_ConditionLevel_Level(InId);
	GfDataObjAcc DriverDataAcc(GfObjType_Driver, DriverId);

	return DriverDataAcc.GetLevel() >= Level;
}

bool GfGameCondition::IsAchievement(uint32 InId, uint32 InBladeId)
{
	uint32 SetId = FLD_ConditionAchievement_AchievementSetID(InId);

	if (not SetId)
	{
		return false;
	}

	GfBladeIdList BladeIds;

	if (InBladeId)
	{
		BladeIds.Add(InBladeId);
	}
	else
	{
		if (not GfGameAchievement::GetBladeByAchievementSet(BladeIds, SetId))
		{
			return true;
		}
	}

	uint32 Value = FLD_ConditionAchievement_Value(InId);

	if (not Value)
	{
		return false;
	}

	uint32 QuestIndex = Value - 1;
	uint32 AchievementId = FLD_AchievementSet_AchievementID(SetId, QuestIndex);

	if (not AchievementId)
	{
		return false;
	}

	uint32 QuestId = FLD_AchievementList_Task(AchievementId);

	if (not QuestId)
	{
		return false;
	}

	for (uint16 BladeId : BladeIds)
	{
		for (uint32 i = 0; i < GF_BLADE_ACHIEV_LINE_MAX; ++i)
		{
			GfBladeAchievementData& AchievementData = GfDataBlade::GetAchievementData(BladeId, i);

			if (AchievementData.SetId == SetId)
			{
				const GfBladeAchievementQuestData& AchievementQuestData = AchievementData.Quests[QuestIndex];

				if (AchievementQuestData.QuestHandle.Id == QuestId and AchievementQuestData.Flags & GfBladeAchievementQuestFlag_Clear)
				{
					return true;
				}
			}
		}
	}

	return false;
}

bool GfGameCondition::IsFieldSkillLevel(uint32 InId, uint32 InBladeId)
{
	GfBladeIdList BladeIds;

	if (InBladeId)
	{
		BladeIds.Add(InBladeId);
	}
	else
	{
		GfDataBlade::GetListForFieldSkill(BladeIds);
	}

	uint32 FieldSkillId = FLD_ConditionFieldSkiiLevel_FieldSkillID(InId);

	if (not FieldSkillId)
	{
		return false;
	}

	uint32 FieldSkillLevel = FLD_ConditionFieldSkiiLevel_Level(InId);

	if (FieldSkillLevel == 0)
	{
		return false;
	}

	for (uint32 BladeId : BladeIds)
	{
		GfDataObjAcc BladeDataAcc(GfObjType_Blade, BladeId);

		for (uint32 i = 0; i < GF_BLADE_FIELD_SKILL_MAX; ++i)
		{
			if (BladeDataAcc.GetBladeFieldSkillId(i) == FieldSkillId)
			{
				if (BladeDataAcc.GetBladeFieldSkillLevel(i) >= FieldSkillLevel)
				{
					return true;
				}
			}
		}
	}

	return false;
}

bool GfGameCondition::IsMapGimmick(uint32 InId)
{
	uint32 MapGimmickId = FLD_ConditionMapGimmick_MapGimmickID(InId);

	if (not MapGimmickId)
	{
		return false;
	}

	return GfDataFlags::Get(GfFlag1_MapGimmickSolved_Start, MapGimmickId);
}

bool GfGameCondition::IsNamedEnemy(uint32 InId)
{
	uint32 ArrangeId = FLD_ConditionNamed_Named(InId);

	if (not ArrangeId)
	{
		return false;
	}

	if (not GfDataEnemy::IsNamed(ArrangeId))
	{
		return false;
	}

	return GfDataEnemy::GetDefeatCount(ArrangeId) > 0;
}

GfGameCondition::GfGameCondition()
{
}

GfGameCondition::~GfGameCondition()
{
}
