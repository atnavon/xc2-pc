#include "GfGameAchievement.h"

#include "GfDataAchievement.h"
#include "GfDataBlade.h"
#include "GfDataDriver.h"
#include "GfDataItem.h"
#include "GfDataNpc.h"
#include "GfItemCommon.h"
#include "GfMercenariesCommon.h"
#include "GfMomoManager.h"
#include "GfQuestManager.h"
#include "GfQuestTaskUtil.h"
#include "GfQuestUtil.h"
#include "GfSaveData.h"
#include "GfSmallComAchievement.h"

#include "mm/InlineVector.h"

void GfGameAchievement::Update(const fw::UpdateInfo& InUpdateInfo)
{
}

void GfGameAchievement::Event_ItemAdd(uint32 InItemId, int32 InCount)
{
	CheckItem(InItemId, InCount);
}

void GfGameAchievement::Event_MercenariesMissionState(uint32 InMissionId, GfMercenariesMissionState InState, GfMercenariesMissionState InPrevState)
{
	if (InState == GfMercenariesMissionState_Complete)
	{
		GfQuestManager::CheckTaskAll();
	}
}

void GfGameAchievement::Event_BladeActivate(uint32 InBladeId, GfActivateType InPrevType, GfActivateType InType)
{
	if (not mm::OneOf(InType, GfActivateType_Unuse, InPrevType))
	{
		CheckBladeActivate(InBladeId);
	}
}

void GfGameAchievement::IncreaseAchievement(uint32 InStatsId, int32 InCount)
{
	GfBladeIdList BladeIds;

	GfDataBlade::GetListPartyAll(BladeIds);

	for (uint32 i = 0; i < BladeIds.GetSize(); ++i)
	{
		if (GfDataDriver::IsActivateUnuse(GfDataBlade::GetDriverId(BladeIds[i])))
		{
			BladeIds.RemoveAt(i);
			i--;
		}
	}

	IncreaseAchievementWithBlade(InStatsId, InCount, BladeIds);

	GfQuestTaskUtil::IncreaseTaskAchievementStats(InStatsId, InCount);
}

void GfGameAchievement::IncreaseAchievementWithBlade(uint32 InStatsId, int32 InCount, const GfBladeIdList& InBladeIds)
{
	GfBladeIdList BladeIds = InBladeIds;

	if (mm::Math::IsWithin(InStatsId, GfStatsId_CollectTotal, GfStatsId_Pouch))
	{
		GfMomoManager::AddOtherBladeId(BladeIds);
	}

	for (uint32 BladeId : BladeIds)
	{
		for (uint32 i = 0; i < GF_BLADE_ACHIEV_LINE_MAX; ++i)
		{
			GfBladeAchievementData& AchievementData = GfDataBlade::GetAchievementData(BladeId, i);
			uint32 Level = NO_INDEX;

			for (uint32 j = 0; j < GF_BLADE_ACHIEV_LEVEL_MAX; ++j)
			{
				const GfBladeAchievementQuestData& AchievementQuestData = AchievementData.Quests[j];

				if (AchievementQuestData.QuestHandle)
				{
					if (not GfQuestUtil::IsComplete(AchievementQuestData.QuestHandle))
					{
						Level = j;

						break;
					}
					else if (not (AchievementQuestData.Flags & GfBladeAchievementQuestFlag_Clear))
					{
						break;
					}
				}
			}

			if (Level == NO_INDEX)
			{
				continue;
			}

			GfBladeAchievementQuestData& AchievementQuestData = AchievementData.Quests[Level];

			if (GfQuestUtil::IsOrder(AchievementQuestData.QuestHandle) and AchievementQuestData.StatsId == InStatsId)
			{
				uint32 AddCount;
				uint32 SetCount;

				GfDataAchievement::GetAddCount(AddCount, SetCount, InStatsId, InCount, AchievementQuestData.QuestCount, AchievementQuestData.QuestMax);

				if (AddCount or SetCount == 0)
				{
					GfDataAchievement::IncreaseQuestCount(AchievementQuestData, AddCount);
					GfQuestManager::EventOrderQuest(AchievementQuestData.QuestHandle);
				}
				else if (SetCount > AchievementQuestData.QuestCount)
				{
					GfDataAchievement::SetQuestCount(AchievementQuestData, SetCount);
				}
			}
		}
	}
}

