#include "GfMenuItemList.h"

#include "GfBdat_BTL_Enhance.h"
#include "GfBdat_BTL_EnhanceEff.h"
#include "GfBdat_ITM_BoosterList.h"
#include "GfBdat_ITM_CollectionList.h"
#include "GfBdat_ITM_FavoriteList.h"
#include "GfBdat_ITM_HanaArtsEnh.h"
#include "GfBdat_ITM_HanaAssist.h"
#include "GfBdat_ITM_HanaNArtsSet.h"
#include "GfBdat_ITM_HanaRole.h"
#include "GfBdat_ITM_Orb.h"
#include "GfBdat_ITM_OrbEquip.h"
#include "GfBdat_ITM_PcEquip.h"
#include "GfBdat_MNU_ShopChangeTask.h"
#include "GfBdat_MNU_ShopNormal.h"
#include "GfDataHana.h"
#include "GfDataItem.h"
#include "GfDataMenu.h"
#include "GfDataMercenaries.h"
#include "GfDataShop.h"
#include "GfGameCondition.h"
#include "GfGameUtil.h"
#include "GfItemUtil.h"
#include "GfMenuBladeList.h"
#include "GfMenuCommon.h"
#include "GfMenuHanaUtil.h"
#include "GfQuestCommon.h"
#include "GfQuestUtil.h"
#include "GfSmallComAddItem.h"

#include "bdat/Sheet.h"

#include "mm/InlineVector.h"

GfMenuItemList* GfMenuItemList::Create(const mm::CallInfo& InCallInfo)
{
	return mm::New<GfMenuItemList>(mm::AllocHandle(GfMem_Program, InCallInfo));
}

GfMenuItemList::GfMenuItemList()
	: ui::ListInfo<GfMenuItemInfo>(GfMem_Program)
{
}

GfMenuItemList::~GfMenuItemList()
{
}

void GfMenuItemList::SetupFromBox(const GfMenuItemListBoxParams& InParams)
{
	mm::InlineVector<GfItem, 1024> Items;

	bool bStackable = GfItemUtil::IsStackable(InParams.Type);

	GfItemUtil::GetInfo(Items, InParams.Type, false);

	if (Items.IsEmpty())
	{
		Clear();

		return;
	}

	if (InParams.Type == GfItemType_Booster)
	{
		for (uint32 i = 0; i < Items.GetSize(); ++i)
		{
			if (ITM_BoosterList_Idea(Items[i].Id) < 0)
			{
				Items.RemoveAt(i);

				i--;
			}
		}
	}

	Initialize(GfMem_Program, InParams);

	if (not IsValid())
	{
		return;
	}

	for (const GfItem& Item : Items)
	{
		if (bStackable)
		{
			if (not InParams.bEmptyStack and not Item.Count)
			{
				continue;
			}
		}

		if (InParams.bSell and not GfDataItem::IsEnableSell(Item.Id))
		{
			continue;
		}

		if (InParams.bNoEquip and GfItemUtil::GetEquipChar(Item.Handle))
		{
			continue;
		}

		GfMenuItemInfo MenuItemInfo;

		MenuItemInfo.Type = InParams.Type;
		MenuItemInfo.Id = Item.Id;
		MenuItemInfo.Count = Item.Count;
		MenuItemInfo.Handle = Item.Handle;

		AddContents(MenuItemInfo);
	}

	if (InParams.Filter)
	{
		if (InParams.Filter->Flags.Test(GfMenuItemListFilterFlag_Rarity))
		{
			FilterRarity(InParams.Filter->Rarity);
		}

		if (InParams.Filter->Flags.Test(GfMenuItemListFilterFlag_RarityMore))
		{
			FilterRarityMore(InParams.Filter->Rarity);
		}

		if (InParams.Filter->Flags.Test(GfMenuItemListFilterFlag_CollectionCategory))
		{
			FilterCollection(InParams.Filter->CollectionCategory);
		}

		if (InParams.Filter->Flags.Test(GfMenuItemListFilterFlag_FavoriteCategory))
		{
			FilterFavorite(InParams.Filter->FavoriteCategory);
		}
	}
}

