#pragma once

#include "gf.h"

#include "GfItemCommon.h"
#include "GfMenuObj.h"
#include "GfMenuSequence.h"
#include "GfOrbRecipeUtil.h"
#include "GfQuestCommon.h"

#include "mm/FixedArray.h"

MM_NAMESPACE(gf)

enum GfMenuShopExchangeType : uint8
{
	GfMenuShopExchangeType_None,
	GfMenuShopExchangeType_Quest,
	GfMenuShopExchangeType_Cook,
	GfMenuShopExchangeType_Craft,
};

UI_EVENT1(GfMenuObjEvent_ShopOpen, 33, uint32, ShopId);
UI_EVENT2(GfMenuObjEvent_ShopNumSelectOpen, 33, uint32, ItemId, bool, bSell);
UI_EVENT(GfMenuObjEvent_ShopEnable, 64);
UI_EVENT(GfMenuObjEvent_ShopExit, 65);
UI_EVENT(GfMenuObjEvent_ShopReturn, 66);
UI_EVENT(GfMenuObjEvent_ShopOrbRecipeUpdate, 67);
UI_EVENT(GfMenuObjEvent_ShopSellFilter, 69);
UI_EVENT1(GfMenuObjEvent_ShopDispBlade, 70, bool, bDisp);

class GfMenuObjShop : public GfMenuObj
{
public:
	static void Open(GfMenuCallContext* InCallContext, uint32 InShopId);
	static void Close(GfMenuCallContext* InCallContext);
	static void DispBlade(bool bInDisp);
	static uint32 GetSpecialShop(uint32 InShopId);

	explicit GfMenuObjShop(ui::ObjHandle InRootHandle);
	virtual ~GfMenuObjShop() override;
	virtual void Initialize() override;
	virtual void Finalize() override;
	virtual void Update() override;
	void UpdateOrbRecipe();
	void RefreshItemList();
	void RefreshStock();
	void RefreshFilterIcon();
	void RefreshOrbRecipeOperation();
	void RefreshExchangeReward();
	void OpenNumSelect(ui::ObjHandle InReturnObjHandle, uint32 InItemId, GfItemHandle InItemHandle, bool bInSell);
	void SetupSellItemList();
	void SetupExchangeItemList();
	void SetGuideText(uint32 InId);
	void ReqRefreshItemList(bool bInRefreshStock);
	bool SeqWaitExchange();
	bool SeqWaitOrbCreate();
	bool SeqItemGet(uint32& InOutState);
	bool SeqEndDialog();
	bool SeqWaitLoadBladeWeapon();
	bool SeqWaitEnddBladeWeapon();
	bool SeqStartSleepFade();
	bool SeqWaitSleepFade(uint32& InOutState);
	bool SeqStartLevelUp();
	bool SeqWaitLevelUp();
	bool SeqEnd();
	ui::ObjHandle GetShopSubLayer(ui::ObjAcc InMainLayAcc);
	ui::ObjHandle GetShopSubActLayer(ui::ObjAcc InSubLayAcc);
	bool GetExchangeTaskRewardItem(uint32 InTaskId, uint32& OutMoney);
	bool CanGetExchangeTaskRewardItem(uint32 InTaskId);
	bool IsExchangeHomuraCook() const;
	bool IsAccessoryItemLimit() const;
	bool IsShopWeaponChip() const;

private:
	static constexpr uint32 ORB_RECIPE_ITEM_PAGE_SIZE = 8;
	static constexpr uint32 EXCHANGE_TASK_PAGE_SIZE = 8;
	static constexpr uint32 EXCHANGE_ITEM_PAGE_SIZE = 5;

