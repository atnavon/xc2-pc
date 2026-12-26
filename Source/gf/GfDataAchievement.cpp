#include "GfDataAchievement.h"

#include "GfDataBlade.h"
#include "GfDataFlags.h"
#include "GfDataQuest.h"
#include "GfDataUtil.h"
#include "GfItemUtil.h"
#include "GfQuestTaskUtil.h"
#include "GfSaveData.h"

#include "mm/InlineVector.h"

bool GfDataAchievement::GetType(uint32 InLine, GfBladeAchievementType& OutType, uint32& OutIndex)
{
	if (InLine <= GfBladeAchievementLine_Arts3)
	{
		OutType = GfBladeAchievementType_Art;
		OutIndex = InLine - GfBladeAchievementLine_Arts1;

		return true;
	}
	else if (InLine <= GfBladeAchievementLine_Skill3)
	{
		OutType = GfBladeAchievementType_Skill;
		OutIndex = InLine - GfBladeAchievementLine_Skill1;

		return true;
	}
	else if (InLine <= GfBladeAchievementLine_FieldSkill3)
	{
		OutType = GfBladeAchievementType_FieldSkill;
		OutIndex = InLine - GfBladeAchievementLine_FieldSkill1;

		return true;
	}
	else if (InLine == GfBladeAchievementLine_Key)
	{
		OutType = GfBladeAchievementType_Key;
		OutIndex = 0;

		return true;
	}
	else
	{
		return false;
	}
}

void GfDataAchievement::SetTaskComplete(GfBladeAchievementQuestData& InQuestData, bool bInParent, bool bInComplete)
{
	if (bInParent)
	{
		mm::Flag::Set(InQuestData.Flags, GfBladeAchievementQuestFlag_ParentQuestComplete, bInComplete);
	}
	else
	{
		mm::Flag::Set(InQuestData.Flags, GfBladeAchievementQuestFlag_ChildQuestComplete, bInComplete);
	}
}

void GfDataAchievement::SetQuestCountComplete(GfBladeAchievementQuestData& InQuestData)
{
	if (InQuestData.QuestCount < InQuestData.QuestMax)
	{
		InQuestData.QuestCount = InQuestData.QuestMax;
	}
}

void GfDataAchievement::ResetQuestCount(GfBladeAchievementQuestData& InQuestData)
{
	InQuestData.QuestCount = 0;
}

bool GfDataAchievement::SetQuestCount(GfBladeAchievementQuestData& InQuestData, uint32 InQuestCount)
{
	uint32 PrevQuestCount = InQuestData.QuestCount;

	InQuestData.QuestCount = mm::Math::Min(InQuestCount, InQuestData.QuestMax);

	if (InQuestData.QuestCount == InQuestData.QuestMax)
	{
		SetQuestCountComplete(InQuestData);
	}

	return InQuestData.QuestCount > PrevQuestCount;
}

bool GfDataAchievement::IncreaseQuestCount(GfBladeAchievementQuestData& InQuestData, uint32 InAmount)
{
	if (InAmount == 0)
	{
		return false;
	}

	if (InQuestData.QuestCount == InQuestData.QuestMax)
	{
		return false;
	}

	SetQuestCount(InQuestData, InQuestData.QuestCount + mm::Math::Min(InAmount, InQuestData.QuestMax - InQuestData.QuestCount));

	return true;
}

bool GfDataAchievement::DecreaseQuestCount(GfBladeAchievementQuestData& InQuestData, uint32 InAmount)
{
	if (InAmount == 0)
	{
		return false;
	}

	if (InQuestData.QuestCount == 0)
	{
		return false;
	}

	SetQuestCount(InQuestData, InQuestData.QuestCount - mm::Math::Min(InAmount, InQuestData.QuestCount));

	return true;
}

uint32 GfDataAchievement::GetQuestCount(const GfBladeAchievementQuestData& InQuestData)
{
	return InQuestData.QuestCount;
}

uint32 GfDataAchievement::GetQuestMax(const GfBladeAchievementQuestData& InQuestData)
{
	return InQuestData.QuestMax;
}

bool GfDataAchievement::IsQuestCountComplete(const GfBladeAchievementQuestData& InQuestData)
{
	return InQuestData.QuestMax and InQuestData.QuestCount >= InQuestData.QuestMax;
}

uint32 GfDataAchievement::GetTotalFlag8Index(uint32 InStatsId)
{
	if (mm::Math::IsWithin(InStatsId, GfStatsId_BattleChallengeCountTotal1, GfStatsId_BattleChallengeCountTotal24)
		or mm::Math::IsWithin(InStatsId, GfStatsId_BattleChallengeCountTotal25, GfStatsId_BattleChallengeCountTotal27))
	{
		return InStatsId - GfStatsId_BattleChallengeCountTotal1;
	}

	return NO_INDEX;
}