void GfMenuItemList::SetupFromShop(const GfMenuItemListShopParams& InParams)
{
	mm::InlineVector<GfMenuItemInfo, 16> Items;

	if (not GfDataShop::IsValid(InParams.ShopId))
	{
		return;
	}

	if (GfDataShop::GetType(InParams.ShopId) != GfShopType_Store)
	{
		return;
	}

	uint32 ShopStoreId = GfDataShop::GetTableId(InParams.ShopId);

	if (not ShopStoreId or not MNU_ShopNormal->IsValidRowId(ShopStoreId))
	{
		return;
	}

	for (uint32 i = 0; i < MNU_ShopNormal_DefItem_COUNT; ++i)
	{
		if (uint32 ItemId = MNU_ShopNormal_DefItem(ShopStoreId, i))
		{
			GfMenuItemInfo& ItemInfo = Items.Add();

			ItemInfo.Id = ItemId;
			ItemInfo.Type = GfItemUtil::GetType(ItemId);
			ItemInfo.Count = GfItemUtil::GetBoxItemCount(ItemId);
		}
	}

	for (uint32 i = 0; i < MNU_ShopNormal_Addtem_COUNT; ++i)
	{
		if (uint32 ItemId = MNU_ShopNormal_Addtem(ShopStoreId, i))
		{
			if (GfGameCondition::IsCondition(MNU_ShopNormal_AddCondition(ShopStoreId, i)))
			{
				GfMenuItemInfo& ItemInfo = Items.Add();

				ItemInfo.Id = ItemId;
				ItemInfo.Type = GfItemUtil::GetType(ItemId);
				ItemInfo.Count = GfItemUtil::GetBoxItemCount(ItemId);
			}
		}
	}

	if (uint32 PrivilegeItemId = GfDataShop::GetPrivilegeItem(InParams.ShopId))
	{
		GfMenuItemInfo& ItemInfo = Items.Add();

		ItemInfo.Id = PrivilegeItemId;
		ItemInfo.Type = GfItemUtil::GetType(PrivilegeItemId);
		ItemInfo.Count = GfItemUtil::GetBoxItemCount(PrivilegeItemId);
	}

	if (Items.IsEmpty())
	{
		return;
	}

	Initialize(GfMem_Program, InParams);

	for (const GfMenuItemInfo& ItemInfo : Items)
	{
		AddContents(ItemInfo);
	}
}

void GfMenuItemList::SetupFromHanaParts(const GfMenuItemListHanaPartsParams& InParams)
{
	Initialize(GfMem_Program, InParams);

	if (not GfMenuHanaUtil::IsHanaItemType(InParams.Type))
	{
		return;
	}

	uint32 FirstId;
	uint32 LastId;

	GfDataItem::GetItemIdRange(FirstId, LastId, InParams.Type);

	for (uint32 i = FirstId; i <= LastId; ++i)
	{
		uint32 NeedCrystal = GfDataHana::GetItemNeedCrystal(i);

		if (NeedCrystal != 0)
		{
			GfMenuItemInfo ItemInfo;

			ItemInfo.Id = i;
			ItemInfo.Type = InParams.Type;
			ItemInfo.Count = GfItemUtil::GetBoxItemCountNoEquip(i);

			AddContents(ItemInfo);
		}
	}
}

void GfMenuItemList::SetupFromShopExchange(const GfMenuItemListShopExchangeParams& InParams)
{
	mm::InlineVector<GfMenuItemInfo, 16> Items;

	if (not MNU_ShopChangeTask->IsValidRowId(InParams.TaskId))
	{
		return;
	}

	for (uint32 i = 0; i < MNU_ShopChangeTask_SetItem_COUNT; ++i)
	{
		if (uint32 ItemId = MNU_ShopChangeTask_SetItem(InParams.TaskId, i))
		{
			GfMenuItemInfo& ItemInfo = Items.Add();

			ItemInfo.Id = ItemId;
			ItemInfo.Type = GfItemUtil::GetType(ItemId);
			ItemInfo.Count = MNU_ShopChangeTask_SetNumber(InParams.TaskId, i);
		}
	}

	if (Items.IsEmpty())
	{
		return;
	}

	Initialize(GfMem_Program, InParams);

	for (const GfMenuItemInfo& ItemInfo : Items)
	{
		AddContents(ItemInfo);
	}
}

