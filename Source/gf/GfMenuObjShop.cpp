#include "GfMenuObjShop.h"

#include "GfBdat_BTL_PouchBuffSet.h"
#include "GfBdat_MNU_Msg_CollectionItem.h"
#include "GfBdat_MNU_Msg_OperationGuide.h"
#include "GfBdat_MNU_Msg_Rarelity.h"
#include "GfBdat_MNU_ShopChange.h"
#include "GfBdat_MNU_ShopChangeTask.h"
#include "GfBdat_MNU_SpecialShop.h"
#include "GfBdat_MSG_menu_collectionitemtype.h"
#include "GfBdat_MSG_menu_operation_guide.h"
#include "GfBdat_MSG_menu_rarity.h"
#include "GfDataQuest.h"
#include "GfDataShop.h"
#include "GfDataUtil.h"
#include "GfGameManager.h"
#include "GfGameUtilCloudSea.h"
#include "GfGameUtilShop.h"
#include "GfItemUtil.h"
#include "GfMenuAdapterManager.h"
#include "GfMenuCharDataAdapter.h"
#include "GfMenuExchangeTaskAdapter.h"
#include "GfMenuFade.h"
#include "GfMenuFlags.h"
#include "GfMenuFullscreen.h"
#include "GfMenuGameAdapter.h"
#include "GfMenuIdList.h"
#include "GfMenuItemAdapter.h"
#include "GfMenuItemUtil.h"
#include "GfMenuManager.h"
#include "GfMenuObjBladeWeapon.h"
#include "GfMenuObjCommonText.h"
#include "GfMenuObjOperationInfo.h"
#include "GfMenuObjSort.h"
#include "GfMenuObjUtil.h"
#include "GfMenuReference.h"
#include "GfMenuReferenceAdapter.h"
#include "GfMenuReferenceItem.h"
#include "GfMenuReferenceNumber.h"
#include "GfMenuShopAdapter.h"
#include "GfMenuZoneAdapter.h"
#include "GfOrbRecipeUtil.h"
#include "GfPauseManager.h"
#include "GfQuestListAcc.h"
#include "GfQuestManager.h"
#include "GfQuestTaskUtil.h"
#include "GfQuestUtil.h"
#include "GfSequentialPlay.h"
#include "GfSmallComAchievement.h"
#include "GfSmallComFieldVoice.h"
#include "UIO_mnu085_shop.h"

#include "bdat/Sheet.h"

#include "ui/ObjAcc.h"
#include "ui/ObjImage.h"
#include "ui/ObjPluginFit.h"
#include "ui/ObjPluginSync.h"
#include "ui/SelectObjList.h"
#include "ui/Str.h"

struct ItemFilterInfo
{
	GfItemType ItemType;
	uint32 SortGroupId;
};

static constexpr ItemFilterInfo SellFilterInfos[] =
{
	{ GfItemType_None, GfMenuSortGroupId_Precious },
	{ GfItemType_Booster, GfMenuSortGroupId_Booster },
	{ GfItemType_Collection, GfMenuSortGroupId_Collection },
	{ GfItemType_CoreCrystal, GfMenuSortGroupId_CoreCrystal },
	{ GfItemType_Favorite, GfMenuSortGroupId_Favorite },
	{ GfItemType_Info, GfMenuSortGroupId_Info },
	{ GfItemType_EmptyOrb, GfMenuSortGroupId_EmptyOrb },
	{ GfItemType_Orb, GfMenuSortGroupId_Orb },
	{ GfItemType_Accessory, GfMenuSortGroupId_Accessory },
	{ GfItemType_WeaponChip, GfMenuSortGroupId_WeaponChip },
	{ GfItemType_Precious, GfMenuSortGroupId_Precious },
	{ GfItemType_Salvage, GfMenuSortGroupId_Salvage },
	{ GfItemType_Treasure, GfMenuSortGroupId_Treasure },
};

void GfMenuObjShop::Open(GfMenuCallContext* InCallContext, uint32 InShopId)
{
	if (CheckCallContextStart(InCallContext))
	{
		ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_Shop));

		if (MainLayAcc.IsTerm())
		{
			return;
		}

		SendEvent(MainLayAcc, GfMenuObjEvent_ShopOpen(InShopId));
		StartCallContext(InCallContext, GfMenuCallContextType_Shop, MainLayAcc);

		GfMenuAdapterManager::SetActiveCategory(GfMenuAdapterCategory_Shop, true);
	}
}

void GfMenuObjShop::Close(GfMenuCallContext* InCallContext)
{
	if (CheckCallContextNext(InCallContext, GfMenuCallContextType_Shop))
	{
		ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_Shop));

		if (MainLayAcc.IsTerm())
		{
			return;
		}

		SendEvent(MainLayAcc, GfMenuObjEvent_Close());

		GfMenuAdapterManager::SetActiveCategory(GfMenuAdapterCategory_Shop, false);
	}
}

void GfMenuObjShop::DispBlade(bool bInDisp)
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_Shop));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc, GfMenuObjEvent_ShopDispBlade(bInDisp));
}

uint32 GfMenuObjShop::GetSpecialShop(uint32 InShopId)
{
	if (not InShopId)
	{
		return 0;
	}

	uint32 Scenario = GfDataUtil::GetScenario();

	for (uint32 IterSpecialShopId : MNU_SpecialShop)
	{
		if (MNU_SpecialShop_shop_id(IterSpecialShopId) == InShopId)
		{
			uint32 ShopScenario = MNU_SpecialShop_scenario_flag(IterSpecialShopId);

			if (not ShopScenario or ShopScenario == Scenario)
			{
				return IterSpecialShopId;
			}
		}
	}

	return 0;
}

GfMenuObjShop::GfMenuObjShop(ui::ObjHandle InRootHandle)
	: GfMenuObj(InRootHandle)
	, Sequence(this)
{
	GetItemCallContext <<= GfMenuCallContext::Create(MM_TAG_CALL());
}

GfMenuObjShop::~GfMenuObjShop()
{
}

void GfMenuObjShop::Initialize()
{
	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];

	AttachExternalCall(GfMenuCallContextType_Shop, MainLayAcc);

	MainLayAcc.SetSuspend(true);

	CreateListener<MainListener>(this, MainLayAcc);
	CreateListener<SubListener>(this, MainLayAcc[LAY_store]);
	CreateListener<SubListener>(this, MainLayAcc[LAY_inn]);
	CreateListener<SubListener>(this, MainLayAcc[LAY_orb]);
	CreateListener<SubListener>(this, MainLayAcc[LAY_exchange]);

	ShopIdRef <<= GfMenuReferenceNumber::Create(MM_TAG_CALL());
	ZoneIdRef <<= GfMenuReferenceNumber::Create(MM_TAG_CALL());
	SelectCountRef <<= GfMenuReferenceNumber::Create(MM_TAG_CALL());
	SelectPriceRef <<= GfMenuReferenceNumber::Create(MM_TAG_CALL());
	RequireCountRef <<= GfMenuReferenceNumber::Create(MM_TAG_CALL());
	RequireMaxRef <<= GfMenuReferenceNumber::Create(MM_TAG_CALL());

	for (uint32 i = 0; i < mm::CountOf(OrbRecipeItemCountRef); ++i)
	{
		OrbRecipeItemCountRef[i] <<= GfMenuReferenceNumber::Create(MM_TAG_CALL());
	}

	for (uint32 i = 0; i < mm::CountOf(ExchangeItemCountRef); ++i)
	{
		ExchangeItemCountRef[i] <<= GfMenuReferenceNumber::Create(MM_TAG_CALL());
	}

	RewardMoneyRef <<= GfMenuReferenceNumber::Create(MM_TAG_CALL());
	RewardCountRef <<= GfMenuReferenceNumber::Create(MM_TAG_CALL());
	RewardMaxRef <<= GfMenuReferenceNumber::Create(MM_TAG_CALL());
	OrbItemRef <<= GfMenuReferenceItem::Create(MM_TAG_CALL());
	InnLongRestPriceRef <<= GfMenuReferenceNumber::Create(MM_TAG_CALL());

	GfMenuAdapterManager::BeginCategory(GfMenuAdapterCategory_Shop);

	ui::ObjAcc CommonLayAcc = MainLayAcc[LAY_common];

	CreateListener<CommonListener>(this, CommonLayAcc);

	GfMenuShopAdapter::CreateFromReference(CommonLayAcc[TXT_shop_name], GfMenuShopAdapterMode_Text_Name, ShopIdRef, false);
	GfMenuShopAdapter::CreateFromReference(CommonLayAcc[TXT_shop_name_quest], GfMenuShopAdapterMode_Text_Name, ShopIdRef, false);
	GfMenuShopAdapter::CreateFromReference(CommonLayAcc[TXT_index], GfMenuShopAdapterMode_Text_CategoryName, ShopIdRef, false);
	GfMenuShopAdapter::CreateFromReference(CommonLayAcc[IMG_index_icon], GfMenuShopAdapterMode_Img_Icon, ShopIdRef, false);
	GfMenuShopAdapter::CreateFromReference(CommonLayAcc[IMG_index_category], GfMenuShopAdapterMode_Img_CategoryIcon, ShopIdRef, false);
	GfMenuGameAdapter::Create(CommonLayAcc[TXT_index_money], GfMenuGameAdapterMode_Num_Money, true);
	GfMenuZoneAdapter::CreateFromReference(CommonLayAcc[TXT_location_name], GfMenuZoneAdapterMode_Text_Name, ZoneIdRef, true);
	GfMenuZoneAdapter::CreateFromReference(CommonLayAcc[IMG_location_icon], GfMenuZoneAdapterMode_Img_Icon, ZoneIdRef, true);
	GfMenuZoneAdapter::CreateFromReference(CommonLayAcc[IMG_location_lv_icon], GfMenuZoneAdapterMode_Img_LevelIcon, ZoneIdRef, true);

	ui::ObjAcc StockNumLayAcc = MainLayAcc[LAY_stock_num];

	GfMenuGameAdapter::Create(StockNumLayAcc[IMG_stock_num_icon], GfMenuGameAdapterMode_Img_BoxCapIcon, true);
	GfMenuGameAdapter::Create(StockNumLayAcc[TXT_stock_num], GfMenuGameAdapterMode_Num_BoxCapCount, true);
	GfMenuGameAdapter::Create(StockNumLayAcc[TXT_stock_max], GfMenuGameAdapterMode_Num_BoxCapMax, true);

	StockNumDefaultHeight = StockNumLayAcc.GetPosition().Y;

	GfMenuReference::SetItemType(GfItemType_None);

	RefreshStock();

	StoreItemList <<= GfMenuItemList::Create(MM_TAG_CALL());
	OrbItemList <<= GfMenuItemList::Create(MM_TAG_CALL());
	OrbRecipeItemList <<= GfMenuItemList::Create(MM_TAG_CALL());
	ExchangeItemList <<= GfMenuItemList::Create(MM_TAG_CALL());
	ItemGetItemList <<= GfMenuItemList::Create(MM_TAG_CALL());
	ExchangeTaskIdList <<= GfMenuIdList::Create(MM_TAG_CALL());
	ActionObjList <<= ui::SelectObjList::Create(MM_TAG_CALL(), GfMem_Program);
	ItemObjList <<= ui::SelectObjList::Create(MM_TAG_CALL(), GfMem_Program);

	ui::ObjAcc StoreLayAcc = MainLayAcc[LAY_store];

	if (GfMenuItemAdapter* Adapter = GfMenuItemAdapter::CreateFromList(StoreLayAcc[TXT_store_item_info_nrm], GfMenuItemAdapterMode_Text_Caption, StoreItemList, NO_INDEX, false))
	{
		Adapter->SetLinkDispObjHandle(StoreLayAcc[LAY_store_item_info_nrm2]);
	}

	if (GfMenuItemAdapter* Adapter = GfMenuItemAdapter::CreateFromList(StoreLayAcc[TXT_sell_item_info_nrm], GfMenuItemAdapterMode_Text_Caption, StoreItemList, NO_INDEX, false))
	{
		Adapter->SetLinkDispObjHandle(StoreLayAcc[LAY_store_sell_info_txt]);
	}

	uint32 ItemCount = StoreLayAcc.CountChildren(LAY_store_item$);

	for (uint32 i = 0; i < ItemCount; ++i)
	{
		ui::ObjAcc ItemLayAcc(StoreLayAcc[LAY_store_item$(i)]);

		GfMenuItemAdapter::CreateFromList(ItemLayAcc[IMG_store_item_icon$(i)], GfMenuItemAdapterMode_Img_IconAll, StoreItemList, i, false);

		if (GfMenuItemAdapter* Adapter = GfMenuItemAdapter::CreateFromList(ItemLayAcc[TXT_store_item_name$(i)], GfMenuItemAdapterMode_Text_Name, StoreItemList, i, false))
		{
			Adapter->SetLinkDispObjHandle(ItemLayAcc[LAY_store_item_contents$(i)]);
		}

		GfMenuItemAdapter::CreateFromList(ItemLayAcc[IMG_store_item_rare$(i)], GfMenuItemAdapterMode_Img_RareIcon, StoreItemList, i, false);
		GfMenuItemAdapter::CreateFromList(ItemLayAcc[TXT_store_item_price$(i)], GfMenuItemAdapterMode_Num_Price, StoreItemList, i, true);
		GfMenuItemAdapter::CreateFromList(ItemLayAcc[TXT_store_item_num$(i)], GfMenuItemAdapterMode_Num_Count, StoreItemList, i, true);
		GfMenuItemAdapter::CreateFromList(ItemLayAcc[TXT_store_item_max$(i)], GfMenuItemAdapterMode_Num_CountMax, StoreItemList, i, true);
	}

	uint32 SellItemCount = StoreLayAcc.CountChildren(LAY_store_sell_item$);

	for (uint32 i = 0; i < SellItemCount; ++i)
	{
		ui::ObjAcc SellItemLayAcc(StoreLayAcc[LAY_store_sell_item$(i)]);

		GfMenuItemAdapter::CreateFromList(SellItemLayAcc[IMG_sell_item_icon$(i)], GfMenuItemAdapterMode_Img_IconAll, StoreItemList, i, false);

		if (GfMenuItemAdapter* Adapter = GfMenuItemAdapter::CreateFromList(SellItemLayAcc[TXT_sell_item_name$(i)], GfMenuItemAdapterMode_Text_Name, StoreItemList, i, false))
		{
			Adapter->SetLinkDispObjHandle(SellItemLayAcc[LAY_store_sell_item_contents$(i)]);
		}

		GfMenuItemAdapter::CreateFromList(SellItemLayAcc[IMG_sell_item_rare$(i)], GfMenuItemAdapterMode_Img_RareIcon, StoreItemList, i, false);
		GfMenuItemAdapter::CreateFromList(SellItemLayAcc[TXT_sell_item_price$(i)], GfMenuItemAdapterMode_Num_Price, StoreItemList, i, true);
		GfMenuItemAdapter::CreateFromList(SellItemLayAcc[TXT_sell_item_num$(i)], GfMenuItemAdapterMode_Num_Count, StoreItemList, i, true);
		GfMenuItemAdapter::CreateFromList(SellItemLayAcc[TXT_sell_item_max$(i)], GfMenuItemAdapterMode_Num_CountMax, StoreItemList, i, true);
	}

	GfMenuObjUtil::CreateScrollbarPlugin(MainLayAcc[IMG_store_scroll_bar], StoreItemList, IMG_store_scroll_base, true);
	GfMenuObjUtil::CreateScrollbarPlugin(MainLayAcc[IMG_store_sell_scroll_bar], StoreItemList, IMG_store_sell_scroll_base, true);

	if (GfMenuItemAdapter* Adapter = GfMenuItemAdapter::CreateFromList(MainLayAcc[TXT_store_sell_getarea$01], GfMenuItemAdapterMode_Text_AreaText, StoreItemList, NO_INDEX, false))
	{
		Adapter->SetLinkDispObjHandle(MainLayAcc[LAY_store_sell_getinfo]);
		Adapter->SetIndex(0);
	}

	if (GfMenuItemAdapter* Adapter = GfMenuItemAdapter::CreateFromList(MainLayAcc[TXT_store_sell_getarea$02], GfMenuItemAdapterMode_Text_AreaText, StoreItemList, NO_INDEX, false))
	{
		Adapter->SetIndex(1);
	}

	for (uint32 i = 0; i < GF_POUCH_BUFF_EFFECT_MAX; ++i)
	{
		if (GfMenuItemAdapter* Adapter = GfMenuItemAdapter::CreateFromList(MainLayAcc[TXT_store_item_info_fav_eff$(i)], GfMenuItemAdapterMode_Text_EffectText, StoreItemList, NO_INDEX, false))
		{
			Adapter->SetIndex(i);
		}

		if (GfMenuItemAdapter* Adapter = GfMenuItemAdapter::CreateFromList(MainLayAcc[TXT_sell_item_info_fav_eff$(i)], GfMenuItemAdapterMode_Text_EffectText, StoreItemList, NO_INDEX, false))
		{
			Adapter->SetIndex(i);
		}
	}

	GfMenuItemAdapter::CreateFromList(MainLayAcc[TXT_store_item_info_fav_time], GfMenuItemAdapterMode_Time_EffectTime, StoreItemList, NO_INDEX, false);
	GfMenuItemAdapter::CreateFromList(MainLayAcc[TXT_sell_item_info_fav_time], GfMenuItemAdapterMode_Time_EffectTime, StoreItemList, NO_INDEX, false);

	CreateListener<StoreActionListener>(this, StoreLayAcc[LAY_store_action]);
	CreateListener<StoreListListener>(this, StoreLayAcc[LAY_store_list]);
	CreateListener<SellListListener>(this, StoreLayAcc[LAY_store_sell]);
	CreateListener<SellFilterListener>(this, StoreLayAcc[LAY_store_sell_filter]);

	ui::ObjAcc InnLayAcc = MainLayAcc[LAY_inn];

	CreateListener<InnActionListener>(this, InnLayAcc[LAY_inn_action]);

	GfMenuReferenceAdapter::Create(InnLayAcc[TXT_inn_action_money$01], SelectPriceRef, true);
	GfMenuReferenceAdapter::Create(InnLayAcc[TXT_inn_action_money$02], InnLongRestPriceRef, true);

	GfMenuObjUtil::CreateSyncPlugin(InnLayAcc[IMG_inn_action_cursor_base], InnLayAcc[LAY_inn_action_cursor], ui::ObjSyncFlag_PositionCenter | ui::ObjSyncFlag_Disp);