uint32 GfDataAchievement::GetTotalFlag32Index(uint32 InStatsId)
{
	static constexpr uint32 FlagIndexTable[]
	{
		GfStatsId_BladeCreateTotal,
		GfStatsId_GoldGetTotal,
		GfStatsId_WalkTotal,
		GfStatsId_SwimTotal,
		GfStatsId_KillEnemyTotal,
		GfStatsId_CriticalHitTotal,
		GfStatsId_CriticalAttackTotal,
		GfStatsId_KizunaTotal,
		GfStatsId_FightComboTotal,
		GfStatsId_FightComboFinishTotal,
		GfStatsId_ElementalComboTotal,
		GfStatsId_ElementalComboFinishTotal,
		GfStatsId_ChainAttackTotal,
		GfStatsId_ButtonChallengeTotal,
		GfStatsId_HelpTotal,
		GfStatsId_PotionTotal,
		GfStatsId_AvoidTotal,
		GfStatsId_GuardTotal,
		GfStatsId_ChangeTotal,
		GfStatsId_DamageAddTotal,
		GfStatsId_DamageTotal,
		GfStatsId_DamageMaxTotal,
		GfStatsId_RecoverTotal,
		GfStatsId_DiscoverLandmark,
		GfStatsId_DiscoverLocation,
		GfStatsId_DiscoverUnexplored,
		GfStatsId_TalkTotal,
		GfStatsId_Jump,
		GfStatsId_Salvage,
		GfStatsId_TalkFirst,
		GfStatsId_MissionClear,
		GfStatsId_Buy,
		GfStatsId_Sell,
		GfStatsId_CollectTotal,
		GfStatsId_TreasureTotal,
		GfStatsId_Pouch,
		GfStatsId_QuestClear,
		GfStatsId_BuyGold,
		GfStatsId_SellGold,
		GfStatsId_SalvageShop,
		GfStatsId_BuySalvage,
		GfStatsId_Stay,
		GfStatsId_Box,
		GfStatsId_BattleTotal,
		GfStatsId_CollectGetTotal,
		GfStatsId_BattleWadatsumi,
		GfStatsId_BattleMikumari,
		GfStatsId_BattleSeori,
		GfStatsId_BattleMusubi,
		GfStatsId_RinneGold,
		GfStatsId_CookHomura,
		GfStatsId_CookYuuou,
		GfStatsId_CookMusubi,
		GfStatsId_CookMei,
		GfStatsId_CookTsuki,
		GfStatsId_KizunatalkTotal,
		GfStatsId_BattleChallengeCubeTotal,
		GfStatsId_BattleChallengeTotal,
	};

	for (uint32 i = 0; i < mm::CountOf(FlagIndexTable); ++i)
	{
		if (FlagIndexTable[i] == InStatsId)
		{
			return i;
		}
	}

	return NO_INDEX;
}

void GfDataAchievement::SetupTotalCount(GfBladeAchievementQuestData& InQuestData)
{
	if (GetTotalFlag8Index(InQuestData.StatsId) != NO_INDEX or GetTotalFlag32Index(InQuestData.StatsId) != NO_INDEX)
	{
		uint32 TotalCount = GetTotalCount(InQuestData.StatsId);

		if (TotalCount != 0 and InQuestData.QuestCount == 0)
		{
			SetQuestCount(InQuestData, TotalCount);
		}
	}
}

void GfDataAchievement::AddTotalCount(uint32 InStatsId, int32 InCount)
{
	uint32 Flag8Index = GetTotalFlag8Index(InStatsId);

	if (Flag8Index != NO_INDEX)
	{
		GfDataFlags::Add(GfFlag8_AchievementTotal_Start, Flag8Index, InCount);
	}
	else
	{
		uint32 Flag32Index = GetTotalFlag32Index(InStatsId);

		if (Flag32Index != NO_INDEX)
		{
			GfDataFlags::Add(GfFlag32_AchievementTotal_Start, Flag32Index, InCount);
		}
	}
}

void GfDataAchievement::ClearTotalCount(uint32 InStatsId)
{
	uint32 Flag8Index = GetTotalFlag8Index(InStatsId);

	if (Flag8Index != NO_INDEX)
	{
		GfDataFlags::Set(GfFlag8_AchievementTotal_Start, Flag8Index, 0);
	}
	else
	{
		uint32 Flag32Index = GetTotalFlag32Index(InStatsId);

		if (Flag32Index != NO_INDEX)
		{
			GfDataFlags::Set(GfFlag32_AchievementTotal_Start, Flag32Index, 0);
		}
	}
}