void GfMenuItemList::SetupFromQuestReward(const GfMenuItemListQuestRewardParams& InParams)
{
	if (not InParams.RewardId)
	{
		return;
	}

	mm::InlineVector<GfMenuItemInfo, GF_QUEST_REWARD_ITEM_MAX> Items;
	GfQuestReward Reward;

	if (not GfQuestUtil::GetReward(Reward, InParams.RewardId, false))
	{
		return;
	}

	for (uint32 i = 0; i < GF_QUEST_REWARD_ITEM_MAX; ++i)
	{
		if (uint32 ItemId = Reward.ItemIds[i])
		{
			GfMenuItemInfo& ItemInfo = Items.Add();

			ItemInfo.Id = ItemId;
			ItemInfo.Count = Reward.ItemAmounts[i];
			ItemInfo.Type = GfDataItem::GetItemType(ItemId);
		}
	}

	if (Items.IsEmpty())
	{
		Clear();

		return;
	}

	Initialize(GfMem_Program, InParams);

	for (const GfMenuItemInfo& ItemInfo : Items)
	{
		AddContents(ItemInfo);
	}
}

void GfMenuItemList::SetupFromMissionReward(const GfMenuItemListMissionRewardParams& InParams)
{
	mm::InlineVector<GfMenuItemInfo, GF_QUEST_REWARD_ITEM_MAX> Items;
	GfQuestReward Reward;

	if (GfQuestUtil::GetReward(Reward, GfDataMercenaries::GetMissionRewardId(InParams.MissionId), false))
	{
		for (uint32 i = 0; i < GF_QUEST_REWARD_ITEM_MAX; ++i)
		{
			if (uint32 ItemId = Reward.ItemIds[i])
			{
				GfMenuItemInfo& ItemInfo = Items.Add();

				ItemInfo.Id = ItemId;
				ItemInfo.Count = Reward.ItemAmounts[i];
				ItemInfo.Type = GfDataItem::GetItemType(ItemId);
			}
		}
	}

	if (Items.IsEmpty())
	{
		Clear();

		return;
	}

	Initialize(GfMem_Program, InParams);

	for (const GfMenuItemInfo& ItemInfo : Items)
	{
		AddContents(ItemInfo);
	}
}

void GfMenuItemList::AddFromBox(const GfMenuItemListBoxParams& InParams)
{
	if (not IsValid())
	{
		return;
	}

	mm::InlineVector<GfItem, 1024> Items;
	bool bStackable = GfItemUtil::IsStackable(InParams.Type);

	GfItemUtil::GetInfo(Items, InParams.Type, false);

	if (Items.IsEmpty())
	{
		return;
	}

	for (const GfItem& Item : Items)
	{
		if (bStackable)
		{
			if (not InParams.bEmptyStack and not Item.Count)
			{
				continue;
			}
		}

		if (InParams.bSell and not GfDataItem::IsEnableSell(Item.Id))
		{
			continue;
		}

		if (InParams.bNoEquip and GfItemUtil::GetEquipChar(Item.Handle))
		{
			continue;
		}

		GfMenuItemInfo MenuItemInfo;

		MenuItemInfo.Type = InParams.Type;
		MenuItemInfo.Id = Item.Id;
		MenuItemInfo.Count = Item.Count;
		MenuItemInfo.Handle = Item.Handle;

		AddContents(MenuItemInfo);
	}

	if (InParams.Filter)
	{
		if (InParams.Filter->Flags.Test(GfMenuItemListFilterFlag_Rarity))
		{
			FilterRarity(InParams.Filter->Rarity);
		}

		if (InParams.Filter->Flags.Test(GfMenuItemListFilterFlag_RarityMore))
		{
			FilterRarityMore(InParams.Filter->Rarity);
		}

		if (InParams.Filter->Flags.Test(GfMenuItemListFilterFlag_CollectionCategory))
		{
			FilterCollection(InParams.Filter->CollectionCategory);
		}

		if (InParams.Filter->Flags.Test(GfMenuItemListFilterFlag_FavoriteCategory))
		{
			FilterFavorite(InParams.Filter->FavoriteCategory);
		}
	}
}

void GfMenuItemList::UpdateCount()
{
	for (uint32 i = 0; i < GetSize(); ++i)
	{
		GfMenuItemInfo& ItemInfo = GetContents(i);

		if (ItemInfo.Id and GfItemUtil::IsStackable(ItemInfo.Type))
		{
			ItemInfo.Count = GfItemUtil::GetBoxItemCount(ItemInfo.Id);
		}
	}
}

