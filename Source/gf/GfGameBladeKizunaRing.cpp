#include "GfGameBladeKizunaRing.h"

#include "GfBdat_BLD_CreateConfig.h"
#include "GfBdat_FLD_AchievementList.h"
#include "GfBdat_FLD_AchievementSet.h"
#include "GfDataAchievement.h"
#include "GfDataBlade.h"
#include "GfDataBladeArts.h"
#include "GfDataBladeSkill.h"
#include "GfDataDriver.h"
#include "GfDataFieldSkill.h"
#include "GfDataObjAcc.h"
#include "GfDataQuest.h"
#include "GfGameAchievement.h"
#include "GfGameCondition.h"
#include "GfGameUtil.h"
#include "GfObjCommon.h"
#include "GfQuestListAcc.h"
#include "GfQuestManager.h"
#include "GfQuestTaskUtil.h"
#include "GfQuestUtil.h"
#include "GfSaveData.h"
#include "GfSmallComPopup.h"

#include "ui/Str.h"

void GfGameBladeKizunaRing::ReleaseAchievement(uint32 InBladeId, uint32 InLine, uint32 InLevel)
{
	if (not InBladeId)
	{
		return;
	}

	GfBladeAchievementData& AchievementData = GfDataBlade::GetAchievementData(InBladeId, InLine);
	GfBladeAchievementQuestData& AchievementQuestData = AchievementData.Quests[InLevel - 1];

	AchievementQuestData.Flags |= GfBladeAchievementQuestFlag_Clear;

	if (GfDataBlade::GetAchievementReleaseLevel(InBladeId, InLine) < InLevel)
	{
		GfGameUtil::SetBladeAchievementReleaseLevel(InBladeId, InLine, InLevel);

		if (InLine == GfBladeAchievementLine_Key and GfDataBlade::GetTrustRank(InBladeId) < InLevel)
		{
			GfGameUtil::AddTrustRankForKizunaRing(InBladeId);
		}

		if (GfDataBlade::IsAchievementComplete(InBladeId))
		{
			if (GfDataBlade::GetTrustRank(InBladeId) < GfTrustRank_S)
			{
				GfGameUtil::AddTrustRankForKizunaRing(InBladeId);
			}

			GfQuestReward CompleteReward;

			if (GetCompleteReward(CompleteReward, InBladeId))
			{
				GfQuestUtil::ExecReward(CompleteReward);
			}
		}

		for (uint32 i = InLevel; i < GF_BLADE_ACHIEV_LEVEL_MAX; ++i)
		{
			GfBladeAchievementQuestData& NextAchievementQuestData = AchievementData.Quests[i];

			if (GfQuestUtil::IsOrder(NextAchievementQuestData.QuestHandle))
			{
				uint32 AchievementCount = GfDataAchievement::GetTotalCount(NextAchievementQuestData);

				if (AchievementCount != NO_INDEX)
				{
					GfDataAchievement::SetQuestCount(NextAchievementQuestData, AchievementCount);
				}
				else
				{
					GfQuestTaskUtil::SetupOrderTask(NextAchievementQuestData.QuestHandle);
				}

				break;
			}
		}

		if (InLevel < GF_BLADE_ACHIEV_LEVEL_MAX)
		{
			const GfBladeAchievementQuestData& NextAchievementQuestData = AchievementData.Quests[InLevel];

			if (GfDataAchievement::IsQuestCountComplete(NextAchievementQuestData))
			{
				GfQuestTaskUtil::UpdateTask(GfDataQuest::GetNextQuestA(NextAchievementQuestData.QuestHandle));
			}
		}
	}

	GfGameAchievement::CheckBladeActivate(InBladeId);
}