uint32 GfDataAchievement::GetTotalCount(uint32 InStatsId)
{
	uint32 Flag8Index = GetTotalFlag8Index(InStatsId);

	if (Flag8Index != NO_INDEX)
	{
		return GfDataFlags::Get(GfFlag8_AchievementTotal_Start, Flag8Index);
	}
	else
	{
		uint32 Flag32Index = GetTotalFlag32Index(InStatsId);

		if (Flag32Index != NO_INDEX)
		{
			return GfDataFlags::Get(GfFlag32_AchievementTotal_Start, Flag32Index);
		}
	}

	return 0;
}

void GfDataAchievement::GetAddCount(uint32& OutAddCount, uint32& OutSetCount, uint32 InStatsId, uint32 InCount, uint32 InCountPrev, uint32 InCountMax)
{
	OutSetCount = 0;
	OutAddCount = 0;

	if (GfDataAchievement::GetTotalFlag8Index(InStatsId) != NO_INDEX or GfDataAchievement::GetTotalFlag32Index(InStatsId) != NO_INDEX)
	{
		OutSetCount = GetTotalCount(InStatsId);

		if (OutSetCount >= InCountMax)
		{
			OutAddCount = InCountMax;
		}
	}
	else
	{
		switch (InStatsId)
		{
			case GfStatsId_Dive:
			case GfStatsId_Blade:
			case GfStatsId_BladeMale:
			case GfStatsId_BladeFemale:
			case GfStatsId_BladeAnimal:
			case GfStatsId_BladeAxe:
			case GfStatsId_BladeLance:
			case GfStatsId_BladeEtherCannon:
			case GfStatsId_BladeHammer:
			case GfStatsId_BladeKatana:
			case GfStatsId_BladeBall:
			case GfStatsId_BladeKnuckleClaws:
			case GfStatsId_Score:
			case GfStatsId_DamageMax:
			case GfStatsId_BattleChallengeCube:
			{
				OutSetCount = InCount;

				if (OutSetCount >= InCountMax)
				{
					OutAddCount = InCountMax;
				}

				if (InCount > InCountPrev)
				{
					OutAddCount = InCount - InCountPrev;
				}

				break;
			}
			case GfStatsId_Gold:
			{
				OutSetCount = GfDataUtil::GetMoney();

				if (OutSetCount >= InCountMax)
				{
					OutAddCount = InCountMax;
				}

				break;
			}
			case GfStatsId_Crystal:
			{
				OutSetCount = GfItemUtil::GetBoxItemCountByType(GfItemType_CoreCrystal);

				if (OutSetCount >= InCountMax)
				{
					OutAddCount = InCountMax;
				}

				break;
			}
			default:
			{
				OutAddCount = InCount;

				break;
			}
		}
	}
}

bool GfDataAchievement::IsAddAchievementBonusCount(const GfBladeAchievementQuestData& InQuestData)
{
	static constexpr GfStatsId StatsIds[] =
	{
		GfStatsId_CollectTree,
		GfStatsId_CollectFlower,
		GfStatsId_CollectVegetable,
		GfStatsId_CollectInsect,
		GfStatsId_CollectFish,
		GfStatsId_CollectOre,
		GfStatsId_CollectEnemyDrop,
		GfStatsId_CollectMechanical,
		GfStatsId_Treasure,
		GfStatsId_Crystal,
		GfStatsId_TalkGula,
		GfStatsId_TalkInvidia,
		GfStatsId_TalkSuperbia,
		GfStatsId_TalkArcadia,
		GfStatsId_TalkLuxuria,
		GfStatsId_TalkNopon,
		GfStatsId_TalkMale,
		GfStatsId_TalkFemale,
		GfStatsId_BladeCreate,
		GfStatsId_GoldGet,
		GfStatsId_Walk,
		GfStatsId_Swim,
		GfStatsId_CollectGet,
		GfStatsId_Score,
		GfStatsId_BladeArts1,
		GfStatsId_BladeArts2,
		GfStatsId_BladeArts3,
		GfStatsId_BladeArtsAll,
		GfStatsId_BladeSupportArts,
		GfStatsId_KillEnemy,
		GfStatsId_Battle,
		GfStatsId_BattleMale,
		GfStatsId_BattleFemale,
		GfStatsId_BattleHumanoid,
		GfStatsId_BattleAxe,
		GfStatsId_BattleLance,
		GfStatsId_BattleEtherCannon,
		GfStatsId_BattleHammer,
		GfStatsId_BattleKatana,
		GfStatsId_BattleBall,
		GfStatsId_BattleKnuckleClaws,
		GfStatsId_BattleHomura,
		GfStatsId_BattleWadatsumi,
		GfStatsId_BattleMikumari,
		GfStatsId_BattleSeori,
		GfStatsId_BattleMusubi,
		GfStatsId_CriticalHit,
		GfStatsId_CriticalAttack,
		GfStatsId_Kizuna,
		GfStatsId_FightCombo,
		GfStatsId_FightComboFinish,
		GfStatsId_ElementalCombo,
		GfStatsId_ElementalComboFinish,
		GfStatsId_ChainAttack,
		GfStatsId_ButtonChallenge,
		GfStatsId_Help,
		GfStatsId_Potion,
		GfStatsId_Avoid,
		GfStatsId_Guard,
		GfStatsId_Change,
		GfStatsId_DamageAdd,
		GfStatsId_Damage,
		GfStatsId_Recover,
		GfStatsId_BackAttack,
	};

	for (GfStatsId StatsId : StatsIds)
	{
		if (InQuestData.StatsId == StatsId)
		{
			return true;
		}
	}

	GfQuestTaskInfo TaskInfo = GfQuestTaskUtil::GetInfo(GfDataQuest::GetNextQuestA(InQuestData.QuestHandle));

	if (mm::OneOf(TaskInfo.TaskType, GfQuestTaskType_Battle, GfQuestTaskType_UseItem, GfQuestTaskType_Talk, GfQuestTaskType_FieldSkill))
	{
		return true;
	}

	return false;
}