bool GfGameAchievement::GetBladeByAchievementSet(GfBladeIdList& OutBladeIds, uint32 InSetId)
{
	if (not InSetId)
	{
		return false;
	}

	for (uint32 i = GfBladeId_Homura; i <= GfBladeId_Tsuki; ++i)
	{
		if (IsBladeAchievementSet(i, InSetId))
		{
			OutBladeIds.Add(i);
		}
	}

	static uint16 ExtraBladeIds[] =
	{
		GfBladeId_Yoshitsune,
		GfBladeId_Benkei,
		GfBladeId_Satahiko,
		GfBladeId_Kamui,
		GfBladeId_Ragou,
		GfBladeId_Ootsuchi,
		GfBladeId_Zantetsu,
		GfBladeId_Kubira_Powered,
		GfBladeId_T_Elos,
		GfBladeId_Hanabuster,
		GfBladeId_Shulk,
		GfBladeId_Fiorung,
		GfBladeId_Kamuya,
		GfBladeId_Hibana,
		GfBladeId_Elma,
		GfBladeId_Momo,
	};

	for (uint16 BladeId : ExtraBladeIds)
	{
		if (IsBladeAchievementSet(BladeId, InSetId))
		{
			OutBladeIds.Add(BladeId);
		}
	}

	for (uint32 i = GfDataBlade::GetPartyCommonBladeIdStart(); i < GfDataBlade::GetPartyCommonBladeIdEnd(); ++i)
	{
		if (not GfDataBlade::IsActivateUnuse(i) and IsBladeAchievementSet(i, InSetId))
		{
			OutBladeIds.Add(i);
		}
	}

	return not OutBladeIds.IsEmpty();
}

bool GfGameAchievement::IsBladeAchievementSet(uint32 InBladeId, uint32 InSetId)
{
	if (GfDataBlade::IsDummyBlade(InBladeId))
	{
		return false;
	}

	for (uint32 i = 0; i < GF_BLADE_ACHIEV_LINE_MAX; ++i)
	{
		if (GfDataBlade::GetAchievementData(InBladeId, i).SetId == InSetId)
		{
			return true;
		}
	}

	return false;
}

void GfGameAchievement::CheckItem(uint32 InItemId, int32 InCount)
{
	if (not InItemId or InCount < 1)
	{
		return;
	}

	switch (GfDataItem::GetItemType(InItemId))
	{
		case GfItemType_CoreCrystal:
		{
			GfSmallComAchievement::CreateCrystal();

			break;
		}
		case GfItemType_Treasure:
		{
			if (GfDataItem::GetCategory(InItemId) == GfItemCategory_Treasure)
			{
				GfSmallComAchievement::AddTotalCount(GfStatsId_TreasureTotal, InCount);

				IncreaseAchievement(GfStatsId_TreasureTotal, InCount);
				IncreaseAchievement(GfStatsId_Treasure, InCount);
			}

			break;
		}
		case GfItemType_Collection:
		{
			uint32 Category = GfDataItem::GetCategory(InItemId);

			if (mm::Math::IsWithin(Category, GfItemCategory_CollectionTree, GfItemCategory_CollectionMechanical))
			{
				GfSmallComAchievement::AddTotalCount(GfStatsId_CollectTotal, InCount);

				IncreaseAchievement(GfStatsId_CollectTotal, InCount);
				IncreaseAchievement(GfStatsId_CollectTree + (Category - GfItemCategory_CollectionTree), InCount);
			}

			break;
		}
	}
}