#ifdef SWITCH2_EDITION
	GfMenuObjUtil::CreateFitPlugin(InnLayAcc[IMG_inn_bg], InnLayAcc[LAY_inn_action], ui::ObjFitFlag_Additive | ui::ObjFitFlag_KeepWidth | ui::ObjFitFlag_LargeHeight, mm::Vec2i16(0, 28));
#else
	GfMenuObjUtil::CreateFitPlugin(InnLayAcc[IMG_inn_bg], InnLayAcc[LAY_inn_action], ui::ObjFitFlag_Additive | ui::ObjFitFlag_KeepWidth);
#endif

	ui::ObjAcc OrbLayAcc = MainLayAcc[LAY_orb];
	ui::ObjAcc OrbItemListLayAcc = OrbLayAcc[LAY_orb_item_list];
	uint32 OrbItemCount = OrbItemListLayAcc.CountChildren(LAY_orb_item$);

	for (uint32 i = 0; i < OrbItemCount; ++i)
	{
		ui::ObjAcc OrbItemAcc(OrbItemListLayAcc[LAY_orb_item$(i)]);

		if (GfMenuItemAdapter* Adapter = GfMenuItemAdapter::CreateFromList(OrbItemAcc[TXT_orb_item_name$(i)], GfMenuItemAdapterMode_Text_Name, OrbItemList, i, false))
		{
			Adapter->SetLinkDispObjHandle(OrbItemAcc[LAY_orb_item_contents$(i)]);
		}

		GfMenuItemAdapter::CreateFromList(OrbItemAcc[IMG_orb_item_icon$(i)], GfMenuItemAdapterMode_Img_IconAll, OrbItemList, i, false);
		GfMenuItemAdapter::CreateFromList(OrbItemAcc[IMG_orb_item_rare$(i)], GfMenuItemAdapterMode_Img_RareIcon, OrbItemList, i, false);
		GfMenuItemAdapter::CreateFromList(OrbItemAcc[TXT_orb_item_num$(i)], GfMenuItemAdapterMode_Num_Count, OrbItemList, i, false);
		GfMenuItemAdapter::CreateFromList(OrbItemAcc[TXT_orb_item_max$(i)], GfMenuItemAdapterMode_Num_CountMax, OrbItemList, i, false);
	}

	GfMenuObjUtil::CreateScrollbarPlugin(OrbItemListLayAcc[IMG_orb_item_scroll_bar], OrbItemList, IMG_orb_item_scroll_base, true);
	GfMenuItemAdapter::CreateFromList(OrbItemListLayAcc[TXT_orb_item_info], GfMenuItemAdapterMode_Text_Caption, OrbItemList, NO_INDEX, false);

	ui::ObjAcc OrbRecipeLayAcc = MainLayAcc[LAY_orb_rcp];
	uint32 OrbRecipeItemCount = OrbRecipeLayAcc.CountChildren(LAY_orb_rcp_item$);

	for (uint32 i = 0; i < OrbRecipeItemCount; ++i)
	{
		ui::ObjAcc OrbRecipeItemAcc(OrbLayAcc[LAY_orb_rcp_item$(i)]);

		if (GfMenuItemAdapter* Adapter = GfMenuItemAdapter::CreateFromList(OrbRecipeItemAcc[TXT_orb_rcp_item_name$(i)], GfMenuItemAdapterMode_Text_Name, OrbRecipeItemList, i, false))
		{
			Adapter->SetLinkDispObjHandle(OrbRecipeItemAcc[LAY_orb_rcp_item_contents$(i)]);
		}

		GfMenuItemAdapter::CreateFromList(OrbRecipeItemAcc[IMG_orb_rcp_item_icon$(i)], GfMenuItemAdapterMode_Img_IconAll, OrbRecipeItemList, i, false);
		GfMenuItemAdapter::CreateFromList(OrbRecipeItemAcc[IMG_orb_rcp_item_rare$(i)], GfMenuItemAdapterMode_Img_RareIcon, OrbRecipeItemList, i, false);
		GfMenuItemAdapter::CreateFromList(OrbRecipeItemAcc[TXT_orb_rcp_item_set_stock$(i)], GfMenuItemAdapterMode_Num_Count, OrbRecipeItemList, i, false);
		GfMenuReferenceAdapter::Create(OrbRecipeItemAcc[TXT_orb_rcp_item_set_num$(i)], OrbRecipeItemCountRef[i], false);
		GfMenuItemAdapter::CreateFromList(OrbRecipeItemAcc[TXT_orb_rcp_item_id_num$(i)], GfMenuItemAdapterMode_Num_Count, OrbRecipeItemList, i, false);
		GfMenuReferenceAdapter::Create(OrbRecipeItemAcc[TXT_orb_rcp_item_id_max$(i)], OrbRecipeItemCountRef[i], false);
	}

	GfMenuObjUtil::CreateScrollbarPlugin(OrbRecipeLayAcc[IMG_orb_rcp_scroll_bar], OrbRecipeItemList, IMG_orb_rcp_scroll_base, true);
	GfMenuReferenceAdapter::Create(OrbRecipeLayAcc[TXT_orb_rcp_rest_num], RequireCountRef, true);
	GfMenuReferenceAdapter::Create(OrbRecipeLayAcc[IMG_orb_rcp_rest_gauge], RequireCountRef, false);

	OrbRecipeLayAcc[IMG_orb_rcp_rest_gauge].SetGaugeMode(ui::ImageGaugeMode_Right);

	GfMenuReferenceAdapter::Create(OrbRecipeLayAcc[TXT_orb_rcp_rest_max], RequireMaxRef, false);

	CreateListener<OrbListListener>(this, OrbItemListLayAcc);
	CreateListener<OrbRecipeListener>(this, OrbRecipeLayAcc);

	ui::ObjAcc ExchangeLayAcc = MainLayAcc[LAY_exchange];
	uint32 ExchangeTaskCount = ExchangeLayAcc.CountChildren(LAY_exc_task$);

	for (uint32 i = 0; i < ExchangeTaskCount; ++i)
	{
		ui::ObjAcc TaskLayAcc(ExchangeLayAcc[LAY_exc_task$(i)]);

		if (GfMenuExchangeTaskAdapter* Adapter = GfMenuExchangeTaskAdapter::CreateFromList(TaskLayAcc[TXT_exc_task_name$(i)], GfMenuExchangeTaskAdapterMode_Text_Name, ExchangeTaskIdList, i, false))
		{
			Adapter->SetLinkDispObjHandle(TaskLayAcc[LAY_exec_task_contents$(i)]);
		}
	}

	GfMenuObjUtil::CreateScrollbarPlugin(ExchangeLayAcc[IMG_exc_task_scroll_bar], ExchangeTaskIdList, IMG_exc_task_scroll_base, true);

	ui::ObjAcc ExchangeObjectiveLayAcc = ExchangeLayAcc[LAY_exc_objective];
	uint32 ExchangeObjectiveItemCount = ExchangeObjectiveLayAcc.CountChildren(LAY_exc_obj_item$);

	for (uint32 i = 0; i < ExchangeObjectiveItemCount; ++i)
	{
		ui::ObjAcc ObjectiveItemLayAcc(ExchangeObjectiveLayAcc[LAY_exc_obj_item$(i)]);

		if (GfMenuItemAdapter* Adapter = GfMenuItemAdapter::CreateFromList(ObjectiveItemLayAcc[TXT_exc_obj_item_name$(i)], GfMenuItemAdapterMode_Text_Name, ExchangeItemList, i, false))
		{
			Adapter->SetLinkDispObjHandle(ObjectiveItemLayAcc[LAY_exc_obj_item_contents$(i)]);
		}

		GfMenuItemAdapter::CreateFromList(ObjectiveItemLayAcc[IMG_exc_obj_item_icon$(i)], GfMenuItemAdapterMode_Img_IconAll, ExchangeItemList, i, false);
		GfMenuReferenceAdapter::Create(ObjectiveItemLayAcc[TXT_exc_obj_item_stock$(i)], ExchangeItemCountRef[i], false);
		GfMenuItemAdapter::CreateFromList(ObjectiveItemLayAcc[TXT_exc_obj_item_cost$(i)], GfMenuItemAdapterMode_Num_Count, ExchangeItemList, i, false);
		GfMenuItemAdapter::CreateFromList(ObjectiveItemLayAcc[IMG_exc_obj_item_rare$(i)], GfMenuItemAdapterMode_Img_RareIcon, ExchangeItemList, i, false);
	}

	ui::ObjAcc ExchangeRewardLayAcc = ExchangeLayAcc[LAY_exc_reward];

	RewardMoneyRef->SetMin(0);
	RewardMoneyRef->SetMax(GF_GOLD_MAX);

	GfMenuReferenceAdapter::Create(ExchangeRewardLayAcc[TXT_exc_reward_money_num], RewardMoneyRef, false);

	uint32 ExchangeRewardItemCount = ExchangeRewardLayAcc.CountChildren(LAY_exc_reward_item$);

	for (uint32 i = 0; i < ExchangeRewardItemCount; ++i)
	{
		ui::ObjAcc RewardItemLayAcc(ExchangeRewardLayAcc[LAY_exc_reward_item$(i)]);

		if (GfMenuItemAdapter* Adapter = GfMenuItemAdapter::CreateFromList(RewardItemLayAcc[TXT_exc_reward_item_name$(i)], GfMenuItemAdapterMode_Text_Name, ItemGetItemList, i, false))
		{
			Adapter->SetLinkDispObjHandle(RewardItemLayAcc);
		}

		GfMenuItemAdapter::CreateFromList(RewardItemLayAcc[TXT_exc_reward_item_num$(i)], GfMenuItemAdapterMode_Num_Count, ItemGetItemList, i, false);
	}

	GfMenuReferenceAdapter::Create(ExchangeLayAcc[TXT_exc_obj_rest_num], RequireCountRef, true);
	GfMenuReferenceAdapter::Create(ExchangeLayAcc[IMG_exc_obj_rest_gauge], RequireCountRef, false);

	ExchangeLayAcc[IMG_exc_obj_rest_gauge].SetGaugeMode(ui::ImageGaugeMode_Right);

	GfMenuReferenceAdapter::Create(ExchangeLayAcc[TXT_exc_obj_rest_max], RequireMaxRef, false);

	if (GfMenuReferenceAdapter* Adapter = GfMenuReferenceAdapter::Create(ExchangeRewardLayAcc[IMG_exc_reward_quest_gauge], RewardCountRef, false))
	{
		Adapter->SetNumberInterpolateMode(0.2f);
	}

	ExchangeLayAcc[IMG_exc_reward_quest_gauge].SetGaugeMode(ui::ImageGaugeMode_Right);

	if (GfMenuReferenceAdapter* Adapter = GfMenuReferenceAdapter::Create(ExchangeLayAcc[TXT_exc_reward_quest_num], RewardCountRef, false))
	{
		Adapter->SetNumberInterpolateMode(0.2f);
	}

	if (GfMenuReferenceAdapter* Adapter = GfMenuReferenceAdapter::Create(ExchangeLayAcc[TXT_exc_reward_quest_max], RewardMaxRef, false))
	{
		Adapter->SetNumberInterpolateMode(0.2f);
	}

	CreateListener<ExchangeTaskListListener>(this, ExchangeLayAcc[LAY_exc_task_list]);

	ui::ObjAcc NumSelectLayAcc = MainLayAcc[LAY_num_select];

	GfMenuReferenceAdapter::Create(NumSelectLayAcc[TXT_num_select_value], SelectCountRef, true);
	GfMenuReferenceAdapter::Create(NumSelectLayAcc[TXT_num_select_total_price], SelectPriceRef, true);

	CreateListener<NumSelectListener>(this, NumSelectLayAcc);

	GfMenuCharDataAdapter::CreateFromReferenceBlade(MainLayAcc[IMG_char_bl], GfMenuCharDataAdapterMode_Img_BladeBustup, 0, false);

	GfMenuAdapterManager::EndCategory();

	BladeWeaponCallContext <<= GfMenuCallContext::Create(MM_TAG_CALL());

	GfMenuObj::Initialize();
}

void GfMenuObjShop::Finalize()
{
	mm::SafeRelease(ShopIdRef);
	mm::SafeRelease(ZoneIdRef);
	mm::SafeRelease(SelectCountRef);
	mm::SafeRelease(SelectPriceRef);
	mm::SafeRelease(InnLongRestPriceRef);
	mm::SafeRelease(RequireCountRef);
	mm::SafeRelease(RequireMaxRef);

	for (uint32 i = 0; i < mm::CountOf(OrbRecipeItemCountRef); ++i)
	{
		mm::SafeRelease(OrbRecipeItemCountRef[i]);
	}

	for (uint32 i = 0; i < mm::CountOf(ExchangeItemCountRef); ++i)
	{
		mm::SafeRelease(ExchangeItemCountRef[i]);
	}

	mm::SafeRelease(RewardMoneyRef);
	mm::SafeRelease(RewardCountRef);
	mm::SafeRelease(RewardMaxRef);
	mm::SafeRelease(OrbItemRef);

	GfMenuObj::Finalize();
}

void GfMenuObjShop::Update()
{
	Sequence.Update();

	if (bRefreshItemList)
	{
		RefreshItemList();

		bRefreshItemList = false;
	}

	if (bRefreshStock)
	{
		RefreshStock();

		bRefreshStock = false;
	}
}

void GfMenuObjShop::UpdateOrbRecipe()
{
	ui::ObjAcc OrbLayAcc = RootAcc[LAY_orb];

	OrbRecipeInfo = GfOrbRecipeInfo();

	if (not OrbItemList->IsEmpty())
	{
		uint32 EmptyOrbItemId = OrbItemList->GetSelectId();

		if (uint32 RecipeId = GfOrbRecipeUtil::GetRecipe(EmptyOrbItemId))
		{
			GfOrbRecipeUtil::GetRecipeInfo(OrbRecipeInfo, RecipeId);
		}
	}

	SendEvent(OrbLayAcc.SearchSibling(LAY_orb_rcp), GfMenuObjEvent_ShopOrbRecipeUpdate());
}