GfBladeAchievementCounts GfDataAchievement::GetBladeCounts(uint32 InExcludeBladeId)
{
	GfBladeIdList BladeIds;

	GfDataBlade::GetListPartyForm(BladeIds);
	GfDataBlade::GetListReserve(BladeIds);

	BladeIds.Remove(InExcludeBladeId);

	GfBladeAchievementCounts BladeCounts;

	BladeCounts.All = BladeIds.GetSize();

	for (uint32 BladeId : BladeIds)
	{
		switch (GfDataBlade::GetGender(BladeId))
		{
			case GfGender_Male:
				BladeCounts.Male++;
				break;
			case GfGender_Female:
				BladeCounts.Female++;
				break;
		}

		if (GfDataBlade::GetRace(BladeId) == GfRace_Animal)
		{
			BladeCounts.Animal++;
		}

		switch (GfDataBlade::GetWeaponTypeId(BladeId))
		{
			case GfWeaponTypeId_Axe:
				BladeCounts.Axe++;
				break;
			case GfWeaponTypeId_Lance:
				BladeCounts.Lance++;
				break;
			case GfWeaponTypeId_EtherCannon:
				BladeCounts.EtherCannon++;
				break;
			case GfWeaponTypeId_Hammer:
				BladeCounts.Hammer++;
				break;
			case GfWeaponTypeId_Katana:
				BladeCounts.Katana++;
				break;
			case GfWeaponTypeId_Ball:
				BladeCounts.Ball++;
				break;
			case GfWeaponTypeId_KnuckleClaws:
				BladeCounts.KnuckleClaws++;
				break;
		}
	}

	return BladeCounts;
}

uint32 GfDataAchievement::GetTotalCount(const GfBladeAchievementQuestData& InQuestData)
{
	if (GfDataAchievement::GetTotalFlag8Index(InQuestData.StatsId) != NO_INDEX or GfDataAchievement::GetTotalFlag32Index(InQuestData.StatsId) != NO_INDEX)
	{
		return GfDataAchievement::GetTotalCount(InQuestData.StatsId);
	}
	else
	{
		GfBladeAchievementCounts BladeCounts = GetBladeCounts(InQuestData.BladeId);

		switch (InQuestData.StatsId)
		{
			case GfStatsId_Blade:
				return BladeCounts.All;
			case GfStatsId_BladeMale:
				return BladeCounts.Male;
			case GfStatsId_BladeFemale:
				return BladeCounts.Female;
			case GfStatsId_BladeAnimal:
				return BladeCounts.Animal;
			case GfStatsId_BladeAxe:
				return BladeCounts.Axe;
			case GfStatsId_BladeLance:
				return BladeCounts.Lance;
			case GfStatsId_BladeEtherCannon:
				return BladeCounts.EtherCannon;
			case GfStatsId_BladeHammer:
				return BladeCounts.Hammer;
			case GfStatsId_BladeKatana:
				return BladeCounts.Katana;
			case GfStatsId_BladeBall:
				return BladeCounts.Ball;
			case GfStatsId_BladeKnuckleClaws:
				return BladeCounts.KnuckleClaws;
			case GfStatsId_Gold:
				return GfDataUtil::GetMoney();
			case GfStatsId_Crystal:
				return GfItemUtil::GetBoxItemCountByType(GfItemType_CoreCrystal);
		}

		return NO_INDEX;
	}
}