void GfGameBladeKizunaRing::OrderAchievement(uint32 InBladeId)
{
	if (not InBladeId)
	{
		return;
	}

	for (uint32 i = 0; i < GF_BLADE_ACHIEV_LINE_MAX; ++i)
	{
		GfBladeAchievementData& AchievementData = GfDataBlade::GetAchievementData(InBladeId, i);

		if (not AchievementData.SetId)
		{
			continue;
		}

		uint32 KeyReleaseLevel = GfDataBlade::GetAchievementReleaseLevel(InBladeId, GfBladeAchievementLine_Key);

		if (i == GfBladeAchievementLine_Key)
		{
			for (uint32 j = 1; j < GF_BLADE_ACHIEV_LEVEL_MAX; ++j)
			{
				GfQuestHandle QuestHandle = AchievementData.Quests[j].QuestHandle;

				if (QuestHandle and not GfQuestUtil::IsComplete(QuestHandle))
				{
					if (not GfQuestUtil::IsOrder(QuestHandle))
					{
						GfQuestManager::OpenOrder(QuestHandle, false);
					}

					break;
				}
			}
		}
		else
		{
			const GfBladeAchievementQuestData& QuestData = AchievementData.Quests[0];

			if (QuestData.QuestHandle)
			{
				if (GfQuestUtil::IsNotOrder(QuestData.QuestHandle))
				{
					GfDataBlade::SetAchievementLevel(InBladeId, i, 0);
					GfQuestManager::OpenOrder(QuestData.QuestHandle, false);
				}
			}
			else if (not QuestData.AchievementId and not (QuestData.Flags & GfBladeAchievementQuestFlag_Clear))
			{
				GfDataBlade::SetAchievementLevel(InBladeId, i, 0);
			}

			for (uint32 Level = 1; Level < GF_BLADE_ACHIEV_LEVEL_MAX; ++Level)
			{
				GfQuestHandle QuestHandle = AchievementData.Quests[Level].QuestHandle;

				if (Level >= KeyReleaseLevel or not QuestHandle)
				{
					continue;
				}

				if (GfQuestUtil::IsNotOrder(QuestHandle))
				{
					GfQuestManager::OpenOrder(QuestHandle, false);
				}
				else if (GfQuestUtil::IsComplete(QuestHandle))
				{
					GfDataBlade::SetAchievementReleaseLevel(InBladeId, i, Level + 1);
				}
			}
		}
	}
}

void GfGameBladeKizunaRing::OrderAchievement(uint32 InBladeId, uint32 InLine, uint32 InLevel)
{
	if (not InBladeId)
	{
		return;
	}

	GfBladeAchievementData& AchievementData = GfDataBlade::GetAchievementData(InBladeId, InLine);

	if (not AchievementData.SetId)
	{
		return;
	}

	if (InLine != GfBladeAchievementLine_Key and GfDataBlade::GetAchievementReleaseLevel(InBladeId, GfBladeAchievementLine_Key) < InLevel)
	{
		return;
	}

	GfQuestHandle QuestHandle = AchievementData.Quests[InLevel - 1].QuestHandle;

	if (not QuestHandle)
	{
		return;
	}

	if (InLine == GfBladeAchievementLine_Key)
	{
		if (GfQuestUtil::IsComplete(QuestHandle) or GfQuestUtil::IsOrder(QuestHandle))
		{
			return;
		}
	}
	else if (not GfQuestUtil::IsNotOrder(QuestHandle))
	{
		return;
	}

	GfQuestManager::OpenOrder(QuestHandle, false);
}

void GfGameBladeKizunaRing::RemoveAchievement(uint32 InBladeId)
{
	if (not InBladeId)
	{
		return;
	}

	for (uint32 i = 0; i < GF_BLADE_ACHIEV_LINE_MAX; ++i)
	{
		const GfBladeAchievementData& AchievementData = GfDataBlade::GetAchievementData(InBladeId, i);

		if (AchievementData.SetId)
		{
			for (uint32 j = 0; j < GF_BLADE_ACHIEV_LEVEL_MAX; ++j)
			{
				GfQuestManager::ResetQuest(AchievementData.Quests[j].QuestHandle);
			}
		}
	}
}

void GfGameBladeKizunaRing::RefreshAchievementCount(uint32 InBladeId)
{
	if (not InBladeId)
	{
		return;
	}

	for (uint32 i = 0; i < GF_BLADE_ACHIEV_LINE_MAX; ++i)
	{
		const GfBladeAchievementData& AchievementData = GfDataBlade::GetAchievementData(InBladeId, i);

		if (not AchievementData.SetId)
		{
			break;
		}

		for (uint32 j = 0; j < GF_BLADE_ACHIEV_LEVEL_MAX; ++j)
		{
			GfQuestTaskUtil::RefreshTaskParams(GfDataQuest::GetNextQuestA(AchievementData.Quests[j].QuestHandle));
		}
	}
}