void GfMenuObjShop::RefreshItemList()
{
	if (not StoreItemList or not ShopId)
	{
		return;
	}

	if (ShopType == GfShopType_Store)
	{
		uint32 PrevSelectIndex = StoreItemList->GetIndex(true);
		GfItemType PrevSelectType = StoreItemList->GetSelectType();

		if (bSell)
		{
			for (uint32 i = 0; i < StoreItemList->GetSize(); ++i)
			{
				if (ui::ObjAcc ItemLayAcc = ui::ObjAcc(ItemObjList->GetContents(i)))
				{
					uint32 ItemId = StoreItemList->GetId(i, true);
					GfItemType ItemType = StoreItemList->GetType(i, true);

					if (GfMenuItemUtil::CanSellItem(ItemId, ShopId))
					{
						ItemLayAcc[TXT_sell_item_name$(i)].LoadDefaultColor();
					}
					else
					{
						ItemLayAcc[TXT_sell_item_name$(i)].SetColor("txt_disable");
					}

					ItemLayAcc[IMG_sell_item_select$(i)].SetDisp(i == PrevSelectIndex);
					ItemLayAcc[LAY_sell_item_text_stock$(i)].SetDisp(GfItemUtil::IsStackable(ItemType));
				}
			}
		}
		else
		{
			for (uint32 i = 0; i < StoreItemList->GetSize(); ++i)
			{
				if (ui::ObjAcc ItemLayAcc = ui::ObjAcc(ItemObjList->GetContents(i)))
				{
					uint32 ItemId = StoreItemList->GetId(i, true);

					if (GfMenuItemUtil::CanBuyItem(ItemId, ShopId))
					{
						ItemLayAcc[TXT_store_item_name$(i)].LoadDefaultColor();
					}
					else
					{
						ItemLayAcc[TXT_store_item_name$(i)].SetColor("txt_disable");
					}

					ItemLayAcc[IMG_store_item_select$(i)].SetDisp(i == PrevSelectIndex);
				}
			}
		}

		GfItemType NewSelectType = StoreItemList->GetSelectType();

		if (not mm::OneOf(NewSelectType, GfItemType_Accessory, GfItemType_Orb))
		{
			if (bSell and SellFilterIndex)
			{
				NewSelectType = SellFilterInfos[SellFilters[SellFilterIndex]].ItemType;
			}
			else
			{
				NewSelectType = GfItemType_None;
			}
		}

		GfMenuReference::SetItemType(NewSelectType);

		bool bFavorite = false;

		if (PrevSelectType and not StoreItemList->IsEmpty())
		{
			bFavorite = PrevSelectType == GfItemType_Favorite;
		}
		else if (not SellFilters.IsEmpty())
		{
			bFavorite = SellFilterInfos[SellFilters[SellFilterIndex]].ItemType == GfItemType_Favorite;
		}

		ui::ObjAcc StoreLayAcc = RootAcc[LAY_store];

		StoreLayAcc[LAY_store_item_info_nrm].SetDisp(not bFavorite);
		StoreLayAcc[LAY_store_item_info_fav].SetDisp(bFavorite);
		StoreLayAcc[LAY_store_sell_item_info_nrm].SetDisp(not bFavorite);
		StoreLayAcc[LAY_store_sell_item_info_fav].SetDisp(bFavorite);

		bool bShortInfo = true;

		if (PrevSelectType == GfItemType_Info and not bFavorite)
		{
			bShortInfo = GfItemUtil::GetBoxItemCount(StoreItemList->GetSelectId()) != 0;
		}

		StoreLayAcc[TXT_store_item_info_nrm].SetAlpha(bShortInfo ? 1.0f : 0.0f);
		StoreLayAcc[TXT_store_item_info_nrm_info].SetAlpha(bShortInfo ? 0.0f : 1.0f);

		StoreItemList->UpdateCount();
	}
	else if (ShopType == GfShopType_Exchange)
	{
		uint32 SelectTaskIndex = ExchangeTaskIdList->GetIndex(true);

		for (uint32 i = 0; i < ItemObjList->GetSize(); ++i)
		{
			if (ui::ObjAcc ItemLayAcc = ui::ObjAcc(ItemObjList->GetObj(i)))
			{
				ui::ObjAcc TaskNameTxtAcc = RootAcc[TXT_exc_task_name$(i)];
				uint32 TaskId = ExchangeTaskIdList->GetId(i, true);
				bool bCanGetReward = false;

				if (TaskId and GfGameUtilShop::CanExchange(TaskId))
				{
					if (CanGetExchangeTaskRewardItem(TaskId) or IsExchangeHomuraCook())
					{
						bCanGetReward = true;
					}
				}

				if (bCanGetReward)
				{
					TaskNameTxtAcc.LoadDefaultColor();
				}
				else
				{
					TaskNameTxtAcc.SetColor("txt_disable");
				}

				ItemLayAcc[IMG_exc_task_select$(i)].SetDisp(i == SelectTaskIndex);

				bool bComplete = false;

				if (ShopId == GfShopId_NoponstoneExchange and MNU_ShopChangeTask->IsValidRowId(TaskId))
				{
					if (uint32 RewardId = MNU_ShopChangeTask_Reward(TaskId))
					{
						GfQuestReward QuestReward;

						if (GfQuestUtil::GetReward(QuestReward, RewardId, false))
						{
							for (uint32 j = 0; j < GF_QUEST_REWARD_ITEM_MAX; ++j)
							{
								uint32 ItemId = QuestReward.ItemIds[j];

								if (ItemId and GfItemUtil::GetBoxItemCount(ItemId) != 0)
								{
									bComplete = true;

									break;
								}
							}
						}
					}
				}

				ItemLayAcc[IMG_exc_task_complete$(i)].SetDisp(bComplete);
			}
		}
	}
	else if (ShopType == GfShopType_Orb)
	{
		uint32 SelectIndex = OrbItemList->GetIndex(true);

		for (uint32 i = 0; i < ItemObjList->GetSize(); ++i)
		{
			ui::ObjAcc OrbItemLayAcc(ItemObjList->GetObj(i));
			ui::ObjAcc OrbItemNameTxtAcc = OrbItemLayAcc[TXT_orb_item_name$(i)];

			if (GfMenuItemUtil::CanCreateOrb(OrbItemList->GetId(i, true)) != GfMenuCanCreateOrbResult_OK)
			{
				OrbItemNameTxtAcc.SetColor("txt_disable");
			}
			else
			{
				OrbItemNameTxtAcc.LoadDefaultColor();
			}

			OrbItemLayAcc[IMG_orb_item_select$(i)].SetDisp(i == SelectIndex);
		}

		GfMenuReference::SetItemType(GfItemType_Orb);
	}
}

void GfMenuObjShop::RefreshStock()
{
	ui::ObjAcc StockNumLayAcc = RootAcc[LAY_stock_num];
	GfItemType ItemType = GfMenuReference::GetItemType();
	bool bDisp = false;

	if (ShopType == GfShopType_Store)
	{
		if (ItemType and bSell and SellFilterIndex)
		{
			ItemType = SellFilterInfos[SellFilters[SellFilterIndex]].ItemType;
		}

		bDisp = mm::OneOf(ItemType, GfItemType_Accessory, GfItemType_Orb);
	}
	else if (ShopType == GfShopType_Orb)
	{
		bDisp = ItemType == GfItemType_Orb;
	}

	StockNumLayAcc.SetDisp(bDisp);

	mm::Vec2i16 Position = StockNumLayAcc.GetPosition();

	Position.Y = StockNumDefaultHeight;

	if (ShopType == GfShopType_Orb)
	{
		Position.Y -= 39;
	}

	StockNumLayAcc.SetPosition(Position);
}

void GfMenuObjShop::RefreshFilterIcon()
{
	ui::ObjAcc SellFilterLayAcc = RootAcc[LAY_store_sell_filter];

	for (uint32 i = 0; i < SellFilters.GetSize(); ++i)
	{
		if (i == SellFilterIndex)
		{
			SellFilterLayAcc[IMG_store_sell_filter_icon$(i)].SetColorMul("sys_select");
		}
		else
		{
			SellFilterLayAcc[IMG_store_sell_filter_icon$(i)].LoadDefaultColor();
		}
	}
}

void GfMenuObjShop::RefreshOrbRecipeOperation()
{
	ui::ObjAcc OrbRecipeLayAcc = RootAcc[LAY_orb_rcp];

	if (OrbRecipeItemCounts.GetSize() == 0)
	{
		return;
	}

	uint32 RequireCount = RequireCountRef->GetValue();
	uint32 RequireMax = RequireMaxRef->GetValue();
	uint32 SelectItemCount = OrbRecipeItemCounts[OrbRecipeItemList->GetIndex()];
	uint32 SelectItemMax = OrbRecipeItemList->GetSelectContents().Count;

	GfMenuObjOperationInfo::SetActionEnable(OrbRecipeLayAcc, ui::InputActionType_Confirm, RequireCount == RequireMax);
	GfMenuObjOperationInfo::SetActionEnable(OrbRecipeLayAcc, ui::InputActionType_Action1, RequireCount < RequireMax and SelectItemCount < SelectItemMax);
	GfMenuObjOperationInfo::SetActionEnable(OrbRecipeLayAcc, ui::InputActionType_Action2, SelectItemCount > 0);

	for (uint32 i = 0; i < ORB_RECIPE_ITEM_PAGE_SIZE and i < OrbRecipeItemList->GetSize(); ++i)
	{
		uint32 ItemCount = OrbRecipeItemCounts[OrbRecipeItemList->GetIndexInPage(i)];
		uint32 ItemMax = OrbRecipeItemList->GetContents(OrbRecipeItemList->GetIndexInPage(i)).Count;

		OrbRecipeLayAcc[IMG_orb_rcp_item_set_r$(i)].SetAlpha((RequireCount >= RequireMax or ItemCount >= ItemMax) ? 0.5f : 1.0f);
		OrbRecipeLayAcc[IMG_orb_rcp_item_set_l$(i)].SetAlpha(ItemCount <= 0 ? 0.5f : 1.0f);
	}
}

void GfMenuObjShop::RefreshExchangeReward()
{
	if (ExchangeTaskIdList->IsEmpty())
	{
		return;
	}

	ui::ObjAcc ExchangeLayAcc = RootAcc[LAY_exchange];
	ui::ObjAcc RewardItemLayAcc = ExchangeLayAcc[LAY_exc_reward_item];
	ui::ObjAcc RewardQuestLayAcc = ExchangeLayAcc[LAY_exc_reward_quest];
	uint32 TaskId = ExchangeTaskIdList->GetSelectId();
	bool bRewardHide = false;

	if (MNU_ShopChangeTask->IsValidRowId(TaskId))
	{
		bRewardHide = MNU_ShopChangeTask_HideReward(TaskId);

		uint32 RewardMoney;

		if (GetExchangeTaskRewardItem(TaskId, RewardMoney))
		{
			RewardMoneyRef->SetValue(RewardMoney);

			RewardItemLayAcc.SetDisp(not bRewardHide);
			RewardQuestLayAcc.SetDisp(false);
		}
		else
		{
			RewardItemLayAcc.SetDisp(false);
			RewardQuestLayAcc.SetDisp(not bRewardHide);

			uint32 QuestCount;
			uint32 QuestMax;
			uint32 QuestItemId;
			uint32 QuestItemCategory;

			if (ExchangeQuestTaskInfo.QuestHandle and GfQuestTaskUtil::GetCount(ExchangeQuestTaskInfo, QuestMax, QuestCount, QuestItemId, QuestItemCategory))
			{
				RewardCountRef->SetValue(QuestCount);
				RewardCountRef->SetMax(QuestMax);
				RewardMaxRef->SetValue(QuestMax);
			}
		}
	}
	else
	{
		RewardItemLayAcc.SetDisp(false);
		RewardQuestLayAcc.SetDisp(false);
	}

	ExchangeLayAcc[TXT_exc_reward_quest_index].SetDisp(RewardQuestLayAcc.IsDisp());
	ExchangeLayAcc[TXT_exc_reward_item_list_index].SetDisp(RewardItemLayAcc.IsDisp());
	ExchangeLayAcc[LAY_exc_reward_secret].SetDisp(bRewardHide);
}

void GfMenuObjShop::OpenNumSelect(ui::ObjHandle InReturnObjHandle, uint32 InItemId, GfItemHandle InItemHandle, bool bInSell)
{
	NumSelectReturnObjHandle = InReturnObjHandle;
	NumSelectItemHandle = InItemHandle;

	SendEvent(RootAcc[LAY_num_select], GfMenuObjEvent_ShopNumSelectOpen(InItemId, bInSell));
}

void GfMenuObjShop::SetupSellItemList()
{
	GfMenuItemListBoxParams ItemListParams;

	ItemListParams.PageRowSize = ItemObjList->GetSize();
	ItemListParams.bPageScroll = true;
	ItemListParams.bSell = true;
	ItemListParams.bNoEquip = true;

	if (uint32 SellFilter = SellFilters[SellFilterIndex])
	{
		ItemListParams.Type = SellFilterInfos[SellFilter].ItemType;

		StoreItemList->SetupFromBox(ItemListParams);
	}
	else
	{
		StoreItemList->Initialize(GfMem_Program, ItemListParams);

		for (uint32 i = 1; i < mm::CountOf(SellFilterInfos); ++i)
		{
			ItemListParams.Type = SellFilterInfos[i].ItemType;

			StoreItemList->AddFromBox(ItemListParams);
		}
	}
}

void GfMenuObjShop::SetupExchangeItemList()
{
	ui::ObjAcc ObjectiveLayAcc = RootAcc[LAY_exc_objective];

	GfMenuItemListShopExchangeParams ItemListParams;

	ItemListParams.PageRowSize = EXCHANGE_ITEM_PAGE_SIZE;
	ItemListParams.TaskId = ExchangeTaskIdList->GetSelectId();

	ExchangeItemList->Clear();
	ExchangeItemList->SetupFromShopExchange(ItemListParams);

	uint32 RequireCount = 0;
	uint32 RequireMax = 0;

	for (uint32 i = 0; i < ExchangeItemList->GetSize(); ++i)
	{
		const GfMenuItemInfo& ItemInfo = ExchangeItemList->GetContents(i);
		uint32 ItemCount = GfItemUtil::GetBoxItemCount(ItemInfo.Id);

		ExchangeItemCountRef[i]->SetValue(ItemCount);
		ExchangeItemCountRef[i]->SetMin(0);
		ExchangeItemCountRef[i]->SetMax(GF_ITEM_STACK_MAX);

		RequireCount += mm::Math::Min(ItemCount, ItemInfo.Count);
		RequireMax += ItemInfo.Count;

		ui::ObjAcc ItemCostLayAcc(ObjectiveLayAcc[TXT_exc_obj_item_cost$(i)]);

		if (ItemCount < ItemInfo.Count)
		{
			ItemCostLayAcc.SetColor("txt_warning");
		}
		else
		{
			ItemCostLayAcc.LoadDefaultColor();
		}
	}

	RequireCountRef->SetValue(mm::Math::Min(RequireCount, RequireMax));
	RequireCountRef->SetMax(RequireMax);
	RequireMaxRef->SetValue(RequireMax);
}

void GfMenuObjShop::SetGuideText(uint32 InId)
{
	ui::ObjAcc GuideTxtAcc = RootAcc[TXT_common_guide];

	GuideTxtAcc.SetText(ui::Str(menu_operation_guide, MNU_Msg_OperationGuide_name(InId)));
	GuideTxtAcc.SetDisp(true);

	StartControl(GuideTxtAcc, GfMenuControlBuilder()
		.Duration(0.2f)
		.Motion("cmn_fade_motion_lr", "fade_in_l")
		.StartDefault());

	GuideId = InId;
}

void GfMenuObjShop::ReqRefreshItemList(bool bInRefreshStock)
{
	bRefreshItemList = true;
	bRefreshStock = bInRefreshStock;
}