	uint32 ShopId = 0;
	uint32 SpecialShopId = 0;
	GfShopType ShopType = GfShopType_Store;
	GfMenuShopExchangeType ExchangeType = GfMenuShopExchangeType_None;
	uint32 ShopTableId = 0;
	uint32 ShopIconId = 0;
	uint16 GuideId = 0;
	uint32 ResultValue1 = 0;
	uint32 ResultValue2 = 0;
	uint32 GetItemResult = 0;
	uint32 GetItemOrbItemId = 0;
	uint32 StockNumDefaultHeight = 0;
	bool bRefreshItemList = false;
	bool bRefreshStock = false;
	bool bSell = false;
	bool bInnLongRest = false;
	uint32 SellFilterIndex = 0;
	uint16 SortIndex = 0;
	mm::InlineVector<uint32, GfItemType_COUNT> SellFilters;
	mm::FixedArray<uint32> OrbRecipeItemCounts;
	ui::ObjHandle DialogReturnObjHandle;
	ui::ObjHandle NumSelectReturnObjHandle;
	GfItemHandle NumSelectItemHandle;
	mm::Ref<ui::SelectObjList> ActionObjList;
	mm::Ref<ui::SelectObjList> ItemObjList;
	mm::Ref<GfMenuItemList> StoreItemList;
	mm::Ref<GfMenuItemList> OrbItemList;
	mm::Ref<GfMenuItemList> OrbRecipeItemList;
	mm::Ref<GfMenuItemList> ExchangeItemList;
	mm::Ref<GfMenuItemList> ItemGetItemList;
	mm::Ref<GfMenuIdList> ExchangeTaskIdList;
	mm::Ref<ui::ControlCursorSelect> InnActionCursor;
	GfQuestTaskInfo ExchangeQuestTaskInfo;
	GfOrbRecipeInfo OrbRecipeInfo;
	mm::Ref<GfMenuReferenceNumber> ShopIdRef;
	mm::Ref<GfMenuReferenceNumber> ZoneIdRef;
	mm::Ref<GfMenuReferenceNumber> SelectCountRef;
	mm::Ref<GfMenuReferenceNumber> SelectPriceRef;
	mm::Ref<GfMenuReferenceNumber> InnLongRestPriceRef;
	mm::Ref<GfMenuReferenceNumber> RequireCountRef;
	mm::Ref<GfMenuReferenceNumber> RequireMaxRef;
	mm::Ref<GfMenuReferenceNumber> OrbRecipeItemCountRef[ORB_RECIPE_ITEM_PAGE_SIZE];
	mm::Ref<GfMenuReferenceNumber> ExchangeItemCountRef[EXCHANGE_ITEM_PAGE_SIZE];
	mm::Ref<GfMenuReferenceNumber> RewardMoneyRef;
	mm::Ref<GfMenuReferenceNumber> RewardCountRef;
	mm::Ref<GfMenuReferenceNumber> RewardMaxRef;
	mm::Ref<GfMenuReferenceItem> OrbItemRef;
	mm::Ref<GfMenuCallContext> GetItemCallContext;
	mm::Ref<GfMenuCallContext> BladeWeaponCallContext;
	GfMenuSequence<GfMenuObjShop, 8> Sequence;

	class MainListener : public GfMenuObjListener<GfMenuObjShop>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};

	class SubListener : public GfMenuObjListener<GfMenuObjShop>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};

	class CommonListener : public GfMenuObjListener<GfMenuObjShop>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};

	class StoreActionListener : public GfMenuObjListener<GfMenuObjShop>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;

		int32 Index = NO_INDEX;
		bool bFadeIn = false;
	};

	class StoreListListener : public GfMenuObjListener<GfMenuObjShop>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};

	class SellListListener : public GfMenuObjListener<GfMenuObjShop>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;

		uint16 SortIndex = 0;
	};

	class SellFilterListener : public GfMenuObjListener<GfMenuObjShop>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};

	class InnActionListener : public GfMenuObjListener<GfMenuObjShop>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};

	class OrbListListener : public GfMenuObjListener<GfMenuObjShop>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};

	class OrbRecipeListener : public GfMenuObjListener<GfMenuObjShop>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};

	class ExchangeTaskListListener : public GfMenuObjListener<GfMenuObjShop>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};

	class NumSelectListener : public GfMenuObjListener<GfMenuObjShop>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;

		uint32 ItemId = 0;
		uint32 Amount = 0;
		bool bSell = false;
	};
};

MM_NAMESPACE_END()