void GfGameBladeKizunaRing::RefreshOrderQuestList()
{
	GfBladeIdList BladeIds;

	GfDataBlade::GetListForAchievement(BladeIds);

	for (uint32 BladeId : BladeIds)
	{
		for (uint32 i = GF_BLADE_ACHIEV_LINE_MAX; i--; )
		{
			uint32 Line = i;
			GfBladeAchievementData& AchievementData = GfDataBlade::GetAchievementData(BladeId, Line);

			if (AchievementData.SetId)
			{
				for (uint32 j = 0; j < GF_BLADE_ACHIEV_LEVEL_MAX; ++j)
				{
					uint32 Level = j + 1;
					GfBladeAchievementQuestData& QuestData = AchievementData.Quests[j];

					if (not QuestData.QuestHandle or not GfDataQuest::GetAchievementBladeId(QuestData.QuestHandle.AchievementIndex))
					{
						continue;
					}

					if (GfQuestUtil::IsOrder(QuestData.QuestHandle))
					{
						GfQuestHandle NextQuestHandle = GfDataQuest::GetNextQuestA(QuestData.QuestHandle);

						if (not GfQuestUtil::IsParent(NextQuestHandle))
						{
							GfQuestManager::AddEntryQuest(NextQuestHandle);
						}

						if (not GfQuestUtil::IsParent(QuestData.QuestHandle))
						{
							GfQuestManager::AddEntryQuest(QuestData.QuestHandle);
						}
					}
					else if (Line == GfBladeAchievementLine_Key)
					{
						if (Level == 2 and not GfQuestUtil::IsComplete(QuestData.QuestHandle))
						{
							QuestData.Flags = GfBladeAchievementQuestFlag_None;

							GfQuestManager::OpenOrder(QuestData.QuestHandle, false);
						}
					}
					else
					{
						if (not GfQuestUtil::IsComplete(QuestData.QuestHandle)
							and Level <= GfDataBlade::GetAchievementReleaseLevel(BladeId, GfBladeAchievementLine_Key)
							and GfQuestUtil::IsNotOrder(QuestData.QuestHandle))
						{
							QuestData.Flags = GfBladeAchievementQuestFlag_None;

							GfQuestManager::OpenOrder(QuestData.QuestHandle, false);

							if (Level == 1)
							{
								GfDataBlade::SetAchievementLevel(BladeId, Line, 0);
							}
						}
					}
				}
			}
		}
	}
}

GfBladeAchievementReleaseType GfGameBladeKizunaRing::GetAchievementRelease(uint32 InBladeId, uint32 InLine, uint32 InLevel)
{
	if (InLine == GfBladeAchievementLine_Key and InLevel == 1)
	{
		return GfBladeAchievementReleaseType_Default;
	}

	if (InBladeId)
	{
		const GfBladeAchievementData& AchievementData = GfDataBlade::GetAchievementData(InBladeId, InLine);

		if (not AchievementData.SetId)
		{
			return GfBladeAchievementReleaseType_Invalid;
		}

		static constexpr GfBladeAchievementReleaseType ReleaseTable[2][2][2][2] =
		{
			{
				{
					{ GfBladeAchievementReleaseType_Locked, GfBladeAchievementReleaseType_Order, },
					{ GfBladeAchievementReleaseType_Complete, GfBladeAchievementReleaseType_Invalid, },
				},
				{
					{ GfBladeAchievementReleaseType_Clear, GfBladeAchievementReleaseType_Clear, },
					{ GfBladeAchievementReleaseType_Clear, GfBladeAchievementReleaseType_Clear, },
				},
			},
			{
				{
					{ GfBladeAchievementReleaseType_Invalid, GfBladeAchievementReleaseType_Invalid, },
					{ GfBladeAchievementReleaseType_Invalid, GfBladeAchievementReleaseType_Invalid, },
				},
				{
					{ GfBladeAchievementReleaseType_Clear, GfBladeAchievementReleaseType_Invalid, },
					{ GfBladeAchievementReleaseType_Invalid, GfBladeAchievementReleaseType_Invalid, },
				},
			}
		};

		const GfBladeAchievementQuestData& AchievementQuestData = AchievementData.Quests[InLevel - 1];

		bool bOrder = GfQuestUtil::IsOrder(AchievementQuestData.QuestHandle);
		bool bComplete = GfQuestUtil::IsComplete(AchievementQuestData.QuestHandle);
		bool bClear = AchievementQuestData.Flags & GfBladeAchievementQuestFlag_Clear;
		bool bInvalid = not AchievementQuestData.QuestHandle;

		return ReleaseTable[bInvalid][bClear][bComplete][bOrder];
	}
	else
	{
		return GfBladeAchievementReleaseType_Locked;
	}
}