bool GfMenuObjShop::SeqWaitExchange()
{
	if (GfMenuManager::IsOpenCommonWindow())
	{
		return false;
	}

	if (GfMenuManager::GetCommonWindowResult())
	{
		GetItemResult = 2;
	}
	else
	{
		ResultValue1 = 1;
		ResultValue2 = 0;

		uint32 TaskId = ExchangeTaskIdList->GetSelectId();

		if (not IsExchangeHomuraCook() or CanGetExchangeTaskRewardItem(TaskId))
		{
			GfGameUtilShop::Exchange(TaskId, ShopTableId);

			SetupExchangeItemList();
			ReqRefreshItemList(false);
			RefreshExchangeReward();
		}
		else
		{
			ItemGetItemList->Clear();
		}

		GetItemResult = 1;
	}

	return true;
}

bool GfMenuObjShop::SeqWaitOrbCreate()
{
	if (GfMenuManager::IsOpenCommonWindow())
	{
		return false;
	}

	if (GfMenuManager::GetCommonWindowResult())
	{
		GetItemResult = 2;
	}
	else
	{
		uint32 EmptyOrbItemId = OrbItemList->GetSelectId();
		mm::InlineVector<GfOrbRecipeItemInfo, 128> RecipeItems;
		bool bCreate = false;

		if (OrbRecipeInfo.Type == GfOrbRecipeType_Item)
		{
			if (GfOrbRecipeUtil::IsEnableRecipe(OrbRecipeInfo.Id))
			{
				bCreate = true;

				for (const GfOrbRecipeItemInfo& RecipeItemInfo : OrbRecipeInfo.Items)
				{
					RecipeItems.Add(RecipeItemInfo);
				}
			}
		}
		else
		{
			for (uint32 i = 0; i < OrbRecipeItemList->GetSize(); ++i)
			{
				if (uint32 Count = OrbRecipeItemCounts[i])
				{
					GfOrbRecipeItemInfo& RecipeItemInfo = RecipeItems.Add();

					RecipeItemInfo.Id = OrbRecipeItemList->GetId(i);
					RecipeItemInfo.Count = Count;
				}
			}

			if (GfOrbRecipeUtil::IsEnableRecipe(OrbRecipeInfo.Id, RecipeItems))
			{
				bCreate = true;
			}
		}

		if (bCreate)
		{
			GfOrbRecipeUtil::ExecRecipe(EmptyOrbItemId, RecipeItems);

			GetItemOrbItemId = GfOrbRecipeUtil::GetEquipOrb(EmptyOrbItemId);

			OrbItemList->DecItemIndex(OrbItemList->GetIndex(), 1, false);

			ui::ObjAcc OrbItemListLayAcc = RootAcc[LAY_orb_item_list];

			ResetInputSelect(OrbItemListLayAcc);
			SetupInputSelect(OrbItemListLayAcc, OrbItemList);

			ResultValue1 = 1;
			ResultValue2 = 0;

			GfMenuObjUtil::PlaySe(GfMenuSeId_OrbCreate);
		}

		GetItemResult = 1;
	}

	return true;
}

bool GfMenuObjShop::SeqItemGet(uint32& InOutState)
{
	if (GetItemResult != 1)
	{
		return true;
	}

	if (InOutState == 0)
	{
		GetItemCallContext->Reset();

		if (ShopType == GfShopType_Exchange)
		{
			if (not ItemGetItemList->IsEmpty())
			{
				GfMenuObjCommonText::OpenGetItem(GetItemCallContext, ItemGetItemList);
			}
		}
		else if (ShopType == GfShopType_Orb and GetItemOrbItemId)
		{
			ItemGetItemList->Initialize(GfMem_Program, ui::ListInfoParams());

			GfMenuItemInfo ItemInfo;

			ItemInfo.Id = GetItemOrbItemId;
			ItemInfo.Type = GfItemType_Orb;
			ItemInfo.Count = 1;

			ItemGetItemList->AddItem(ItemInfo, false);
			GetItemCallContext->Reset();

			GfMenuObjCommonText::OpenGetItem(GetItemCallContext, ItemGetItemList);

			GetItemOrbItemId = 0;
		}

		if (not GetItemCallContext->IsActive())
		{
			return true;
		}

		GfMenuObjUtil::PlaySe(GfMenuSeId_GetItem);

		InOutState++;
	}

	if (not GetItemCallContext->IsTerm())
	{
		return false;
	}

	if (ShopType == GfShopType_Exchange)
	{
		ReqRefreshItemList(false);
	}

	return true;
}

bool GfMenuObjShop::SeqEndDialog()
{
	if (DialogReturnObjHandle)
	{
		SendEvent(DialogReturnObjHandle, GfMenuObjEvent_ShopReturn());
	}

	return true;
}

bool GfMenuObjShop::SeqWaitLoadBladeWeapon()
{
	BladeWeaponCallContext->Reset();

	if (not GfMenuObjBladeWeapon::Attach(BladeWeaponCallContext))
	{
		return false;
	}

	Sequence.Call(&GfMenuObjShop::SeqWaitEnddBladeWeapon);

	return true;
}

bool GfMenuObjShop::SeqWaitEnddBladeWeapon()
{
	if (not BladeWeaponCallContext->IsTerm())
	{
		return false;
	}

	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];

	SendEvent(MainLayAcc[LAY_store_action], GfMenuObjEvent_ShopEnable());

	return true;
}

bool GfMenuObjShop::SeqStartSleepFade()
{
	GfSequentialPlay::ExecPushPause(GfPauseFlag_Play | GfPauseFlag_GameSe | GfPauseFlag_Time | GfPauseFlag_Menu);

	GfSmallComAchievement::CreateTotal(GfStatsId_Stay, 1);

	GfSmallComFieldVoice::CreateExitInn();
	GfDataUtil::SetRandomInn();

	Sequence.Call(&GfMenuObjShop::SeqWaitSleepFade);
	Sequence.Call(&GfMenuObjShop::SeqStartLevelUp);

	return true;
}

bool GfMenuObjShop::SeqWaitSleepFade(uint32& InOutState)
{
	if (InOutState == 0)
	{
		GfMenuFade::SetFade(2, 30, mm::Col4::Black);

		InOutState++;

		return false;
	}

	if (GfMenuFade::IsFading(2))
	{
		return false;
	}

	return true;
}

bool GfMenuObjShop::SeqStartLevelUp()
{
	if (bInnLongRest)
	{
		if (GfGameUtilCloudSea::GetType() == GfCloudSeaType_Low)
		{
			GfGameUtilCloudSea::SetType(GfCloudSeaType_High);
		}
		else
		{
			GfGameUtilCloudSea::SetType(GfCloudSeaType_Low);
		}

		bInnLongRest = false;
	}

	GfMenuManager::OpenFullscreen(GfMenuFullscreenType_LevelUp, true, true);

	Sequence.Call(&GfMenuObjShop::SeqWaitLevelUp);
	Sequence.Call(&GfMenuObjShop::SeqEnd);

	return true;
}

bool GfMenuObjShop::SeqWaitLevelUp()
{
	if (GfMenuManager::IsOpenFullscreen())
	{
		return false;
	}

	return true;
}

bool GfMenuObjShop::SeqEnd()
{
	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];

	GfSequentialPlay::ExecPopPause();

	if (ResultValue1)
	{
		AddResultCallContext(MainLayAcc, ResultValue1, ResultValue2);
	}

	TermCallContext(MainLayAcc);

	return true;
}

ui::ObjHandle GfMenuObjShop::GetShopSubLayer(ui::ObjAcc InMainLayAcc)
{
	switch (ShopType)
	{
		case GfShopType_Store:
			return InMainLayAcc[LAY_store];
		case GfShopType_Exchange:
			return InMainLayAcc[LAY_exchange];
		case GfShopType_Inn:
			return InMainLayAcc[LAY_inn];
		case GfShopType_Orb:
			return InMainLayAcc[LAY_orb];
	}

	return ui::ObjHandle();
}

ui::ObjHandle GfMenuObjShop::GetShopSubActLayer(ui::ObjAcc InSubLayAcc)
{
	switch (ShopType)
	{
		case GfShopType_Store:
			return InSubLayAcc[LAY_store_action];
		case GfShopType_Exchange:
			return InSubLayAcc[LAY_exc_task_list];
		case GfShopType_Inn:
			return InSubLayAcc[LAY_inn_action];
		case GfShopType_Orb:
			return InSubLayAcc[LAY_orb_item_list];
	}

	return ui::ObjHandle();
}

bool GfMenuObjShop::GetExchangeTaskRewardItem(uint32 InTaskId, uint32& OutMoney)
{
	uint32 RewardId = MNU_ShopChangeTask_Reward(InTaskId);
	GfMenuItemListQuestRewardParams ItemListParams;

	ItemListParams.PageRowSize = 4;
	ItemListParams.RewardId = RewardId;

	ItemGetItemList->Clear();
	ItemGetItemList->SetupFromQuestReward(ItemListParams);

	GfQuestReward QuestReward;

	if (not GfQuestUtil::GetReward(QuestReward, RewardId, false))
	{
		return false;
	}

	OutMoney = QuestReward.Money;

	return QuestReward.Money or not ItemGetItemList->IsEmpty();
}

bool GfMenuObjShop::CanGetExchangeTaskRewardItem(uint32 InTaskId)
{
	if (not MNU_ShopChangeTask->IsValidRowId(InTaskId))
	{
		return false;
	}

	uint32 RewardId = MNU_ShopChangeTask_Reward(InTaskId);

	if (not RewardId)
	{
		return true;
	}

	GfQuestReward QuestReward;

	if (not GfQuestUtil::GetReward(QuestReward, RewardId, false))
	{
		return true;
	}

	for (uint32 i = 0; i < GF_QUEST_REWARD_ITEM_MAX; ++i)
	{
		if (uint32 ItemId = QuestReward.ItemIds[i])
		{
			if (not GfItemUtil::IsEnableAddItemBox(ItemId, QuestReward.ItemAmounts[i]))
			{
				return false;
			}
		}
	}

	return true;
}

bool GfMenuObjShop::IsExchangeHomuraCook() const
{
	if (GfDataUtil::GetScenario() == GF_SCENARIO(2, 25))
	{
		switch (ShopId)
		{
			case GfShopId_HomuraCooking1:
			case GfShopId_HomuraCooking2:
			case GfShopId_HomuraCooking3:
				return true;
		}
	}

	return false;
}

bool GfMenuObjShop::IsAccessoryItemLimit() const
{
	return GfItemUtil::GetBoxItemCountByType(GfItemType_Accessory) >= GfItemUtil::GetBoxItemMaxByType(GfItemType_Accessory);
}

bool GfMenuObjShop::IsShopWeaponChip() const
{
	return ShopType == GfShopType_Store and ShopIconId == GfIconId_ShopWeaponChip;
}

void GfMenuObjShop::MainListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc MainLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case GfMenuObjEvent_ShopOpen::EventType:
		{
			const GfMenuObjEvent_ShopOpen& Event = InEvent.As<GfMenuObjEvent_ShopOpen>();

			This->ShopId = Event.ShopId;
			This->SpecialShopId = GetSpecialShop(This->ShopId);
			This->ShopType = GfDataShop::GetType(This->ShopId);
			This->ShopTableId = GfDataShop::GetTableId(This->ShopId);
			This->ShopIconId = GfDataShop::GetIcon(This->ShopId);

			GfMenuReference::SetShop(This->ShopId);

			switch (This->ShopType)
			{
				case GfShopType_Store:
				case GfShopType_Inn:
					MainLayAcc[LAY_location].SetDisp(true);
					MainLayAcc[LAY_index_money].SetDisp(true);
					break;
				case GfShopType_Exchange:
				case GfShopType_Orb:
					MainLayAcc[LAY_location].SetDisp(false);
					MainLayAcc[LAY_index_money].SetDisp(false);
					break;
			}

			This->ResultValue1 = 0;
			This->ResultValue2 = 0;

			MainLayAcc[TXT_common_guide].SetDisp(false);

			This->GuideId = 0;

			bool bQuest = false;

			switch (This->ShopType)
			{
				case GfShopType_Exchange:
				{
					MainLayAcc[TXT_exc_task_index].SetDisp(false);
					MainLayAcc[TXT_exc_task_index_quest].SetDisp(false);
					MainLayAcc[TXT_exc_task_index_cook].SetDisp(false);
					MainLayAcc[TXT_exc_task_index_craft].SetDisp(false);

					GfMenuIdListShopExchangeParams TaskIdListParams;

					TaskIdListParams.PageRowSize = EXCHANGE_TASK_PAGE_SIZE;
					TaskIdListParams.bPageScroll = true;
					TaskIdListParams.ShopId = This->ShopId;

					This->ExchangeTaskIdList->SetupShopExchangeTask(TaskIdListParams);
					This->ExchangeTaskIdList->SetIndex(0);
					This->ExchangeQuestTaskInfo = GfQuestTaskInfo();

					uint32 PurposeId = 0;

					if (not This->ExchangeTaskIdList->IsEmpty())
					{
						PurposeId = MNU_ShopChange_LinkQuestTask(This->ShopTableId);
					}

					if (PurposeId)
					{
						GfQuestHandle QuestHandle = GfQuestManager::GetOrderQuestByPurposeId(PurposeId);
						uint32 TaskIndex = MNU_ShopChange_LinkQuestTaskID(This->ShopTableId);

						if (ui::Str TaskLogText = ui::Str(GfDataQuest::GetTaskTextSheet(PurposeId), GfQuestListAcc::GetTaskLogTextId(PurposeId, TaskIndex)))
						{
							MainLayAcc[TXT_exc_reward_quest_task].SetText(TaskLogText);
						}

						This->ExchangeQuestTaskInfo = GfQuestTaskUtil::GetInfo(QuestHandle, TaskIndex, PurposeId);

						bQuest = true;
						MainLayAcc[TXT_exc_task_index_quest].SetDisp(true);

						This->ExchangeType = GfMenuShopExchangeType_Quest;
					}
					else if (This->ShopIconId == GfIconId_ShopExchangeQuest)
					{
						bQuest = true;
						MainLayAcc[TXT_exc_task_index_quest].SetDisp(true);

						This->ExchangeType = GfMenuShopExchangeType_Quest;
					}
					else if (This->ShopIconId == GfIconId_ShopExchangeCook)
					{
						MainLayAcc[TXT_exc_task_index_cook].SetDisp(true);

						This->ExchangeType = GfMenuShopExchangeType_Cook;
					}
					else if (This->ShopIconId == GfIconId_ShopExchangeCraft)
					{
						MainLayAcc[TXT_exc_task_index_craft].SetDisp(true);

						This->ExchangeType = GfMenuShopExchangeType_Craft;
					}
					else
					{
						MainLayAcc[TXT_exc_task_index].SetDisp(true);

						This->ExchangeType = GfMenuShopExchangeType_None;
					}

					This->RewardCountRef->SetMin(0);
					This->RewardCountRef->SetMax(9999);
					This->RewardMaxRef->SetMin(0);
					This->RewardMaxRef->SetMax(9999);

					This->SetupExchangeItemList();

					break;
				}
				case GfShopType_Inn:
				{
					uint32 InnPrice = GfGameUtilShop::GetInnPrice(This->ShopId);

					if (InnPrice)
					{
						uint32 Money = GfDataUtil::GetMoney();

						This->SelectPriceRef->SetValue(InnPrice);
						This->InnLongRestPriceRef->SetValue(InnPrice * 2);

						if (Money >= InnPrice)
						{
							MainLayAcc[TXT_inn_action$01].LoadDefaultColor();
						}
						else
						{
							MainLayAcc[TXT_inn_action$01].SetColor("txt_disable");
						}

						if (Money >= InnPrice * 2)
						{
							MainLayAcc[TXT_inn_action$02].LoadDefaultColor();
						}
						else
						{
							MainLayAcc[TXT_inn_action$02].SetColor("txt_disable");
						}
					}
					else
					{
						This->ResultValue1 = 1;
						This->ResultValue2 = 0;

						This->Sequence.Clear();
						This->Sequence.Call(&GfMenuObjShop::SeqStartSleepFade);

						MainLayAcc.SetSuspend(false);
					}

					break;
				}
				case GfShopType_Orb:
				{
					This->SortIndex = 0;

					uint32 SortId = GfMenuObjSort::GetSortId(GfMenuSortGroupId_EmptyOrb, This->SortIndex);

					GfMenuObjSort::SetSortLabelText(MainLayAcc[TXT_orb_item_sort_label], SortId);

					break;
				}
			}

			GfMenuObjOperationInfo::Open();
			GfMenuObjOperationInfo::SetGuideDisp(false);

			This->ShopIdRef->SetValue(This->ShopId);
			This->ZoneIdRef->SetValue(GfGameManager::GetMapZoneId());

			SendEvent(MainLayAcc[LAY_common], GfMenuObjEvent_Open(), mm::Math::Rcp(ml::FRAME_RATE / 2));
			SendEvent(This->GetShopSubLayer(MainLayAcc), GfMenuObjEvent_Open(), mm::Math::Rcp(ml::FRAME_RATE / 2));

			GfMenuReference::SetItemType(GfItemType_None);

			This->RefreshStock();

			MainLayAcc[LAY_index_normal].SetDisp(not bQuest);
			MainLayAcc[LAY_index_quest].SetDisp(bQuest);
			MainLayAcc[LAY_common].SetAlpha(1.0f);

			MainLayAcc.SetSuspend(false);

			break;
		}
		case GfMenuObjEvent_Close::EventType:
		{
			SendEvent(MainLayAcc[LAY_common], GfMenuObjEvent_Close());
			SendEvent(This->GetShopSubLayer(MainLayAcc), GfMenuObjEvent_Close());

			GfMenuReference::SetItemType(GfItemType_None);

			This->RefreshStock();

			GfMenuObjOperationInfo::Close();

			break;
		}
		case GfMenuObjEvent_ShopExit::EventType:
		{
			GfMenuReference::SetShop(0);

			if (This->ResultValue1)
			{
				AddResultCallContext(MainLayAcc, This->ResultValue1, This->ResultValue2);
			}

			if (not This->Sequence.IsRunning())
			{
				TermCallContext(MainLayAcc);

				MainLayAcc.SetSuspend(true);
			}

			break;
		}
		case GfMenuObjEvent_ShopDispBlade::EventType:
		{
			const GfMenuObjEvent_ShopDispBlade& Event = InEvent.As<GfMenuObjEvent_ShopDispBlade>();
			ui::ObjAcc CharLayAcc = MainLayAcc[LAY_char];

			if (Event.bDisp)
			{
				SetCommonFadeIn(CharLayAcc, GfMenuCommonFadeType_Alpha, 2);
			}
			else
			{
				SetCommonFadeOut(CharLayAcc, GfMenuCommonFadeType_Alpha, 2);
			}

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}