void GfMenuItemList::AddItem(const GfMenuItemInfo& InItemInfo, bool bInGame)
{
	uint32 ItemIndex = FindItem(InItemInfo);

	if (ItemIndex != NO_INDEX)
	{
		AddItemIndex(ItemIndex, InItemInfo.Count, bInGame);
	}
	else
	{
		AddContents(InItemInfo);

		if (bInGame)
		{
			GfSmallComAddItem::Create(InItemInfo.Id, InItemInfo.Count);
		}
	}
}

void GfMenuItemList::AddItemIndex(uint32 InIndex, uint32 InCount, bool bInGame)
{
	if (InIndex < GetSize())
	{
		GfMenuItemInfo& ItemInfo = GetContents(InIndex);

		ItemInfo.Count += InCount;

		if (bInGame)
		{
			GfSmallComAddItem::Create(ItemInfo.Id, InCount);
		}
	}
}

void GfMenuItemList::DecItem(const GfMenuItemInfo& InItemInfo, bool bInGame)
{
	uint32 ItemIndex = FindItem(InItemInfo);

	if (ItemIndex != NO_INDEX)
	{
		DecItemIndex(ItemIndex, InItemInfo.Count, bInGame);
	}
}

void GfMenuItemList::DecItemIndex(uint32 InIndex, uint32 InCount, bool bInGame)
{
	if (InIndex < GetSize())
	{
		GfMenuItemInfo& ItemInfo = GetContents(InIndex);
		uint32 ItemId = ItemInfo.Id;

		if (ItemInfo.Count <= InCount)
		{
			RemoveContents(InIndex);
		}
		else
		{
			ItemInfo.Count -= InCount;
		}

		if (bInGame)
		{
			GfSmallComAddItem::Create(ItemId, mm::Math::Neg(InCount));
		}
	}
}

uint32 GfMenuItemList::FindItem(const GfMenuItemInfo& InItemInfo)
{
	for (uint32 i = 0; i < GetSize(); ++i)
	{
		const GfMenuItemInfo& ItemInfo = GetContents(i);

		if (InItemInfo.Handle)
		{
			if (ItemInfo.Type == InItemInfo.Type and ItemInfo.Id == InItemInfo.Id and ItemInfo.Handle == InItemInfo.Handle)
			{
				return i;
			}
		}
		else
		{
			if (ItemInfo.Type == InItemInfo.Type and ItemInfo.Id == InItemInfo.Id)
			{
				return i;
			}
		}
	}

	return NO_INDEX;
}

void GfMenuItemList::FilterRarity(uint8 InRarity)
{
	for (uint32 i = 0; i < GetSize(); ++i)
	{
		const GfMenuItemInfo& ItemInfo = GetContents(i);

		if (InRarity != GfDataItem::GetRarity(ItemInfo.Id))
		{
			DecItemIndex(i, ItemInfo.Count, false);

			i--;
		}
	}
}

void GfMenuItemList::FilterRarityMore(uint8 InRarity)
{
	for (uint32 i = 0; i < GetSize(); ++i)
	{
		const GfMenuItemInfo& ItemInfo = GetContents(i);

		if (InRarity <= GfDataItem::GetRarity(ItemInfo.Id))
		{
			DecItemIndex(i, ItemInfo.Count, false);

			i--;
		}
	}
}

void GfMenuItemList::FilterCollection(uint8 InCategory)
{
	for (uint32 i = 0; i < GetSize(); ++i)
	{
		const GfMenuItemInfo& ItemInfo = GetContents(i);

		if (ItemInfo.Type != GfItemType_Collection or InCategory != ITM_CollectionList_Category(ItemInfo.Id))
		{
			DecItemIndex(i, ItemInfo.Count, false);

			i--;
		}
	}
}

void GfMenuItemList::FilterFavorite(uint8 InCategory)
{
	for (uint32 i = 0; i < GetSize(); ++i)
	{
		const GfMenuItemInfo& ItemInfo = GetContents(i);

		if (ItemInfo.Type != GfItemType_Favorite or InCategory != ITM_FavoriteList_Category(ItemInfo.Id))
		{
			DecItemIndex(i, ItemInfo.Count, false);

			i--;
		}
	}
}