ui::Str GfGameBladeKizunaRing::GetAchievementResultMessage(uint32 InBladeId, uint32 InLine, uint32 InLevel)
{
	GfDataObjAcc BladeDataAcc(GfObjType_Blade, InBladeId);
	GfBladeAchievementType AchievementType;
	uint32 AchievementIndex;

	GfDataAchievement::GetType(InLine, AchievementType, AchievementIndex);

	if (AchievementType == GfBladeAchievementType_Art)
	{
		return GfDataBladeArts::GetEnhanceCaption(BladeDataAcc.GetBladeArtsId(AchievementIndex), InLevel);
	}
	else if (AchievementType == GfBladeAchievementType_Skill)
	{
		return GfDataBladeSkill::GetEnhanceCaption(BladeDataAcc.GetBladeSkillId(AchievementIndex), InLevel);
	}
	else if (AchievementType == GfBladeAchievementType_FieldSkill)
	{
		return GfDataFieldSkill::GetCaption(BladeDataAcc.GetBladeFieldSkillId(AchievementIndex));
	}

	return ui::Str();
}

uint32 GfGameBladeKizunaRing::GetAchievementIcon(uint32 InBladeId, uint32 InLine, uint32 InLevel)
{
	if (not InBladeId)
	{
		return 0;
	}

	const GfBladeAchievementData& AchievementData = GfDataBlade::GetAchievementData(InBladeId, InLine);

	if (not AchievementData.SetId)
	{
		return 0;
	}

	uint32 AchievementId = FLD_AchievementSet_AchievementID(AchievementData.SetId, InLevel - 1);

	if (not AchievementId)
	{
		return 0;
	}

	return FLD_AchievementList_Icon(AchievementId);
}

uint32 GfGameBladeKizunaRing::GetAchievementCategory(uint32 InBladeId, uint32 InLine, uint32 InLevel)
{
	if (not InBladeId)
	{
		return 0;
	}

	const GfBladeAchievementData& AchievementData = GfDataBlade::GetAchievementData(InBladeId, InLine);

	if (not AchievementData.SetId)
	{
		return 0;
	}

	uint32 AchievementId = FLD_AchievementSet_AchievementID(AchievementData.SetId, InLevel - 1);

	if (not AchievementId)
	{
		return 0;
	}

	return FLD_AchievementList_Category(AchievementId);
}

uint32 GfGameBladeKizunaRing::GetAchievementVoiceCategory(uint32 InBladeId, uint32 InLine, uint32 InLevel)
{
	if (not InBladeId)
	{
		return 0;
	}

	const GfBladeAchievementData& AchievementData = GfDataBlade::GetAchievementData(InBladeId, InLine);

	if (not AchievementData.SetId)
	{
		return 0;
	}

	uint32 AchievementId = FLD_AchievementSet_AchievementID(AchievementData.SetId, InLevel - 1);

	if (not AchievementId)
	{
		return 0;
	}

	return FLD_AchievementList_VoiceCategory(AchievementId);
}

uint32 GfGameBladeKizunaRing::GetAchievementDifficulty(uint32 InBladeId, uint32 InLine, uint32 InLevel)
{
	if (not InBladeId)
	{
		return 0;
	}

	const GfBladeAchievementData& AchievementData = GfDataBlade::GetAchievementData(InBladeId, InLine);

	if (not AchievementData.SetId)
	{
		return 0;
	}

	uint32 AchievementId = FLD_AchievementSet_AchievementID(AchievementData.SetId, InLevel - 1);

	if (not AchievementId)
	{
		return 0;
	}

	return FLD_AchievementList_Difficulty(AchievementId);
}

uint32 GfGameBladeKizunaRing::GetAchievementQuest(uint32 InBladeId, uint32 InLine, uint32 InLevel)
{
	if (not InBladeId)
	{
		return 0;
	}

	const GfBladeAchievementData& AchievementData = GfDataBlade::GetAchievementData(InBladeId, InLine);

	if (not AchievementData.SetId)
	{
		return 0;
	}

	uint32 AchievementId = FLD_AchievementSet_AchievementID(AchievementData.SetId, InLevel - 1);

	if (not AchievementId)
	{
		return 0;
	}

	return FLD_AchievementList_Task(AchievementId);
}

uint32 GfGameBladeKizunaRing::GetAchievementSetCategory(uint32 InBladeId, uint32 InLine)
{
	if (not InBladeId)
	{
		return 0;
	}

	const GfBladeAchievementData& AchievementData = GfDataBlade::GetAchievementData(InBladeId, InLine);

	if (not AchievementData.SetId)
	{
		return 0;
	}

	return FLD_AchievementSet_Category(AchievementData.SetId);
}