void GfMenuObjShop::SubListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc SubLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			SubLayAcc.SetDisp(false);

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (Event.Param == 1)
			{
				SendEvent(This->GetShopSubActLayer(SubLayAcc), GfMenuObjEvent_ShopEnable());
			}
			else if (Event.Param == 2)
			{
				SendEvent(This->GetShopSubActLayer(SubLayAcc), GfMenuObjEvent_ShopExit());
			}

			break;
		}
		case GfMenuObjEvent_Open::EventType:
		{
			SubLayAcc.SetDisp(true);

			GfMenuControlBuilder ControlBuilder;

			switch (This->ShopType)
			{
				case GfShopType_Store:
				case GfShopType_Inn:
					ControlBuilder.Duration(GetControlMotionDuration("cmn_fade_motion_lr", "fade_in_l"));
					ControlBuilder.Curve(ui::CurveType_Sin90);
					ControlBuilder.FadeIn();
					break;
				case GfShopType_Exchange:
				case GfShopType_Orb:
					ControlBuilder.Motion("cmn_fade_motion_lr", "fade_in_l");
					ControlBuilder.StartDefault();
					ControlBuilder.EndDefault();
					break;
			}

			ControlBuilder.EventParam(1);

			StartControl(SubLayAcc, ControlBuilder);

			switch (This->ShopType)
			{
				case GfShopType_Store:
				{
					SubLayAcc[LAY_store_action].SetDisp(true);
					SubLayAcc[LAY_store_list].SetDisp(false);
					SubLayAcc[LAY_store_action_cursor].SetDisp(false);
					SubLayAcc[TXT_store_action_buy].LoadDefaultColor();
					SubLayAcc[TXT_store_action_sell].LoadDefaultColor();

					This->ItemObjList->Clear();

					This->SellFilterIndex = 0;
					This->SetGuideText(GfMenuOperationGuideId_BuySell);

					break;
				}
				case GfShopType_Exchange:
				{
					This->ItemObjList->Clear();
					This->ItemObjList->PickupObj(SubLayAcc, LAY_exc_task$);

					for (uint32 i = 0; i < This->ItemObjList->GetSize(); ++i)
					{
						SubLayAcc[IMG_exc_task_select$(i)].SetDisp(false);
					}

					This->RefreshExchangeReward();

					break;
				}
				case GfShopType_Inn:
				{
					This->ActionObjList->Clear();
					This->ActionObjList->AddObj(SubLayAcc[LAY_inn_select_item$01]);

					if (GfGameUtilCloudSea::IsEnableChangeInn())
					{
						SubLayAcc[LAY_inn_select_item$02].SetDisp(true);
						SubLayAcc.SetLayout(SubLayAcc[LAY_inn_select_item_back], "inn_tag3");

						This->ActionObjList->AddObj(SubLayAcc[LAY_inn_select_item$02]);
					}
					else
					{
						SubLayAcc[LAY_inn_select_item$02].SetDisp(false);
						SubLayAcc.SetLayout(SubLayAcc[LAY_inn_select_item_back], "inn_tag2");
					}

					This->ActionObjList->AddObj(SubLayAcc[LAY_inn_select_item_back]);
					This->ActionObjList->SetIndex(This->ActionObjList->GetSize() - 1);

					SubLayAcc[LAY_inn_action_cursor].SetDisp(false);

					break;
				}
				case GfShopType_Orb:
				{
					This->ItemObjList->Clear();
					This->ItemObjList->PickupObj(SubLayAcc, LAY_orb_item$);

					GfMenuItemListBoxParams ItemListParams;

					ItemListParams.PageRowSize = This->ItemObjList->GetSize();
					ItemListParams.bPageScroll = true;
					ItemListParams.Type = GfItemType_EmptyOrb;
					ItemListParams.bEmptyStack = true;

					This->OrbItemList->SetupFromBox(ItemListParams);
					This->OrbItemList->SetIndex(0);

					uint32 SortId = GfMenuObjSort::GetSortId(GfMenuSortGroupId_EmptyOrb, 0);

					This->OrbItemList->Sort(SortId, false);

					for (uint32 i = 0; i < This->ItemObjList->GetSize(); ++i)
					{
						ui::ObjAcc ItemLayAcc(This->ItemObjList->GetObj(i));

						ItemLayAcc[IMG_orb_item_select$(i)].SetDisp(false);
					}

					This->RequireCountRef->SetMin(0);
					This->RequireCountRef->SetMax(GF_ITEM_STACK_MAX);

					for (uint32 i = 0; i < mm::CountOf(This->OrbRecipeItemCountRef); ++i)
					{
						This->OrbRecipeItemCountRef[i]->SetValue(0);
						This->OrbRecipeItemCountRef[i]->SetMin(0);
						This->OrbRecipeItemCountRef[i]->SetMax(GF_ITEM_STACK_MAX);
					}

					ui::ObjAcc ItemListLayAcc = SubLayAcc[LAY_orb_item_list];

					if (not This->OrbItemList->IsEmpty())
					{
						This->ItemObjList->Clear();
						This->ItemObjList->PickupObj(SubLayAcc, LAY_orb_item$);

						ResetInputSelect(ItemListLayAcc);
						SetupInputSelect(ItemListLayAcc, This->OrbItemList);
					}
					else
					{
						SetupInputSelect(ItemListLayAcc, NO_INDEX, 0);
					}

					This->UpdateOrbRecipe();

					break;
				}
			}

			This->ReqRefreshItemList(false);

			break;
		}
		case GfMenuObjEvent_Close::EventType:
		{
			GfMenuControlBuilder ControlBuilder;

			switch (This->ShopType)
			{
				case GfShopType_Store:
				case GfShopType_Inn:
					ControlBuilder.Duration(GetControlMotionDuration("cmn_fade_motion_lr", "fade_out_l"));
					ControlBuilder.Curve(ui::CurveType_Sin90);
					ControlBuilder.FadeOut();
					ControlBuilder.EndHide();
					break;
				case GfShopType_Exchange:
				case GfShopType_Orb:
					ControlBuilder.Motion("cmn_fade_motion_lr", "fade_out_l");
					ControlBuilder.StartDefault();
					ControlBuilder.EndDefault();
					ControlBuilder.EndHide();
					break;
			}

			ControlBuilder.EventParam(2);

			StartControl(SubLayAcc, ControlBuilder);

			switch (This->ShopType)
			{
				case GfShopType_Store:
					SubLayAcc[LAY_store_action_cursor].SetDisp(false);
					break;
				case GfShopType_Inn:
					SubLayAcc[LAY_inn_action_cursor].SetDisp(false);
					break;
			}

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}

void GfMenuObjShop::CommonListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc CommonLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			CommonLayAcc.SetDisp(false);

			DisableInput(CommonLayAcc);

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (Event.Param == 2)
			{
				SendEvent(This->RootAcc[LAY_main], GfMenuObjEvent_ShopExit());

				CommonLayAcc.SetDisp(false);
			}

			break;
		}
		case GfMenuObjEvent_Open::EventType:
		{
			CommonLayAcc.SetDisp(true);
			CommonLayAcc[IMG_common_bg].StartAnimation("fade_in");
			CommonLayAcc[LAY_index].SetDisp(true);

			StartControl(CommonLayAcc[LAY_index], GfMenuControlBuilder()
				.Motion("cmn_fade_motion_up_down", "fade_in_up")
				.StartDefault()
				.EventObj(CommonLayAcc)
				.EventParam(1));

			break;
		}
		case GfMenuObjEvent_Close::EventType:
		{
			CommonLayAcc[IMG_common_bg].StartAnimation("fade_out");

			StartControl(CommonLayAcc[LAY_index], GfMenuControlBuilder()
				.Motion("cmn_fade_motion_up_down", "fade_out_up")
				.StartDefault()
				.EndDefault()
				.EndHide()
				.EventObj(CommonLayAcc)
				.EventParam(2));

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}

void GfMenuObjShop::StoreActionListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc StoreActionLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			DisableInput(StoreActionLayAcc);

			Index = 0;
			bFadeIn = true;

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (Event.Param == 1)
			{
				SendEvent(StoreActionLayAcc, GfMenuObjEvent_ShopEnable());
			}
			else if (Event.Param == 2)
			{
				bFadeIn = true;

				StoreActionLayAcc.SetDisp(false);
				StoreActionLayAcc.SetAlpha(1.0f);
			}

			break;
		}
		case ui::ObjEvent_InputSelect::EventType:
		{
			const ui::ObjEvent_InputSelect& Event = InEvent.As<ui::ObjEvent_InputSelect>();

			if (Event.Index != NO_INDEX)
			{
				if (Event.PrevIndex != NO_INDEX)
				{
					ui::ObjAcc PrevSelectTxtLayAcc(This->ActionObjList->GetSelectObj());

					PrevSelectTxtLayAcc.LoadDefaultColor();
				}

				This->ActionObjList->SetIndex(Event.Index);

				ui::ObjAcc SelectTxtAcc(This->ActionObjList->GetSelectObj());

				SelectTxtAcc.SetColor("txt_normal");

				GfMenuObjUtil::DockPos(StoreActionLayAcc[IMG_store_action_cursor_l], SelectTxtAcc, ui::DockMode_Left, true);
				GfMenuObjUtil::AddPos(StoreActionLayAcc[IMG_store_action_cursor_l], -10, 0);
				GfMenuObjUtil::DockPos(StoreActionLayAcc[IMG_store_action_cursor_r], SelectTxtAcc, ui::DockMode_Right, true);
				GfMenuObjUtil::AddPos(StoreActionLayAcc[IMG_store_action_cursor_r], 10, 0);

				StoreActionLayAcc[LAY_store_action_cursor].SetDisp(true);

				Index = Event.Index;

				if (Event.PrevIndex != NO_INDEX and Event.Index != Event.PrevIndex)
				{
					GfMenuObjUtil::PlaySeCursor();
				}
			}

			break;
		}
		case ui::ObjEvent_InputAction::EventType:
		{
			const ui::ObjEvent_InputAction& Event = InEvent.As<ui::ObjEvent_InputAction>();

			if (Event.Action == ui::InputActionType_Confirm)
			{
				if (Event.SelectIndex == 0)
				{
					SendEvent(StoreActionLayAcc.SearchSibling(LAY_store_list), GfMenuObjEvent_ShopEnable());
				}
				else if (Event.SelectIndex == 1)
				{
					This->SellFilterIndex = 0;
					This->RefreshFilterIcon();

					ui::ObjAcc SellFilterSelectLayAcc(StoreActionLayAcc.SearchSibling(LAY_store_sell), LAY_store_sell_filter_select);

					This->SellFilters.Clear();

					for (uint32 i = 0; i < mm::CountOf(SellFilterInfos); ++i)
					{
						GfItemType ItemType = SellFilterInfos[i].ItemType;

						if (i == 0 or (GfMenuItemUtil::CanSellItemType(ItemType) and GfMenuFlags::Get(GfMenuFlag1_ItemFilterEnable_Start, ItemType)))
						{
							ui::ObjAcc SellFilterIconImgAcc = SellFilterSelectLayAcc[IMG_store_sell_filter_icon$(This->SellFilters.GetSize())];

							This->SellFilters.Add(i);

							if (i == 0)
							{
								SellFilterIconImgAcc.SetImageIndex(14);
							}
							else
							{
								uint32 IconIndex;

								GfMenuItemUtil::GetIconIndex(ItemType, 0, IconIndex, true);

								SellFilterIconImgAcc.SetImageIndex(IconIndex);
								SellFilterIconImgAcc.SetDisp(true);
							}
						}
					}

					uint32 IconCount = SellFilterSelectLayAcc.CountChildren(IMG_store_sell_filter_icon$);

					for (uint32 i = This->SellFilters.GetSize(); i < IconCount; ++i)
					{
						SellFilterSelectLayAcc[IMG_store_sell_filter_icon$(i)].SetDisp(false);
					}

					mm::Recti16 PlaceRect1 = SellFilterSelectLayAcc.GetLayoutRect("all_item");
					mm::Recti16 PlaceRect2 = SellFilterSelectLayAcc.GetLayoutRect("all_item_range");

					GfMenuObjUtil::PlaceObjectsHorz(SellFilterSelectLayAcc, IMG_store_sell_filter_icon$, This->SellFilters.GetSize(), mm::Recti16::GetCenter(PlaceRect1), PlaceRect2.Pos.X - PlaceRect1.Pos.X);

					SendEvent(StoreActionLayAcc.SearchSibling(LAY_store_sell), GfMenuObjEvent_ShopEnable());
				}

				GfMenuObjUtil::PlaySeConfirm();
			}
			else if (Event.Action == ui::InputActionType_Cancel)
			{
				SendEvent(This->RootAcc[LAY_main], GfMenuObjEvent_Close());

				GfMenuObjUtil::PlaySeCancel();
			}

			GfMenuControlBuilder ControlBuilder;

			ControlBuilder.Duration(GetControlMotionDuration("cmn_fade_motion_lr", "fade_out_l"));
			ControlBuilder.Curve(ui::CurveType_Sin90);
			ControlBuilder.FadeOut();

			if (Event.Action == ui::InputActionType_Cancel)
			{
				ControlBuilder.EventParam(2);
			}

			StartControl(StoreActionLayAcc, ControlBuilder);

			bFadeIn = false;

			DisableInput(StoreActionLayAcc);

			GfMenuObjOperationInfo::Remove(StoreActionLayAcc);

			break;
		}
		case GfMenuObjEvent_ShopEnable::EventType:
		{
			if (bFadeIn)
			{
				EnableInput(StoreActionLayAcc);

				GfMenuObjOperationInfo::Add(StoreActionLayAcc);

				This->ActionObjList->Clear();
				This->ActionObjList->AddObj(StoreActionLayAcc[TXT_store_action_buy]);
				This->ActionObjList->AddObj(StoreActionLayAcc[TXT_store_action_sell]);
				This->ActionObjList->SetIndex(Index);

				ResetInputSelect(StoreActionLayAcc);
				SetupInputSelect(StoreActionLayAcc, This->ActionObjList);
			}
			else
			{
				StartControl(StoreActionLayAcc, GfMenuControlBuilder()
					.Duration(GetControlMotionDuration("cmn_fade_motion_lr", "fade_in_l"))
					.Curve(ui::CurveType_Sin90)
					.FadeIn()
					.EventParam(1));

				bFadeIn = true;
			}

			This->SetGuideText(GfMenuOperationGuideId_BuySell);

			GfMenuReference::SetItemType(GfItemType_None);

			This->RefreshStock();

			break;
		}
		case GfMenuObjEvent_ShopExit::EventType:
		{
			DisableInput(StoreActionLayAcc);

			GfMenuObjOperationInfo::Remove(StoreActionLayAcc);

			Index = 0;

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}