void GfGameAchievement::CheckTalk(uint32 InNpcId, GfObjHandle InNpcObjHandle)
{
	if (This->LastTalkNpcObjHandle == InNpcObjHandle)
	{
		return;
	}

	This->LastTalkNpcObjHandle = InNpcObjHandle;

	GfSmallComAchievement::Create(GfStatsId_Talk, 1);
	GfSmallComAchievement::CreateTotal(GfStatsId_TalkTotal, 1);

	if (GfDataNpc::IsValidId(InNpcId))
	{
		switch (GfDataNpc::GetRoots(InNpcId))
		{
			case 1:
				GfSmallComAchievement::CreatePartyBladeAll(GfStatsId_TalkSuperbia, 1);
				break;
			case 2:
				GfSmallComAchievement::CreatePartyBladeAll(GfStatsId_TalkInvidia, 1);
				break;
			case 3:
				GfSmallComAchievement::CreatePartyBladeAll(GfStatsId_TalkArcadia, 1);
				break;
			case 4:
				GfSmallComAchievement::CreatePartyBladeAll(GfStatsId_TalkNopon, 1);
				break;
			case 5:
				GfSmallComAchievement::CreatePartyBladeAll(GfStatsId_TalkGula, 1);
				break;
			case 6:
				GfSmallComAchievement::CreatePartyBladeAll(GfStatsId_TalkLuxuria, 1);
				break;
		}
	}

	switch (GfDataNpc::GetGender(InNpcId))
	{
		case GfGender_Male:
			GfSmallComAchievement::CreatePartyBladeAll(GfStatsId_TalkMale, 1);
			break;
		case GfGender_Female:
			GfSmallComAchievement::CreatePartyBladeAll(GfStatsId_TalkFemale, 1);
			break;
	}
}

void GfGameAchievement::CheckBuyItemFromShop(uint32 InItemId, uint32 InCount, uint32 InShopId, uint32 InMoney)
{
	GfSmallComAchievement::CreateTotal(GfStatsId_Buy, InCount);
	GfSmallComAchievement::CreateTotal(GfStatsId_BuyGold, InMoney);
}

void GfGameAchievement::CheckSellItemFromShop(uint32 InItemId, uint32 InCount, uint32 InShopId, uint32 InMoney)
{
	GfSmallComAchievement::CreateTotal(GfStatsId_Sell, InCount);
	GfSmallComAchievement::CreateTotal(GfStatsId_SellGold, InMoney);
}

void GfGameAchievement::CheckBladeActivate(uint32 InBladeId)
{
	GfBladeAchievementCounts BladeCounts = GfDataAchievement::GetBladeCounts(InBladeId);

	GfSmallComAchievement::CreatePartyBladeAll(GfStatsId_Blade, BladeCounts.All);
	GfSmallComAchievement::CreatePartyBladeAll(GfStatsId_BladeMale, BladeCounts.Male);
	GfSmallComAchievement::CreatePartyBladeAll(GfStatsId_BladeFemale, BladeCounts.Female);
	GfSmallComAchievement::CreatePartyBladeAll(GfStatsId_BladeAnimal, BladeCounts.Animal);
	GfSmallComAchievement::CreatePartyBladeAll(GfStatsId_BladeAxe, BladeCounts.Axe);
	GfSmallComAchievement::CreatePartyBladeAll(GfStatsId_BladeLance, BladeCounts.Lance);
	GfSmallComAchievement::CreatePartyBladeAll(GfStatsId_BladeEtherCannon, BladeCounts.EtherCannon);
	GfSmallComAchievement::CreatePartyBladeAll(GfStatsId_BladeHammer, BladeCounts.Hammer);
	GfSmallComAchievement::CreatePartyBladeAll(GfStatsId_BladeKatana, BladeCounts.Katana);
	GfSmallComAchievement::CreatePartyBladeAll(GfStatsId_BladeBall, BladeCounts.Ball);
	GfSmallComAchievement::CreatePartyBladeAll(GfStatsId_BladeKnuckleClaws, BladeCounts.KnuckleClaws);
}

GfGameAchievement::GfGameAchievement()
{
}

GfGameAchievement::~GfGameAchievement()
{
}