void GfMenuItemList::Sort(uint32 InSortId, bool bInReverse)
{
	if (InSortId == GfMenuSortId_Time)
	{
		SortByTime(not bInReverse);
	}
	else if (InSortId == GfMenuSortId_Name)
	{
		SortByName(bInReverse);
	}
	else if (InSortId == GfMenuSortId_Rarity)
	{
		SortByRarity(not bInReverse);
	}
	else if (InSortId == GfMenuSortId_Duration)
	{
		SortByDuration(not bInReverse);
	}
	else if (InSortId == GfMenuSortId_Category)
	{
		SortByCategory(not bInReverse);
	}
	else if (InSortId == GfMenuSortId_Id)
	{
		SortById(not bInReverse);
	}
	else if (InSortId > GfMenuSortId_BuffStart)
	{
		SortByBuff(InSortId - GfMenuSortId_BuffStart);
	}
	else if (InSortId > GfMenuSortId_RoleStart)
	{
		SortByRole(InSortId - GfMenuSortId_RoleStart);
	}
	else if (InSortId > GfMenuSortId_EnhanceStart)
	{
		SortByEnhance(InSortId - GfMenuSortId_EnhanceStart);
	}
}

void GfMenuItemList::SortByTime(bool bInDescending)
{
	for (uint32 i = 0; i < GetSize(); ++i)
	{
		GfMenuItemInfo& ItemInfo = GetContents(i);

		ItemInfo.UserData = GfItemUtil::GetItemTime(ItemInfo.Id, ItemInfo.Handle).Value;
	}

	SortByUserData(bInDescending);
}

void GfMenuItemList::SortByName(bool bInDescending)
{
	const char* SortKeyName = GfDataMenu::GetSortKeyName();

	for (uint32 i = 0; i < GetSize(); ++i)
	{
		GfMenuItemInfo& ItemInfo = GetContents(i);

		ItemInfo.UserData = GfDataMenu::GetItemSheet(ItemInfo.Type, ItemInfo.Id)->GetUInt32(SortKeyName, ItemInfo.Id);
	}

	SortByUserData(bInDescending);
}

void GfMenuItemList::SortByRarity(bool bInDescending)
{
	for (uint32 i = 0; i < GetSize(); ++i)
	{
		GfMenuItemInfo& ItemInfo = GetContents(i);

		ItemInfo.UserData = GfDataItem::GetRarity(ItemInfo.Id);
	}

	SortByUserData(bInDescending);
}

void GfMenuItemList::SortByDuration(bool bInDescending)
{
	for (uint32 i = 0; i < GetSize(); ++i)
	{
		GfMenuItemInfo& ItemInfo = GetContents(i);

		ItemInfo.UserData = ITM_FavoriteList_Time(ItemInfo.Id);
	}

	SortByUserData(bInDescending);
}

void GfMenuItemList::SortByCategory(bool bInDescending)
{
	GfItemType ItemType = GetContents(0).Type;

	if (ItemType == GfItemType_Accessory)
	{
		ui::ListInfo<GfMenuItemInfo>::Sort([&](const GfMenuItemInfo& InItem1, const GfMenuItemInfo& InItem2)
		{
			if (InItem1.Type != InItem2.Type)
			{
				return (InItem1.Type == GfItemType_Accessory) < (InItem2.Type == GfItemType_Accessory);
			}

			uint32 EnhanceId1 = ITM_PcEquip_Enhance1(InItem1.Id);
			uint32 EnhanceId2 = ITM_PcEquip_Enhance1(InItem2.Id);
			uint32 EnhanceEffectId1 = BTL_Enhance_EnhanceEffect(EnhanceId1);
			uint32 EnhanceEffectId2 = BTL_Enhance_EnhanceEffect(EnhanceId2);

			if (EnhanceEffectId1 != EnhanceEffectId2)
			{
				return EnhanceEffectId1 > EnhanceEffectId2;
			}

			uint32 EnhanceParam1 = BTL_Enhance_Param1(EnhanceId1);
			uint32 EnhanceParam2 = BTL_Enhance_Param1(EnhanceId2);

			if (EnhanceParam1 != EnhanceParam2)
			{
				return EnhanceParam1 > EnhanceParam2;
			}

			uint32 EnhanceParamEx1 = BTL_Enhance_Param2(EnhanceId1);
			uint32 EnhanceParamEx2 = BTL_Enhance_Param2(EnhanceId2);

			if (EnhanceParamEx1 != EnhanceParamEx2)
			{
				return EnhanceParamEx1 > EnhanceParamEx2;
			}

			return InItem1.Id < InItem2.Id;
		});
	}
	else if (ItemType == GfItemType_Orb)
	{
		for (uint32 i = 0; i < GetSize(); ++i)
		{
			GfMenuItemInfo& ItemInfo = GetContents(i);

			ItemInfo.UserData = ITM_OrbEquip_EnhanceCategory(ItemInfo.Id);
		}

		SortByUserData(bInDescending);
	}
	else if (ItemType == GfItemType_EmptyOrb)
	{
		for (uint32 i = 0; i < GetSize(); ++i)
		{
			GfMenuItemInfo& ItemInfo = GetContents(i);

			ItemInfo.UserData = ITM_OrbEquip_EnhanceCategory(ITM_Orb_EquipItemID(ItemInfo.Id));
		}

		SortByUserData(bInDescending);
	}
	else if (mm::OneOf(ItemType, GfItemType_Collection, GfItemType_Treasure, GfItemType_Favorite, GfItemType_Booster))
	{
		for (uint32 i = 0; i < GetSize(); ++i)
		{
			GfMenuItemInfo& ItemInfo = GetContents(i);

			ItemInfo.UserData = GfDataItem::GetCategory(ItemInfo.Id);
		}

		SortByUserData(bInDescending);
	}
}