uint32 GfGameBladeKizunaRing::GetAchievementSetAbilityLevel(uint32 InBladeId, uint32 InLine)
{
	if (not InBladeId)
	{
		return 0;
	}

	const GfBladeAchievementData& AchievementData = GfDataBlade::GetAchievementData(InBladeId, InLine);

	if (not AchievementData.SetId)
	{
		return 0;
	}

	return FLD_AchievementSet_AbilityLevel(AchievementData.SetId);
}

uint32 GfGameBladeKizunaRing::GetSkillLevel(uint32 InBladeId, uint32 InLine, uint32 InLevel)
{
	const GfBladeAchievementData& AchievementData = GfDataBlade::GetAchievementData(InBladeId, InLine);
	uint32 Level = 0;

	for (uint32 i = 0; i < InLevel; ++i)
	{
		const GfBladeAchievementQuestData& AchievementQuestData = AchievementData.Quests[i];

		if (AchievementQuestData.QuestHandle or (AchievementQuestData.Level == 1 and AchievementQuestData.Flags & GfBladeAchievementQuestFlag_Clear))
		{
			Level++;
		}
	}

	return Level;
}

bool GfGameBladeKizunaRing::IsDispConditionOk(uint32 InBladeId, uint32 InLine, uint32 InLevel)
{
	const GfBladeAchievementData& AchievementData = GfDataBlade::GetAchievementData(InBladeId, InLine);
	const GfBladeAchievementQuestData& AchievementQuestData = AchievementData.Quests[InLevel - 1];

	if (not AchievementQuestData.QuestHandle)
	{
		return true;
	}

	uint16 PurposeId = GfDataQuest::GetPurposeId(GfDataQuest::GetNextQuestA(AchievementQuestData.QuestHandle));
	uint16 ConditionId = GfQuestListAcc::GetTaskConditionId(PurposeId, 0);

	return not ConditionId or GfGameCondition::IsCondition(ConditionId);
}

bool GfGameBladeKizunaRing::IsCompleteLevel(uint32 InBladeId, uint32 InLine, uint32 InLevel)
{
	if (not InBladeId or GfDataBlade::IsActivateUnuse(InBladeId) or GfDataBlade::IsUnselect(InBladeId))
	{
		return false;
	}

	uint32 DriverId = GfDataBlade::GetDriverId(InBladeId);

	if (DriverId and GfDataDriver::IsActivateUnuse(DriverId))
	{
		return false;
	}

	const GfBladeAchievementData& AchievementData = GfDataBlade::GetAchievementData(InBladeId, InLine);

	if (not AchievementData.SetId)
	{
		return false;
	}

	if (not IsDispConditionOk(InBladeId, InLine, InLevel))
	{
		return false;
	}

	for (uint32 i = 1; i < InLevel; ++i)
	{
		const GfBladeAchievementQuestData& AchievementQuestData = AchievementData.Quests[i - 1];

		if (AchievementQuestData.QuestHandle and not (AchievementQuestData.Flags & GfBladeAchievementQuestFlag_Clear))
		{
			if (GfQuestUtil::IsOrder(AchievementQuestData.QuestHandle) or GfQuestUtil::IsNotOrder(AchievementQuestData.QuestHandle))
			{
				return false;
			}
		}
	}

	return true;
}

bool GfGameBladeKizunaRing::IsCompleteLevel(const GfBladeAchievementQuestData& InAchievementQuestData)
{
	return IsCompleteLevel(InAchievementQuestData.BladeId, InAchievementQuestData.Line, InAchievementQuestData.Level);
}

void GfGameBladeKizunaRing::CompleteQuest(GfQuestHandle InQuestHandle)
{
	if (GfBladeAchievementQuestData* AchievementQuestData = GfDataQuest::GetAchievementQuestData(InQuestHandle))
	{
		GfSmallComPopup::CreateAchievement(AchievementQuestData->BladeId, AchievementQuestData->Line, AchievementQuestData->Level);
	}
}

bool GfGameBladeKizunaRing::GetCompleteReward(GfQuestReward& OutReward, uint32 InBladeId)
{
	uint32 Rank = GfDataBlade::GetRank(InBladeId);
	uint32 ConfigId = GfBladeCreateConfigId_KizunaRingCompleteReward + (Rank * 4) + mm::ThreadRand::IntExc(4);
	uint32 RewardId = BLD_CreateConfig_Value(ConfigId);

	if (not RewardId)
	{
		return false;
	}

	if (not GfQuestUtil::GetReward(OutReward, RewardId, false))
	{
		return false;
	}

	OutReward.BladeId = InBladeId;

	return true;
}

GfGameBladeKizunaRing::GfGameBladeKizunaRing()
{
}

GfGameBladeKizunaRing::~GfGameBladeKizunaRing()
{
}