void GfMenuObjShop::StoreListListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc StoreListLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			StoreListLayAcc.SetDisp(false);

			DisableInput(StoreListLayAcc);

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (Event.Param == 1)
			{
				EnableInput(StoreListLayAcc);

				GfMenuObjOperationInfo::Add(StoreListLayAcc);
			}

			break;
		}
		case ui::ObjEvent_InputSelect::EventType:
		{
			const ui::ObjEvent_InputSelect& Event = InEvent.As<ui::ObjEvent_InputSelect>();

			if (Event.Index != NO_INDEX)
			{
				This->StoreItemList->SetIndex(Event.Index);
				This->ItemObjList->SetIndex(This->StoreItemList->GetIndex(true));

				This->ReqRefreshItemList(true);

				if (Event.PrevIndex != NO_INDEX and Event.Index != Event.PrevIndex)
				{
					GfMenuObjUtil::PlaySeCursor();
				}
			}

			break;
		}
		case ui::ObjEvent_InputAction::EventType:
		{
			const ui::ObjEvent_InputAction& Event = InEvent.As<ui::ObjEvent_InputAction>();

			if (Event.Action == ui::InputActionType_Confirm)
			{
				uint32 ItemId = This->StoreItemList->GetSelectId();

				if (GfMenuItemUtil::CanBuyItem(ItemId, This->ShopId))
				{
					This->OpenNumSelect(StoreListLayAcc, ItemId, This->StoreItemList->GetSelectHandle(), false);

					DisableInput(StoreListLayAcc);

					GfMenuObjOperationInfo::Remove(StoreListLayAcc);
					GfMenuObjUtil::PlaySeConfirm();
				}
				else
				{
					if (GfItemUtil::GetType(ItemId) == GfItemType_Accessory and This->IsAccessoryItemLimit())
					{
						GfMenuManager::OpenCommonWindow(GfMenuCommonWindowId_AccessoryItemLimit);
					}
					else
					{
						GfMenuObjUtil::PlaySeCancel();
					}
				}
			}
			else if (Event.Action == ui::InputActionType_Cancel)
			{
				DisableInput(StoreListLayAcc);

				GfMenuObjOperationInfo::Remove(StoreListLayAcc);

				StartControl(StoreListLayAcc, GfMenuControlBuilder()
					.Motion("cmn_fade_motion_lr", "fade_out_l")
					.StartDefault()
					.EndDefault()
					.EndHide()
					.EventParam(2));
				SendEvent(StoreListLayAcc.SearchSibling(LAY_store_action), GfMenuObjEvent_ShopEnable());

				GfMenuObjUtil::PlaySeCancel();
			}

			break;
		}
		case GfMenuObjEvent_ShopEnable::EventType:
		{
			This->bSell = false;

			if (This->IsShopWeaponChip())
			{
				GfMenuObjBladeWeapon::OpenForShop(This->ShopId);
				GfMenuObjBladeWeapon::Attach(This->BladeWeaponCallContext);

				This->Sequence.Clear();
				This->Sequence.Call(&GfMenuObjShop::SeqWaitLoadBladeWeapon);
			}
			else
			{
				StoreListLayAcc.SetDisp(true);

				StartControl(StoreListLayAcc, GfMenuControlBuilder()
					.Motion("cmn_fade_motion_lr", "fade_in_l")
					.StartDefault()
					.EndDefault()
					.EventParam(1));

				This->ItemObjList->Clear();
				This->ItemObjList->PickupObj(StoreListLayAcc, LAY_store_item$);

				GfMenuItemListShopParams ItemListParams;

				ItemListParams.PageRowSize = This->ItemObjList->GetSize();
				ItemListParams.bPageScroll = true;
				ItemListParams.ShopId = This->ShopId;

				This->StoreItemList->SetupFromShop(ItemListParams);
				This->StoreItemList->SetIndex(0);

				ResetInputSelect(StoreListLayAcc);
				SetupInputSelect(StoreListLayAcc, This->StoreItemList);

				This->ReqRefreshItemList(true);
			}

			This->SetGuideText(GfMenuOperationGuideId_ItemBuy);

			break;
		}
		case GfMenuObjEvent_ShopReturn::EventType:
		{
			EnableInput(StoreListLayAcc);

			GfMenuObjOperationInfo::Add(StoreListLayAcc);

			This->SetGuideText(GfMenuOperationGuideId_ItemBuy);

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}

void GfMenuObjShop::SellListListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc SellListLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			SellListLayAcc.SetDisp(false);

			DisableInput(SellListLayAcc);

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (Event.Param == 1)
			{
				EnableInput(SellListLayAcc);

				GfMenuObjOperationInfo::Add(SellListLayAcc);

				SendEvent(SellListLayAcc[LAY_store_sell_filter], GfMenuObjEvent_Open());
			}

			break;
		}
		case ui::ObjEvent_InputSelect::EventType:
		{
			const ui::ObjEvent_InputSelect& Event = InEvent.As<ui::ObjEvent_InputSelect>();

			if (Event.Index != NO_INDEX)
			{
				This->StoreItemList->SetIndex(Event.Index);
				This->ItemObjList->SetIndex(This->StoreItemList->GetIndex(true));

				This->ReqRefreshItemList(true);

				if (Event.PrevIndex != NO_INDEX and Event.Index != Event.PrevIndex)
				{
					GfMenuObjUtil::PlaySeTab();
				}
			}

			break;
		}
		case ui::ObjEvent_InputAction::EventType:
		{
			const ui::ObjEvent_InputAction& Event = InEvent.As<ui::ObjEvent_InputAction>();

			if (Event.Action == ui::InputActionType_Confirm)
			{
				const GfMenuItemInfo& ItemInfo = This->StoreItemList->GetContents(Event.SelectIndex);

				if (GfMenuItemUtil::CanSellItem(ItemInfo.Id, This->ShopId))
				{
					This->OpenNumSelect(SellListLayAcc, ItemInfo.Id, ItemInfo.Handle, true);

					DisableInput(SellListLayAcc);

					GfMenuObjOperationInfo::Remove(SellListLayAcc);

					SendEvent(SellListLayAcc[LAY_store_sell_filter], GfMenuObjEvent_Close());

					GfMenuObjUtil::PlaySeConfirm();
				}
				else
				{
					GfMenuObjUtil::PlaySeCancel();
				}
			}
			else if (Event.Action == ui::InputActionType_Cancel)
			{
				DisableInput(SellListLayAcc);

				GfMenuObjOperationInfo::Remove(SellListLayAcc);

				SendEvent(SellListLayAcc[LAY_store_sell_filter], GfMenuObjEvent_Close());
				StartControl(SellListLayAcc, GfMenuControlBuilder()
					.Motion("cmn_fade_motion_lr", "fade_out_l")
					.StartDefault()
					.EndDefault()
					.EndHide()
					.EventParam(2));
				SendEvent(SellListLayAcc.SearchSibling(LAY_store_action), GfMenuObjEvent_ShopEnable());

				GfMenuObjUtil::PlaySeCancel();
			}
			else if (Event.Action == ui::InputActionType_Sort)
			{
				GfMenuObjSort::Open(SellListLayAcc, SellListLayAcc[TXT_store_sell_sort], SellFilterInfos[This->SellFilters[This->SellFilterIndex]].SortGroupId, SortIndex);

				DisableInput(SellListLayAcc);

				GfMenuObjOperationInfo::Remove(SellListLayAcc);

				SendEvent(SellListLayAcc[LAY_store_sell_filter], GfMenuObjEvent_Close());
			}

			break;
		}
		case GfMenuObjEvent_ShopEnable::EventType:
		{
			This->bSell = true;

			SellListLayAcc.SetDisp(true);

			StartControl(SellListLayAcc, GfMenuControlBuilder()
				.Motion("cmn_fade_motion_lr", "fade_in_l")
				.StartDefault()
				.EndDefault()
				.EventParam(1));

			This->ItemObjList->Clear();
			This->ItemObjList->PickupObj(SellListLayAcc, LAY_store_sell_item$);

			This->SetupSellItemList();

			ResetInputSelect(SellListLayAcc);
			SetupInputSelect(SellListLayAcc, This->StoreItemList);

			SortIndex = 0;

			uint32 SortId = GfMenuObjSort::GetSortId(SellFilterInfos[0].SortGroupId, SortIndex);

			GfMenuObjSort::SetSortLabelText(SellListLayAcc[TXT_store_sell_sort], SortId);

			This->StoreItemList->Sort(SortId, false);

			This->ReqRefreshItemList(true);
			This->SetGuideText(GfMenuOperationGuideId_ItemSell);

			break;
		}
		case GfMenuObjEvent_ShopReturn::EventType:
		{
			EnableInput(SellListLayAcc);

			GfMenuObjOperationInfo::Add(SellListLayAcc);

			This->SetGuideText(GfMenuOperationGuideId_ItemSell);

			SetupInputSelect(SellListLayAcc, This->StoreItemList);
			SendEvent(SellListLayAcc[LAY_store_sell_filter], GfMenuObjEvent_Open());

			break;
		}
		case GfMenuObjEvent_ShopSellFilter::EventType:
		{
			This->SetupSellItemList();
			This->StoreItemList->SetIndex(0);

			ResetInputSelect(SellListLayAcc);
			SetupInputSelect(SellListLayAcc, This->StoreItemList);

			This->ReqRefreshItemList(true);

			SortIndex = 0;

			uint32 SortId = GfMenuObjSort::GetSortId(SellFilterInfos[This->SellFilters[This->SellFilterIndex]].SortGroupId, SortIndex);

			GfMenuObjSort::SetSortLabelText(SellListLayAcc[TXT_store_sell_sort], SortId);

			This->StoreItemList->Sort(SortId, false);

			break;
		}
		case GfMenuObjEvent_Sort::EventType:
		{
			const GfMenuObjEvent_Sort& Event = InEvent.As<GfMenuObjEvent_Sort>();

			EnableInput(SellListLayAcc);

			GfMenuObjOperationInfo::Add(SellListLayAcc);

			SendEvent(SellListLayAcc[LAY_store_sell_filter], GfMenuObjEvent_Open());

			if (SortIndex != Event.SortIndex)
			{
				SortIndex = Event.SortIndex;

				uint32 SortId = GfMenuObjSort::GetSortId(SellFilterInfos[This->SellFilters[This->SellFilterIndex]].SortGroupId, SortIndex);

				This->StoreItemList->Sort(SortId, false);

				This->ReqRefreshItemList(true);
			}

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}

void GfMenuObjShop::SellFilterListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc SellFilterLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			DisableInput(SellFilterLayAcc);

			break;
		}
		case ui::ObjEvent_InputSelect::EventType:
		{
			const ui::ObjEvent_InputSelect& Event = InEvent.As<ui::ObjEvent_InputSelect>();

			if (This->SellFilterIndex != Event.Index)
			{
				This->SellFilterIndex = Event.Index;

				SendEvent(SellFilterLayAcc.GetParentHandle(), GfMenuObjEvent_ShopSellFilter());
			}

			This->RefreshFilterIcon();

			if (Event.PrevIndex != NO_INDEX and Event.Index != Event.PrevIndex)
			{
				GfMenuObjUtil::PlaySeTab();
			}

			break;
		}
		case GfMenuObjEvent_Open::EventType:
		{
			ResetInputSelect(SellFilterLayAcc);
			SetupInputSelect(SellFilterLayAcc, This->SellFilterIndex, This->SellFilters.GetSize());
			EnableInput(SellFilterLayAcc);

			break;
		}
		case GfMenuObjEvent_Close::EventType:
		{
			DisableInput(SellFilterLayAcc);

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}

void GfMenuObjShop::InnActionListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc InnActionLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			DisableInput(InnActionLayAcc);

			break;
		}
		case ui::ObjEvent_InputSelect::EventType:
		{
			const ui::ObjEvent_InputSelect& Event = InEvent.As<ui::ObjEvent_InputSelect>();

			if (Event.Index != NO_INDEX)
			{
				This->ActionObjList->SetIndex(Event.Index);

				if (Event.PrevIndex != NO_INDEX and Event.Index != Event.PrevIndex)
				{
					GfMenuObjUtil::PlaySeCursor();
				}
			}

			break;
		}
		case ui::ObjEvent_InputAction::EventType:
		{
			const ui::ObjEvent_InputAction& Event = InEvent.As<ui::ObjEvent_InputAction>();

			if (Event.Action == ui::InputActionType_Confirm)
			{
				if (Event.SelectIndex != This->ActionObjList->GetSize() - 1)
				{
					uint32 Money = GfDataUtil::GetMoney();
					uint32 Price;

					if (Event.SelectIndex == 1)
					{
						Price = This->InnLongRestPriceRef->GetValue();
					}
					else
					{
						Price = This->SelectPriceRef->GetValue();
					}

					if (Money < Price)
					{
						GfMenuObjUtil::PlaySeCancel();

						break;
					}

					if (Event.SelectIndex == 1)
					{
						This->bInnLongRest = true;
					}

					GfMenuObjUtil::PlaySe(GfMenuSeId_BuySell);
					GfGameUtilShop::PayInn(This->ShopId, Price, Event.SelectIndex > 0);

					This->ResultValue1 = 1;
					This->ResultValue2 = 0;

					This->Sequence.Clear();
					This->Sequence.Call(&GfMenuObjShop::SeqStartSleepFade);
				}

				GfMenuObjUtil::PlaySeConfirm();
			}
			else if (Event.Action == ui::InputActionType_Cancel)
			{
				GfMenuObjUtil::PlaySeCancel();
			}

			SendEvent(This->RootAcc[LAY_main], GfMenuObjEvent_Close());
			DisableInput(InnActionLayAcc);

			GfMenuObjOperationInfo::Remove(InnActionLayAcc);

			mm::SafeRelease(This->InnActionCursor);

			InnActionLayAcc[LAY_inn_action_cursor].SetDisp(false);

			break;
		}
		case GfMenuObjEvent_ShopEnable::EventType:
		{
			ResetInputSelect(InnActionLayAcc);
			SetupInputSelect(InnActionLayAcc, This->ActionObjList);

			ui::ControlCursorSelectParams CursorParams;

			CursorParams.Type = ui::ControlCursorSelectType_Center;
			CursorParams.bDockAbsolute = true;

			This->InnActionCursor <<= ui::ControlCursorSelect::Create(MM_TAG_CALL(), InnActionLayAcc[LAY_inn_action_cursor], CursorParams, This->ActionObjList);
			This->InnActionCursor->SetDisp(true);

			EnableInput(InnActionLayAcc);

			GfMenuObjOperationInfo::Add(InnActionLayAcc);

			This->SetGuideText(GfMenuOperationGuideId_Inn);

			This->bInnLongRest = false;

			break;
		}
		case GfMenuObjEvent_ShopExit::EventType:
		{
			mm::SafeRelease(This->InnActionCursor);

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}