void GfMenuItemList::SortById(bool bInDescending)
{
	ui::ListInfo<GfMenuItemInfo>::Sort([bInDescending](const GfMenuItemInfo& InItem1, const GfMenuItemInfo& InItem2)
	{
		return bInDescending ? (InItem1.Id > InItem2.Id) : (InItem1.Id < InItem2.Id);
	});
}

void GfMenuItemList::SortByEnhance(uint32 InSortCategory)
{
	for (uint32 i = 0; i < GetSize(); ++i)
	{
		GfMenuItemInfo& ItemInfo = GetContents(i);
		uint32 ItemEnhanceId = 0;

		switch (ItemInfo.Type)
		{
			case GfItemType_Accessory:
				ItemEnhanceId = ITM_PcEquip_Enhance1(ItemInfo.Id);
				break;
			case GfItemType_Orb:
				ItemEnhanceId = ITM_OrbEquip_Enhance(ItemInfo.Id);
				break;
			case GfItemType_EmptyOrb:
				ItemEnhanceId = ITM_OrbEquip_Enhance(ITM_Orb_EquipItemID(ItemInfo.Id));
				break;
			case GfItemType_HanaArtsEnhance:
				ItemEnhanceId = ITM_HanaArtsEnh_Enhance(ItemInfo.Id);
				break;
			case GfItemType_HanaSkill:
				ItemEnhanceId = ITM_HanaAssist_Enhance(ItemInfo.Id);
				break;
		}

		if (ItemEnhanceId)
		{
			uint32 EffectId = BTL_Enhance_EnhanceEffect(ItemEnhanceId);

			if (EffectId)
			{
				uint32 ItemSortCategory = BTL_EnhanceEff_SortCat(EffectId);

				if (ItemSortCategory == InSortCategory)
				{
					ItemInfo.UserData = 0;
				}
				else
				{
					ItemInfo.UserData = ItemSortCategory;
				}
			}
			else
			{
				ItemInfo.UserData = UINT32_MAX;
			}
		}
		else
		{
			ItemInfo.UserData = UINT32_MAX;
		}
	}

	const char* SortKeyName = GfDataMenu::GetSortKeyName();

	ui::ListInfo<GfMenuItemInfo>::Sort([&](const GfMenuItemInfo& InItem1, const GfMenuItemInfo& InItem2)
	{
		if (InItem1.UserData != InItem2.UserData)
		{
			return InItem1.UserData < InItem2.UserData;
		}

		uint32 SortKey1 = GfDataMenu::GetItemSheet(InItem1.Type, InItem1.Id)->GetUInt32(SortKeyName, InItem1.Id);
		uint32 SortKey2 = GfDataMenu::GetItemSheet(InItem2.Type, InItem2.Id)->GetUInt32(SortKeyName, InItem2.Id);

		if (SortKey1 != SortKey2)
		{
			return SortKey1 < SortKey2;
		}

		return InItem1.Id < InItem2.Id;
	});
}

