#pragma once

#include "gf.h"

#include "GfItemCommon.h"

#include "ui/ListInfo.h"

MM_NAMESPACE(gf)

struct GfMenuItemInfo
{
	GfItemType Type = GfItemType_None;
	uint32 Id = 0;
	uint16 Count = 0;
	GfItemHandle Handle;
	uint32 UserData = 0;
};

enum GfMenuItemListFilterFlag : uint8
{
	GfMenuItemListFilterFlag_Rarity,
	GfMenuItemListFilterFlag_RarityMore,
	GfMenuItemListFilterFlag_CollectionCategory,
	GfMenuItemListFilterFlag_FavoriteCategory,
	GfMenuItemListFilterFlag_COUNT,
};

MM_ENUM_BITMAP(GfMenuItemListFilterFlag, GfMenuItemListFilterFlags);

struct GfMenuItemListFilterInfo
{
	GfMenuItemListFilterFlags Flags;
	uint8 Rarity = 0;
	uint8 CollectionCategory = 0;
	uint8 FavoriteCategory = 0;
};

struct GfMenuItemListBoxParams : ui::ListInfoParams
{
	GfItemType Type = GfItemType_None;
	bool bEmptyStack = false;
	bool bSell = false;
	bool bNoEquip = false;
	GfMenuItemListFilterInfo* Filter = nullptr;
};

struct GfMenuItemListQuestRewardParams : ui::ListInfoParams
{
	uint32 RewardId = 0;
};

struct GfMenuItemListMissionRewardParams : ui::ListInfoParams
{
	uint32 MissionId = 0;
};

struct GfMenuItemListShopParams : ui::ListInfoParams
{
	uint32 ShopId = 0;
};

struct GfMenuItemListHanaPartsParams : ui::ListInfoParams
{
	GfItemType Type = GfItemType_None;
};

struct GfMenuItemListShopExchangeParams : ui::ListInfoParams
{
	uint32 TaskId = 0;
};

class GfMenuItemList : public ui::ListInfo<GfMenuItemInfo>
{
public:
	static GfMenuItemList* Create(const mm::CallInfo& InCallInfo);

	GfMenuItemList();
	virtual ~GfMenuItemList() override;
	void SetupFromBox(const GfMenuItemListBoxParams& InParams);
	void SetupFromShop(const GfMenuItemListShopParams& InParams);
	void SetupFromHanaParts(const GfMenuItemListHanaPartsParams& InParams);
	void SetupFromShopExchange(const GfMenuItemListShopExchangeParams& InParams);
	void SetupFromQuestReward(const GfMenuItemListQuestRewardParams& InParams);
	void SetupFromMissionReward(const GfMenuItemListMissionRewardParams& InParams);
	void AddFromBox(const GfMenuItemListBoxParams& InParams);
	void UpdateCount();
	void AddItem(const GfMenuItemInfo& InItemInfo, bool bInGame);
	void AddItemIndex(uint32 InIndex, uint32 InCount, bool bInGame);
	void DecItem(const GfMenuItemInfo& InItemInfo, bool bInGame);
	void DecItemIndex(uint32 InIndex, uint32 InCount, bool bInGame);
	uint32 FindItem(const GfMenuItemInfo& InItemInfo);
	void FilterRarity(uint8 InRarity);
	void FilterRarityMore(uint8 InRarity);
	void FilterCollection(uint8 InCategory);
	void FilterFavorite(uint8 InCategory);
	void Sort(uint32 InSortId, bool bInReverse);
	void SortByTime(bool bInDescending);
	void SortByName(bool bInDescending);
	void SortByRarity(bool bInDescending);
	void SortByDuration(bool bInDescending);
	void SortByCategory(bool bInDescending);
	void SortById(bool bInDescending);
	void SortByEnhance(uint32 InSortCategory);
	void SortByRole(uint32 InRoleId);
	void SortByBuff(uint32 InBuffId);
	void SortByUserData(bool bInDescending);
	uint32 GetSelectId() const;
	GfItemType GetSelectType() const;
	GfItemHandle GetSelectHandle() const;
	uint32 GetId(uint32 InIndex, bool bInPageRelative = false) const;
	GfItemType GetType(uint32 InIndex, bool bInPageRelative = false) const;
	GfItemHandle GetHandle(uint32 InIndex, bool bInPageRelative = false) const;
};

MM_NAMESPACE_END()