void GfMenuObjShop::OrbListListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc OrbListLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			DisableInput(OrbListLayAcc);

			break;
		}
		case ui::ObjEvent_InputSelect::EventType:
		{
			const ui::ObjEvent_InputSelect& Event = InEvent.As<ui::ObjEvent_InputSelect>();

			if (Event.Index != NO_INDEX)
			{
				This->OrbItemList->SetIndex(Event.Index);
				This->ItemObjList->SetIndex(This->OrbItemList->GetIndex(true));

				GfMenuItemInfo OrbItemInfo;

				OrbItemInfo.Id = GfOrbRecipeUtil::GetEquipOrb(This->OrbItemList->GetSelectId());
				OrbItemInfo.Type = GfItemType_Orb;
				OrbItemInfo.Count = 1;

				This->OrbItemRef->SetItemInfo(OrbItemInfo);

				This->UpdateOrbRecipe();
				This->ReqRefreshItemList(true);

				if (Event.PrevIndex != NO_INDEX and Event.Index != Event.PrevIndex)
				{
					GfMenuObjUtil::PlaySeCursor();
				}
			}

			break;
		}
		case ui::ObjEvent_InputAction::EventType:
		{
			const ui::ObjEvent_InputAction& Event = InEvent.As<ui::ObjEvent_InputAction>();

			if (Event.Action == ui::InputActionType_Confirm)
			{
				GfMenuCanCreateOrbResult Result = GfMenuItemUtil::CanCreateOrb(This->OrbItemList->GetSelectId());

				if (Result == GfMenuCanCreateOrbResult_OK)
				{
					if (This->OrbRecipeInfo.Type == GfOrbRecipeType_Item)
					{
						GfMenuManager::OpenCommonWindow(GfMenuCommonWindowId_OrbConfirm);

						This->DialogReturnObjHandle = OrbListLayAcc;
						This->Sequence.Clear();
						This->Sequence.Call(&GfMenuObjShop::SeqWaitOrbCreate);
						This->Sequence.Call(&GfMenuObjShop::SeqItemGet);
						This->Sequence.Call(&GfMenuObjShop::SeqEndDialog);
					}
					else
					{
						if (not This->OrbRecipeItemList->IsEmpty())
						{
							This->OrbRecipeItemList->SetIndex(0);
						}

						SendEvent(OrbListLayAcc.SearchSibling(LAY_orb_rcp), GfMenuObjEvent_ShopEnable());
					}

					GfMenuObjUtil::PlaySeConfirm();

					DisableInput(OrbListLayAcc);

					GfMenuObjOperationInfo::Remove(OrbListLayAcc);
				}
				else
				{
					GfMenuObjUtil::PlaySeCancel();

					switch (Result)
					{
						case GfMenuCanCreateOrbResult_BoxFull:
							GfMenuManager::OpenCommonWindow(GfMenuCommonWindowId_OrbBoxFull);
							break;
						case GfMenuCanCreateOrbResult_NotEnoughMaterials:
							GfMenuManager::OpenCommonWindow(GfMenuCommonWindowId_OrbNotEnoughMaterials);
							break;
					}
				}
			}
			else if (Event.Action == ui::InputActionType_Cancel)
			{
				if (This->SpecialShopId != GfSpecialShopId_OrbTutorial)
				{
					GfMenuObjUtil::PlaySeCancel();

					DisableInput(OrbListLayAcc);

					GfMenuObjOperationInfo::Remove(OrbListLayAcc);

					SendEvent(This->RootAcc[LAY_main], GfMenuObjEvent_Close());
				}
			}
			else if (Event.Action == ui::InputActionType_Sort)
			{
				GfMenuObjSort::Open(OrbListLayAcc, OrbListLayAcc[TXT_orb_item_sort_label], GfMenuSortGroupId_EmptyOrb, This->SortIndex);

				DisableInput(OrbListLayAcc);

				GfMenuObjOperationInfo::Remove(OrbListLayAcc);
			}

			break;
		}
		case GfMenuObjEvent_ShopEnable::EventType:
		{
			EnableInput(OrbListLayAcc);

			GfMenuObjOperationInfo::Add(OrbListLayAcc);
			GfMenuObjOperationInfo::SetActionEnable(OrbListLayAcc, ui::InputActionType_Cancel, This->SpecialShopId != GfSpecialShopId_OrbTutorial);

			This->SetGuideText(GfMenuOperationGuideId_OrbRefine);
			This->UpdateOrbRecipe();
			This->ReqRefreshItemList(true);

			SendEvent(OrbListLayAcc.SearchSibling(LAY_orb_rcp), GfMenuObjEvent_Open());

			break;
		}
		case GfMenuObjEvent_ShopReturn::EventType:
		{
			EnableInput(OrbListLayAcc);

			GfMenuObjOperationInfo::Add(OrbListLayAcc);
			GfMenuObjOperationInfo::SetActionEnable(OrbListLayAcc, ui::InputActionType_Cancel, This->SpecialShopId != GfSpecialShopId_OrbTutorial);

			break;
		}
		case GfMenuObjEvent_Sort::EventType:
		{
			const GfMenuObjEvent_Sort& Event = InEvent.As<GfMenuObjEvent_Sort>();

			EnableInput(OrbListLayAcc);

			GfMenuObjOperationInfo::Add(OrbListLayAcc);

			if (This->SortIndex != Event.SortIndex)
			{
				This->SortIndex = Event.SortIndex;

				uint32 SortId = GfMenuObjSort::GetSortId(GfMenuSortGroupId_EmptyOrb, Event.SortIndex);

				This->OrbItemList->Sort(SortId, false);
			}

			ResetInputSelect(OrbListLayAcc);
			SetupInputSelect(OrbListLayAcc, This->OrbItemList);

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}

void GfMenuObjShop::OrbRecipeListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc OrbRecipeLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			OrbRecipeLayAcc.SetDisp(true);

			DisableInput(OrbRecipeLayAcc);

			break;
		}
		case ui::ObjEvent_InputSelect::EventType:
		{
			const ui::ObjEvent_InputSelect& Event = InEvent.As<ui::ObjEvent_InputSelect>();

			if (Event.Index != NO_INDEX)
			{
				if (Event.PrevIndex != NO_INDEX)
				{
					OrbRecipeLayAcc[IMG_orb_rcp_item_select$(This->OrbRecipeItemList->GetIndex(true))].SetDisp(false);
				}

				This->OrbRecipeItemList->SetIndex(Event.Index);

				OrbRecipeLayAcc[IMG_orb_rcp_item_select$(This->OrbRecipeItemList->GetIndex(true))].SetDisp(true);

				uint32 RowOffset = This->OrbRecipeItemList->GetRowOffset();

				for (uint32 i = 0; i < ORB_RECIPE_ITEM_PAGE_SIZE; ++i)
				{
					uint32 Index = RowOffset + i;

					if (Index < This->OrbRecipeItemCounts.GetSize())
					{
						This->OrbRecipeItemCountRef[i]->SetValue(This->OrbRecipeItemCounts[Index]);
					}
				}

				This->RefreshOrbRecipeOperation();

				if (Event.PrevIndex != NO_INDEX and Event.Index != Event.PrevIndex)
				{
					GfMenuObjUtil::PlaySeCursor();
				}
			}

			break;
		}
		case ui::ObjEvent_InputAction::EventType:
		{
			const ui::ObjEvent_InputAction& Event = InEvent.As<ui::ObjEvent_InputAction>();

			if (Event.Action == ui::InputActionType_Confirm)
			{
				if (This->RequireCountRef->GetValue() == This->RequireMaxRef->GetValue())
				{
					GfMenuManager::OpenCommonWindow(GfMenuCommonWindowId_OrbConfirm);

					This->DialogReturnObjHandle = OrbRecipeLayAcc;
					This->Sequence.Clear();
					This->Sequence.Call(&GfMenuObjShop::SeqWaitOrbCreate);
					This->Sequence.Call(&GfMenuObjShop::SeqItemGet);
					This->Sequence.Call(&GfMenuObjShop::SeqEndDialog);

					DisableInput(OrbRecipeLayAcc);

					GfMenuObjOperationInfo::Remove(OrbRecipeLayAcc);

					GfMenuObjUtil::PlaySeConfirm();
				}
				else
				{
					GfMenuObjUtil::PlaySeCancel();
				}
			}
			else if (Event.Action == ui::InputActionType_Cancel)
			{
				DisableInput(OrbRecipeLayAcc);

				GfMenuObjOperationInfo::Remove(OrbRecipeLayAcc);

				SendEvent(OrbRecipeLayAcc, GfMenuObjEvent_Close());

				GfMenuObjUtil::PlaySeCancel();
			}
			else if (Event.Action == ui::InputActionType_Action1)
			{
				if (Event.SelectIndex != NO_INDEX)
				{
					uint32 ItemBoxCount = GfItemUtil::GetBoxItemCount(This->OrbRecipeItemList->GetId(Event.SelectIndex));
					uint32 SelectCount = This->OrbRecipeItemCounts[Event.SelectIndex];

					if (SelectCount < ItemBoxCount and This->RequireCountRef->GetValue() < This->RequireMaxRef->GetValue())
					{
						This->OrbRecipeItemCounts[Event.SelectIndex] = SelectCount + 1;
						This->OrbRecipeItemCountRef[This->OrbRecipeItemList->GetIndex(true)]->SetValue(SelectCount + 1);
						This->RequireCountRef->SetValue(This->RequireCountRef->GetValue() + 1);

						This->RefreshOrbRecipeOperation();

						GfMenuObjUtil::PlaySe(GfMenuSeId_ChangeAmount);
					}
				}
			}
			else if (Event.Action == ui::InputActionType_Action2)
			{
				if (Event.SelectIndex != NO_INDEX)
				{
					uint32 SelectCount = This->OrbRecipeItemCounts[Event.SelectIndex];

					if (SelectCount > 0)
					{
						This->OrbRecipeItemCounts[Event.SelectIndex] = SelectCount - 1;
						This->OrbRecipeItemCountRef[This->OrbRecipeItemList->GetIndex(true)]->SetValue(SelectCount - 1);
						This->RequireCountRef->SetValue(This->RequireCountRef->GetValue() - 1);

						This->RefreshOrbRecipeOperation();

						GfMenuObjUtil::PlaySe(GfMenuSeId_ChangeAmount);
					}
				}
			}

			break;
		}
		case GfMenuObjEvent_Open::EventType:
		{
			for (uint32 i = 0; i < This->OrbRecipeItemList->GetPageRowSize(); ++i)
			{
				OrbRecipeLayAcc[IMG_orb_rcp_item_select$(i)].SetDisp(false);
			}

			SendEvent(OrbRecipeLayAcc, GfMenuObjEvent_ShopOrbRecipeUpdate());

			break;
		}
		case GfMenuObjEvent_Close::EventType:
		{
			DisableInput(OrbRecipeLayAcc);

			This->RootAcc[TXT_orb_item_index].SetDisp(true);

			SendEvent(OrbRecipeLayAcc.SearchSibling(LAY_orb_item_list), GfMenuObjEvent_ShopEnable());

			break;
		}
		case GfMenuObjEvent_ShopEnable::EventType:
		{
			for (uint32 i = 0; i < This->OrbRecipeItemList->GetPageRowSize(); ++i)
			{
				OrbRecipeLayAcc[IMG_orb_rcp_item_select$(i)].SetDisp(false);
			}

			SendEvent(OrbRecipeLayAcc, GfMenuObjEvent_ShopOrbRecipeUpdate());
			ResetInputSelect(OrbRecipeLayAcc);
			SetupInputSelect(OrbRecipeLayAcc, This->OrbRecipeItemList);
			EnableInput(OrbRecipeLayAcc);

			GfMenuObjOperationInfo::Add(OrbRecipeLayAcc);
			GfMenuObjOperationInfo::SetActionEnable(OrbRecipeLayAcc, ui::InputActionType_Confirm, false);

			This->SetGuideText(GfMenuOperationGuideId_OrbSelectMaterials);

			break;
		}
		case GfMenuObjEvent_ShopReturn::EventType:
		{
			if (This->GetItemResult == 2)
			{
				EnableInput(OrbRecipeLayAcc);

				GfMenuObjOperationInfo::Add(OrbRecipeLayAcc);
			}
			else if (This->SpecialShopId == GfSpecialShopId_OrbTutorial)
			{
				SendEvent(This->RootAcc[LAY_main], GfMenuObjEvent_Close());
			}
			else
			{
				SendEvent(OrbRecipeLayAcc, GfMenuObjEvent_Close());
			}

			break;
		}
		case GfMenuObjEvent_ShopOrbRecipeUpdate::EventType:
		{
			if (not This->OrbItemList->IsEmpty())
			{
				OrbRecipeLayAcc[LAY_orb_rcp_rest_info].SetDisp(true);

				if (This->OrbRecipeInfo.Type == GfOrbRecipeType_Rarity)
				{
					GfMenuItemListFilterInfo ItemListFilter;

					ItemListFilter.Flags.Set(GfMenuItemListFilterFlag_Rarity);
					ItemListFilter.Rarity = This->OrbRecipeInfo.Rarity;

					GfMenuItemListBoxParams ItemListParams;

					ItemListParams.PageRowSize = ORB_RECIPE_ITEM_PAGE_SIZE;
					ItemListParams.bPageScroll = true;
					ItemListParams.Type = GfItemType_Collection;
					ItemListParams.bEmptyStack = true;
					ItemListParams.Filter = &ItemListFilter;

					This->OrbRecipeItemList->SetupFromBox(ItemListParams);
					This->RequireCountRef->SetValue(0);
					This->RequireCountRef->SetMax(This->OrbRecipeInfo.Count);
					This->RequireMaxRef->SetValue(This->OrbRecipeInfo.Count);

					for (uint32 i = 0; i < mm::CountOf(This->OrbRecipeItemCountRef); ++i)
					{
						This->OrbRecipeItemCountRef[i]->SetValue(0);
					}

					if (uint32 NameTextId = MNU_Msg_Rarelity_name(This->OrbRecipeInfo.Rarity + 1))
					{
						OrbRecipeLayAcc[TXT_orb_rcp_type_rare_name].SetText(ui::Str(menu_rarity, NameTextId));
					}

					OrbRecipeLayAcc[LAY_orb_rcp_index_rare].SetDisp(true);
					OrbRecipeLayAcc[LAY_orb_rcp_index_cate].SetDisp(false);
				}
				else if (This->OrbRecipeInfo.Type == GfOrbRecipeType_Category)
				{
					GfMenuItemListFilterInfo ItemListFilter;

					ItemListFilter.Flags.Set(GfMenuItemListFilterFlag_CollectionCategory);
					ItemListFilter.CollectionCategory = This->OrbRecipeInfo.Category;

					GfMenuItemListBoxParams ItemListParams;

					ItemListParams.PageRowSize = ORB_RECIPE_ITEM_PAGE_SIZE;
					ItemListParams.bPageScroll = true;
					ItemListParams.Type = GfItemType_Collection;
					ItemListParams.bEmptyStack = true;
					ItemListParams.Filter = &ItemListFilter;

					This->OrbRecipeItemList->SetupFromBox(ItemListParams);
					This->RequireCountRef->SetValue(0);
					This->RequireCountRef->SetMax(This->OrbRecipeInfo.Count);
					This->RequireMaxRef->SetValue(This->OrbRecipeInfo.Count);

					for (uint32 i = 0; i < mm::CountOf(This->OrbRecipeItemCountRef); ++i)
					{
						This->OrbRecipeItemCountRef[i]->SetValue(0);
					}

					if (uint32 NameTextId = MNU_Msg_CollectionItem_name(This->OrbRecipeInfo.Category - 3))
					{
						OrbRecipeLayAcc[TXT_orb_rcp_type_cate_name].SetText(ui::Str(menu_collectionitemtype, NameTextId));
					}

					OrbRecipeLayAcc[LAY_orb_rcp_index_rare].SetDisp(false);
					OrbRecipeLayAcc[LAY_orb_rcp_index_cate].SetDisp(true);
				}
				else if (This->OrbRecipeInfo.Type == GfOrbRecipeType_Item)
				{
					This->OrbRecipeItemList->Clear();

					uint32 RequireCount = 0;
					uint32 RequireMax = 0;

					for (uint32 i = 0; i < This->OrbRecipeInfo.Items.GetSize(); ++i)
					{
						GfMenuItemInfo ItemInfo;

						ItemInfo.Id = This->OrbRecipeInfo.Items[i].Id;
						ItemInfo.Type = GfItemUtil::GetType(ItemInfo.Id);
						ItemInfo.Count = GfItemUtil::GetBoxItemCount(ItemInfo.Id);

						This->OrbRecipeItemList->AddContents(ItemInfo);

						RequireCount += mm::Math::Min(This->OrbRecipeInfo.Items[i].Count, ItemInfo.Count);
					}

					for (uint32 i = 0; i < This->OrbRecipeInfo.Items.GetSize(); ++i)
					{
						This->OrbRecipeItemCountRef[i]->SetValue(This->OrbRecipeInfo.Items[i].Count);

						RequireMax += This->OrbRecipeInfo.Items[i].Count;
					}

					This->RequireCountRef->SetValue(RequireCount);
					This->RequireCountRef->SetMax(RequireMax);
					This->RequireMaxRef->SetValue(RequireMax);
				}

				bool bItemMode = This->OrbRecipeInfo.Type == GfOrbRecipeType_Item;

				OrbRecipeLayAcc[LAY_orb_rcp_index$04].SetDisp(not bItemMode);
				OrbRecipeLayAcc[LAY_orb_rcp_index$05].SetDisp(bItemMode);

				if (not This->OrbRecipeItemList->IsEmpty())
				{
					This->OrbRecipeItemCounts.Initialize(GfMem_Program, This->OrbRecipeItemList->GetSize());

					for (uint32 i = 0; i < This->ItemObjList->GetSize(); ++i)
					{
						OrbRecipeLayAcc[IMG_orb_rcp_item_select$(i)].SetDisp(false);
						OrbRecipeLayAcc[LAY_orb_rcp_item_set$(i)].SetDisp(not bItemMode);
						OrbRecipeLayAcc[LAY_orb_rcp_item_id$(i)].SetDisp(bItemMode);

						if (bItemMode)
						{
							const GfMenuItemInfo& ItemInfo = This->OrbRecipeItemList->GetContents(i);

							if (ItemInfo.Count < This->OrbRecipeItemCountRef[i]->GetValue())
							{
								OrbRecipeLayAcc[TXT_orb_rcp_item_id_max$(i)].SetColor("txt_warning");
							}
							else
							{
								OrbRecipeLayAcc[TXT_orb_rcp_item_id_max$(i)].LoadDefaultColor();
							}
						}
						else
						{
							OrbRecipeLayAcc[TXT_orb_rcp_item_name$(i)].LoadDefaultColor();
						}
					}
				}

				OrbRecipeLayAcc[LAY_orb_rcp_index_info].SetDisp(not bItemMode);

				This->RefreshOrbRecipeOperation();
			}
			else
			{
				This->OrbRecipeItemList->Clear();

				OrbRecipeLayAcc[LAY_orb_rcp_index_info].SetDisp(false);
				OrbRecipeLayAcc[LAY_orb_rcp_rest_info].SetDisp(false);
				OrbRecipeLayAcc[LAY_orb_rcp_index$04].SetDisp(true);
				OrbRecipeLayAcc[LAY_orb_rcp_index$05].SetDisp(false);
			}

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}