void GfMenuItemList::SortByRole(uint32 InRoleId)
{
	for (uint32 i = 0; i < GetSize(); ++i)
	{
		GfMenuItemInfo& ItemInfo = GetContents(i);

		if (ItemInfo.Type == GfItemType_HanaRole)
		{
			uint32 ItemRoleId = ITM_HanaRole_Role(ItemInfo.Id);

			if (ItemRoleId == InRoleId)
			{
				ItemInfo.UserData = 0;
			}
			else
			{
				ItemInfo.UserData = ItemRoleId;
			}
		}
		else
		{
			ItemInfo.UserData = UINT32_MAX;
		}
	}

	const char* SortKeyName = GfDataMenu::GetSortKeyName();

	ui::ListInfo<GfMenuItemInfo>::Sort([&](const GfMenuItemInfo& InItem1, const GfMenuItemInfo& InItem2)
	{
		if (InItem1.UserData != InItem2.UserData)
		{
			return InItem1.UserData < InItem2.UserData;
		}

		uint32 SortKey1 = GfDataMenu::GetItemSheet(InItem1.Type, InItem1.Id)->GetUInt32(SortKeyName, InItem1.Id);
		uint32 SortKey2 = GfDataMenu::GetItemSheet(InItem2.Type, InItem2.Id)->GetUInt32(SortKeyName, InItem2.Id);

		if (SortKey1 != SortKey2)
		{
			return SortKey1 < SortKey2;
		}

		return InItem1.Id < InItem2.Id;
	});
}

void GfMenuItemList::SortByBuff(uint32 InBuffId)
{
	for (uint32 i = 0; i < GetSize(); ++i)
	{
		GfMenuItemInfo& ItemInfo = GetContents(i);

		if (ItemInfo.Type == GfItemType_HanaSupportArt)
		{
			uint32 ItemBuffId = ITM_HanaNArtsSet_NArts(ItemInfo.Id);

			if (ItemBuffId == InBuffId)
			{
				ItemInfo.UserData = 0;
			}
			else
			{
				ItemInfo.UserData = ItemBuffId;
			}
		}
		else
		{
			ItemInfo.UserData = UINT32_MAX;
		}
	}

	const char* SortKeyName = GfDataMenu::GetSortKeyName();

	ui::ListInfo<GfMenuItemInfo>::Sort([&](const GfMenuItemInfo& InItem1, const GfMenuItemInfo& InItem2)
	{
		if (InItem1.UserData != InItem2.UserData)
		{
			return InItem1.UserData < InItem2.UserData;
		}

		uint32 SortKey1 = GfDataMenu::GetItemSheet(InItem1.Type, InItem1.Id)->GetUInt32(SortKeyName, InItem1.Id);
		uint32 SortKey2 = GfDataMenu::GetItemSheet(InItem2.Type, InItem2.Id)->GetUInt32(SortKeyName, InItem2.Id);

		if (SortKey1 != SortKey2)
		{
			return SortKey1 < SortKey2;
		}

		return InItem1.Id < InItem2.Id;
	});
}

void GfMenuItemList::SortByUserData(bool bInDescending)
{
	if (IsEmpty())
	{
		return;
	}

	if (bInDescending)
	{
		ui::ListInfo<GfMenuItemInfo>::Sort([](const GfMenuItemInfo& InItem1, const GfMenuItemInfo& InItem2)
		{
			if (InItem1.UserData != InItem2.UserData)
			{
				return InItem1.UserData > InItem2.UserData;
			}

			return InItem1.Id < InItem2.Id;
		});
	}
	else
	{
		ui::ListInfo<GfMenuItemInfo>::Sort([](const GfMenuItemInfo& InItem1, const GfMenuItemInfo& InItem2)
		{
			if (InItem1.UserData == InItem2.UserData)
			{
				return InItem1.UserData < InItem2.UserData;
			}

			return InItem1.Id < InItem2.Id;
		});
	}
}

uint32 GfMenuItemList::GetSelectId() const
{
	return GetId(NO_INDEX, false);
}

GfItemType GfMenuItemList::GetSelectType() const
{
	return GetType(NO_INDEX, false);
}

GfItemHandle GfMenuItemList::GetSelectHandle() const
{
	return GetHandle(NO_INDEX, false);
}

uint32 GfMenuItemList::GetId(uint32 InIndex, bool bInPageRelative) const
{
	return GetContents(InIndex, bInPageRelative).Id;
}

GfItemType GfMenuItemList::GetType(uint32 InIndex, bool bInPageRelative) const
{
	return GetContents(InIndex, bInPageRelative).Type;
}

GfItemHandle GfMenuItemList::GetHandle(uint32 InIndex, bool bInPageRelative) const
{
	return GetContents(InIndex, bInPageRelative).Handle;
}