void GfMenuObjShop::ExchangeTaskListListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc ExchangeTaskLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			DisableInput(ExchangeTaskLayAcc);

			break;
		}
		case ui::ObjEvent_InputSelect::EventType:
		{
			const ui::ObjEvent_InputSelect& Event = InEvent.As<ui::ObjEvent_InputSelect>();

			if (Event.PrevIndex != NO_INDEX)
			{
				uint32 PrevPageIndex = This->ExchangeTaskIdList->GetIndex(true);

				ExchangeTaskLayAcc[IMG_exc_task_select$(PrevPageIndex)].SetDisp(false);
			}

			This->ExchangeTaskIdList->SetIndex(Event.Index);

			uint32 PageIndex = This->ExchangeTaskIdList->GetIndex(true);

			ExchangeTaskLayAcc[IMG_exc_task_select$(PageIndex)].SetDisp(true);

			This->ItemObjList->SetIndex(PageIndex);

			This->RefreshExchangeReward();
			This->SetupExchangeItemList();
			This->ReqRefreshItemList(false);

			if (Event.PrevIndex != NO_INDEX and Event.Index != Event.PrevIndex)
			{
				GfMenuObjUtil::PlaySeCursor();
			}

			break;
		}
		case ui::ObjEvent_InputAction::EventType:
		{
			const ui::ObjEvent_InputAction& Event = InEvent.As<ui::ObjEvent_InputAction>();

			if (Event.Action == ui::InputActionType_Confirm)
			{
				if (Event.SelectIndex == NO_INDEX)
				{
					break;
				}

				uint32 TaskId = This->ExchangeTaskIdList->GetSelectId();

				if (GfGameUtilShop::CanExchange(TaskId))
				{
					if (This->CanGetExchangeTaskRewardItem(TaskId) or This->IsExchangeHomuraCook())
					{
						switch (This->ExchangeType)
						{
							case GfMenuShopExchangeType_None:
								GfMenuManager::OpenCommonWindow(GfMenuCommonWindowId_ExchangeConfirm);
								break;
							case GfMenuShopExchangeType_Quest:
								GfMenuManager::OpenCommonWindow(GfMenuCommonWindowId_ExchangeQuestConfirm);
								break;
							case GfMenuShopExchangeType_Cook:
								GfMenuManager::OpenCommonWindow(GfMenuCommonWindowId_ExchangeCookConfirm);
								break;
							case GfMenuShopExchangeType_Craft:
								GfMenuManager::OpenCommonWindow(GfMenuCommonWindowId_ExchangeCraftConfirm);
								break;
						}

						This->DialogReturnObjHandle = ExchangeTaskLayAcc;
						This->Sequence.Clear();
						This->Sequence.Call(&GfMenuObjShop::SeqWaitExchange);
						This->Sequence.Call(&GfMenuObjShop::SeqItemGet);
						This->Sequence.Call(&GfMenuObjShop::SeqEndDialog);

						DisableInput(ExchangeTaskLayAcc);

						GfMenuObjOperationInfo::Remove(ExchangeTaskLayAcc);
					}
					else
					{
						switch (This->ExchangeType)
						{
							case GfMenuShopExchangeType_None:
								GfMenuManager::OpenCommonWindow(GfMenuCommonWindowId_ExchangeNotEnoughSpace);
								break;
							case GfMenuShopExchangeType_Quest:
								GfMenuManager::OpenCommonWindow(GfMenuCommonWindowId_ExchangeQuestNotEnoughSpace);
								break;
							case GfMenuShopExchangeType_Cook:
								GfMenuManager::OpenCommonWindow(GfMenuCommonWindowId_ExchangeCookNotEnoughSpace);
								break;
							case GfMenuShopExchangeType_Craft:
								GfMenuManager::OpenCommonWindow(GfMenuCommonWindowId_ExchangeCraftNotEnoughSpace);
								break;
						}

						GfMenuObjUtil::PlaySeCancel();
					}
				}
				else
				{
					GfMenuManager::OpenCommonWindow(GfMenuCommonWindowId_ExchangeNotEnoughItems);
					GfMenuObjUtil::PlaySeCancel();
				}
			}
			else if (Event.Action == ui::InputActionType_Cancel)
			{
				if (This->ShopId)
				{
					DisableInput(ExchangeTaskLayAcc);

					GfMenuObjOperationInfo::Remove(ExchangeTaskLayAcc);

					SendEvent(This->RootAcc[LAY_main], GfMenuObjEvent_Close());

					GfMenuObjUtil::PlaySeCancel();
				}
			}

			break;
		}
		case GfMenuObjEvent_Close::EventType:
		{
			StartControl(ExchangeTaskLayAcc, GfMenuControlBuilder()
				.Duration(0.165)
				.FadeOut()
				.EventParam(2));
			DisableInput(ExchangeTaskLayAcc);

			GfMenuObjOperationInfo::Remove(ExchangeTaskLayAcc);

			break;
		}
		case GfMenuObjEvent_ShopEnable::EventType:
		{
			if (This->ExchangeTaskIdList->IsEmpty())
			{
				SetupInputSelect(ExchangeTaskLayAcc, NO_INDEX, 0);
			}
			else
			{
				This->ItemObjList->Clear();
				This->ItemObjList->PickupObj(ExchangeTaskLayAcc, LAY_exc_task$);

				ResetInputSelect(ExchangeTaskLayAcc);
				SetupInputSelect(ExchangeTaskLayAcc, This->ExchangeTaskIdList);
			}

			This->RequireCountRef->SetMin(0);
			This->RequireCountRef->SetMax(GF_ITEM_STACK_MAX);
			This->RequireMaxRef->SetMin(0);
			This->RequireMaxRef->SetMax(GF_ITEM_STACK_MAX);

			EnableInput(ExchangeTaskLayAcc);

			This->ReqRefreshItemList(false);
			This->SetupExchangeItemList();

			GfMenuObjOperationInfo::Add(ExchangeTaskLayAcc);
			GfMenuObjOperationInfo::SetActionEnable(ExchangeTaskLayAcc, ui::InputActionType_Sort, false);

			switch (This->ExchangeType)
			{
				case GfMenuShopExchangeType_None:
					This->SetGuideText(GfMenuOperationGuideId_Exchange);
					break;
				case GfMenuShopExchangeType_Quest:
					This->SetGuideText(GfMenuOperationGuideId_ExchangeQuest);
					break;
				case GfMenuShopExchangeType_Cook:
					This->SetGuideText(GfMenuOperationGuideId_ExchangeCook);
					break;
				case GfMenuShopExchangeType_Craft:
					This->SetGuideText(GfMenuOperationGuideId_ExchangeCraft);
					break;
			}

			break;
		}
		case GfMenuObjEvent_ShopReturn::EventType:
		{
			bool bClose = false;

			if (This->ExchangeQuestTaskInfo.QuestHandle)
			{
				if (This->RequireCountRef->GetValue() == This->RequireCountRef->GetMax())
				{
					bClose = true;
				}

				if (This->SpecialShopId)
				{
					bClose = true;
				}
			}
			else if (This->GetItemResult == 1)
			{
				if (This->IsExchangeHomuraCook())
				{
					bClose = true;
				}
			}

			if (bClose)
			{
				SendEvent(This->RootAcc[LAY_main], GfMenuObjEvent_Close(), 0.2f);
			}
			else
			{
				EnableInput(ExchangeTaskLayAcc);

				GfMenuObjOperationInfo::Add(ExchangeTaskLayAcc);
				GfMenuObjOperationInfo::SetActionEnable(ExchangeTaskLayAcc, ui::InputActionType_Sort, false);
			}

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}

void GfMenuObjShop::NumSelectListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc NumSelectLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			NumSelectLayAcc.SetDisp(false);

			DisableInput(NumSelectLayAcc);

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (Event.Param == 1)
			{
				EnableInput(NumSelectLayAcc);

				GfMenuObjOperationInfo::Add(NumSelectLayAcc);
			}
			else if (Event.Param == 2)
			{
				if (not bSell and This->SpecialShopId == GfSpecialShopId_AccessoryTutorial and Amount > 0)
				{
					SendEvent(This->RootAcc[LAY_main], GfMenuObjEvent_Close());
				}
				else
				{
					SendEvent(This->NumSelectReturnObjHandle, GfMenuObjEvent_ShopReturn());
				}
			}

			break;
		}
		case ui::ObjEvent_InputSelect::EventType:
		{
			const ui::ObjEvent_InputSelect& Event = InEvent.As<ui::ObjEvent_InputSelect>();

			This->SelectCountRef->SetValue(Event.Index);

			GfItemPrice ItemPrice = GfItemUtil::GetPrice(ItemId, This->ShopId);

			This->SelectPriceRef->SetValue(Event.Index * (bSell ? ItemPrice.Sell : ItemPrice.Buy));

			GfMenuObjUtil::PlaySe(GfMenuSeId_ChangeAmount);

			Amount = Event.Index;

			break;
		}
		case ui::ObjEvent_InputAction::EventType:
		{
			const ui::ObjEvent_InputAction& Event = InEvent.As<ui::ObjEvent_InputAction>();
			bool bReturn = false;

			if (Event.Action == ui::InputActionType_Confirm)
			{
				if (Amount > 0)
				{
					if (bSell)
					{
						GfItemHandle ItemHandle;

						if (not GfItemUtil::IsStackable(GfItemUtil::GetType(ItemId)))
						{
							ItemHandle = This->NumSelectItemHandle;
						}

						GfGameUtilShop::Sell(ItemId, Amount, This->ShopId, ItemHandle);

						GfMenuItemInfo ItemInfo;

						ItemInfo.Id = ItemId;
						ItemInfo.Type = GfItemUtil::GetType(ItemId);
						ItemInfo.Count = Amount;
						ItemInfo.Handle = ItemHandle;

						This->StoreItemList->DecItem(ItemInfo, false);
					}
					else
					{
						This->ResultValue1 = 1;
						This->ResultValue2 = 0;

						GfGameUtilShop::Buy(ItemId, Amount, This->ShopId);

						GfMenuItemInfo ItemInfo;

						ItemInfo.Id = ItemId;
						ItemInfo.Type = GfItemUtil::GetType(ItemId);
						ItemInfo.Count = Amount;

						This->StoreItemList->AddItem(ItemInfo, false);
					}

					GfMenuObjUtil::PlaySe(GfMenuSeId_BuySell);

					This->ReqRefreshItemList(true);

					bReturn = true;
				}
			}
			else if (Event.Action == ui::InputActionType_Cancel)
			{
				Amount = 0;

				GfMenuObjUtil::PlaySeCancel();

				bReturn = true;
			}

			if (bReturn)
			{
				StartPresetControl(NumSelectLayAcc[LAY_num_select_main], GfMenuPresetControlBuilder()
					.Alpha()
					.Out()
					.EventObj(NumSelectLayAcc)
					.EventParam(2));
				DisableInput(NumSelectLayAcc);

				GfMenuObjOperationInfo::Remove(NumSelectLayAcc);
			}

			break;
		}
		case GfMenuObjEvent_ShopNumSelectOpen::EventType:
		{
			const GfMenuObjEvent_ShopNumSelectOpen& Event = InEvent.As<GfMenuObjEvent_ShopNumSelectOpen>();

			ItemId = Event.ItemId;
			Amount = 0;
			bSell = Event.bSell;

			NumSelectLayAcc.SetDisp(true);

			StartPresetControl(NumSelectLayAcc[LAY_num_select_main], GfMenuPresetControlBuilder()
				.Alpha()
				.In()
				.EventObj(NumSelectLayAcc)
				.EventParam(1));

			NumSelectLayAcc[TXT_num_select_index$01].SetDisp(not bSell);
			NumSelectLayAcc[TXT_num_select_index$02].SetDisp(bSell);

			GfItemType ItemType = GfItemUtil::GetType(ItemId);
			GfItemPrice ItemPrice = GfItemUtil::GetPrice(ItemId, This->ShopId);
			uint32 AmountMax;

			if (bSell)
			{
				if (GfItemUtil::IsStackable(ItemType))
				{
					AmountMax = GfItemUtil::GetBoxItemCount(ItemId);

					if (ItemPrice.Sell > 0)
					{
						AmountMax = mm::Math::Min(AmountMax, (GF_GOLD_MAX - GfDataUtil::GetMoney()) / ItemPrice.Sell);
					}
				}
				else
				{
					AmountMax = 1;
				}
			}
			else
			{
				if (This->SpecialShopId == GfSpecialShopId_AccessoryTutorial)
				{
					AmountMax = 1;
				}
				else
				{
					AmountMax = GfItemUtil::GetBoxItemFree(ItemId);

					if (ItemPrice.Sell > 0)
					{
						AmountMax = mm::Math::Min(AmountMax, GfDataUtil::GetMoney() / ItemPrice.Buy);
					}
				}
			}

			SetupInputSelect(NumSelectLayAcc, 0, AmountMax + 1);

			This->SelectCountRef->SetValue(0);
			This->SelectPriceRef->SetValue(0);
			This->SelectPriceRef->SetMax(GF_GOLD_MAX);

			This->SetGuideText(GfMenuOperationGuideId_ItemAmount);

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}
