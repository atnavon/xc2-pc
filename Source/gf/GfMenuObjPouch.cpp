#include "GfMenuObjPouch.h"

#include "GfBdat_MNU_Msg_PouchFilter.h"
#include "GfBdat_MSG_menu_filter_category.h"
#include "GfDataBlade.h"
#include "GfDataDriver.h"
#include "GfDataItem.h"
#include "GfGameUtilPouch.h"
#include "GfGameVoice.h"
#include "GfMenuCharDataAdapter.h"
#include "GfMenuCommon.h"
#include "GfMenuIdList.h"
#include "GfMenuItemAdapter.h"
#include "GfMenuItemList.h"
#include "GfMenuItemUtil.h"
#include "GfMenuObjCharSelect.h"
#include "GfMenuObjCommonText.h"
#include "GfMenuObjMainMenu.h"
#include "GfMenuObjOperationInfo.h"
#include "GfMenuObjSort.h"
#include "GfMenuObjUtil.h"
#include "GfMenuReference.h"
#include "GfSmallComFieldVoice.h"
#include "UIO_mnu070_pouch_main.h"

#include "ui/ObjPluginFit.h"
#include "ui/SelectObjList.h"

static constexpr uint32 ITEM_LIST_SIZE = 8;
static constexpr uint32 FilterCategories[] =
{
	0,
	12,
	13,
	14,
	15,
	16,
	17,
	18,
	19,
	20,
	21,
	22,
	23,
};

static constexpr uint32 PutItemCommonWindowIds[] =
{
	GfMenuCommonWindowId_PutItemPouch1,
	GfMenuCommonWindowId_PutItemPouch2,
	GfMenuCommonWindowId_PutItemPouch3,
};

static bool IsKnowFavorite(GfFavoriteType InType, uint32 InObjId)
{
	if (not InObjId)
	{
		return false;
	}

	if (GfDataDriver::IsValidId(InObjId))
	{
		return GfDataDriver::IsFavoriteKnown(InObjId, InType);
	}
	else if (GfDataBlade::IsValidId(InObjId))
	{
		return GfDataBlade::IsFavoriteKnown(InObjId, InType);
	}
	else
	{
		return false;
	}
}

static bool IsLikeFavorite(GfFavoriteType InType, uint32 InItemId, uint32 InItemCategory, uint32 InObjId, bool bInKnowOnly)
{
	if (not InObjId)
	{
		return false;
	}

	uint32 Favorite;

	if (GfDataDriver::IsValidId(InObjId))
	{
		Favorite = GfDataDriver::GetFavorite(InObjId, InType);

		if (not Favorite)
		{
			return false;
		}

		if (bInKnowOnly and not GfDataDriver::IsFavoriteKnown(InObjId, InType))
		{
			return false;
		}
	}
	else if (GfDataBlade::IsValidId(InObjId))
	{
		Favorite = GfDataBlade::GetFavorite(InObjId, InType);

		if (not Favorite)
		{
			return false;
		}

		if (bInKnowOnly and not GfDataBlade::IsFavoriteKnown(InObjId, InType))
		{
			return false;
		}
	}
	else
	{
		return false;
	}

	switch (InType)
	{
		case GfFavoriteType_Category1:
		case GfFavoriteType_Category2:
			return Favorite == InItemCategory;
		case GfFavoriteType_Item1:
		case GfFavoriteType_Item2:
			return Favorite == InItemId;
	}

	return false;
}

GfMenuObjPouch::GfMenuObjPouch(ui::ObjHandle InRootHandle)
	: GfMenuObj(InRootHandle)
	, Sequence(this)
{
}

GfMenuObjPouch::~GfMenuObjPouch()
{
}

void GfMenuObjPouch::Initialize()
{
	AttachExternalCall(GfMenuCallContextType_Pouch, RootAcc[LAY_main]);
	CreateListener<MainListener>(this, RootAcc[LAY_main]);
	CreateListener<SlotListener>(this, RootAcc[LAY_eqp_fevitem]);
	CreateListener<ItemListListener>(this, RootAcc[LAY_fvstock_fevitem]);
	CreateListener<FilterListener>(this, RootAcc[LAY_stock_filter2]);
	CreateListener<PartyInfoListener>(this, RootAcc[LAY_chr_fevinfo]);
	CreateListener<ResultListener>(this, RootAcc[LAY_result]);

	SlotItemList <<= GfMenuItemList::Create(MM_TAG_CALL());

	ui::ListInfoParams SlotItemListParams;

	SlotItemListParams.PageRowSize = GF_DRIVER_POUCH_MAX;

	SlotItemList->Initialize(GfMem_Program, SlotItemListParams);

	ItemObjList <<= ui::SelectObjList::Create(MM_TAG_CALL(), GfMem_Program);
	ItemList <<= GfMenuItemList::Create(MM_TAG_CALL());
	CharacterList <<= GfMenuIdList::Create(MM_TAG_CALL());

	ui::ListInfoParams CharacterListParams;

	CharacterListParams.PageRowSize = 1 + GF_DRIVER_BLADE_SLOT_MAX;

	CharacterList->Initialize(GfMem_Program, CharacterListParams);

	CallContext <<= GfMenuCallContext::Create(MM_TAG_CALL());

	DisableInput(RootAcc[LAY_eqp_fevitem]);
	DisableInput(RootAcc[LAY_fvstock_fevitem]);

	GfMenuObj::Initialize();
}

void GfMenuObjPouch::Update()
{
	Sequence.Update();
}

ui::ControlHandle GfMenuObjPouch::SetFadeIn(ui::ObjHandle InObjHandle, GfMenuPouchFadeType InType)
{
	switch (InType)
	{
		case GfMenuPouchFadeType_Alpha:
		{
			return StartPresetControl(InObjHandle, GfMenuPresetControlBuilder()
				.Alpha()
				.In()
				.EventParam(1));
		}
		case GfMenuPouchFadeType_Left:
		{
			return StartControl(InObjHandle, GfMenuControlBuilder()
				.Motion("cmn_fade_motion_lr", "fade_in_l_early")
				.EventParam(1));
		}
		case GfMenuPouchFadeType_Right:
		{
			return StartControl(InObjHandle, GfMenuControlBuilder()
				.Motion("cmn_fade_motion_lr", "fade_in_r_early")
				.EventParam(1));
		}
	}

	return ui::ControlHandle();
}

ui::ControlHandle GfMenuObjPouch::SetFadeOut(ui::ObjHandle InObjHandle, GfMenuPouchFadeType InType)
{
	switch (InType)
	{
		case GfMenuPouchFadeType_Alpha:
		{
			return StartPresetControl(InObjHandle, GfMenuPresetControlBuilder()
				.Alpha()
				.Out()
				.EventParam(2));
		}
		case GfMenuPouchFadeType_Left:
		{
			return StartControl(InObjHandle, GfMenuControlBuilder()
				.Motion("cmn_fade_motion_lr", "fade_out_l_early")
				.EndDefault()
				.EndHide()
				.EventParam(2));
		}
		case GfMenuPouchFadeType_Right:
		{
			return StartControl(InObjHandle, GfMenuControlBuilder()
				.Motion("cmn_fade_motion_lr", "fade_out_r_early")
				.EndDefault()
				.EndHide()
				.EventParam(2));
		}
	}

	return ui::ControlHandle();
}

void GfMenuObjPouch::UpdateSlotList()
{
	uint32 DriverId = GfMenuReference::GetDriver(0);

	SlotItemList->Clear();

	for (uint32 i = 0; i < GF_DRIVER_POUCH_MAX; ++i)
	{
		if (GfGameUtilPouch::IsOpen(DriverId, i))
		{
			GfMenuItemInfo ItemInfo;

			ItemInfo.Type = GfItemType_Favorite;
			ItemInfo.Id = GfGameUtilPouch::GetItem(DriverId, i);
			ItemInfo.Count = ItemInfo.Id ? 1 : 0;

			SlotItemList->AddContents(ItemInfo);
		}
	}
}

void GfMenuObjPouch::UpdateItemList()
{
	ItemList->Clear();

	GfMenuItemListFilterInfo ItemListFilter;
	GfMenuItemListBoxParams ItemListParams;

	ItemListParams.Type = GfItemType_Favorite;
	ItemListParams.PageRowSize = ITEM_LIST_SIZE;
	ItemListParams.bPageScroll = true;

	if (Filter)
	{
		ItemListFilter.Flags.Set(GfMenuItemListFilterFlag_FavoriteCategory);
		ItemListFilter.FavoriteCategory = FilterCategories[Filter];
		ItemListParams.Filter = &ItemListFilter;
	}

	ItemList->SetupFromBox(ItemListParams);

	uint32 SortId = GfMenuObjSort::GetSortId(GfMenuSortGroupId_DriverPouch, SortIndex);

	ItemList->Sort(SortId, false);
	ItemList->SetIndex(0);
}

void GfMenuObjPouch::UpdateCharacterList()
{
	uint32 DriverId = GfMenuReference::GetDriver(0);

	CharacterList->Clear();
	CharacterList->AddContents({ DriverId });

	uint32 BladeSlotCount = GfMenuObjUtil::GetBladeSlotCount();

	for (uint32 i = 0; i < BladeSlotCount; ++i)
	{
		uint32 BladeId = GfMenuObjUtil::GetBladeIdFromDriverSlot(DriverId, i);

		CharacterList->AddContents({ BladeId });
	}
}

void GfMenuObjPouch::SetupSlot(ui::ObjAcc InSlotLayAcc)
{
	for (uint32 i = 0; i < GF_DRIVER_POUCH_MAX; ++i)
	{
		GfMenuItemAdapter::CreateFromReferenceDriverPouch(InSlotLayAcc[IMG_eqpouch_slicon$(i)], GfMenuItemAdapterMode_Img_IconAll, 0, i, false);

		if (GfMenuCharDataAdapter* Adapter = GfMenuCharDataAdapter::CreateFromReferenceDriver(InSlotLayAcc[TXT_eqpouch_efftime$(i)], GfMenuCharDataAdapterMode_Time_DriverPouchTime, 0, true))
		{
			Adapter->SetIndex(i);
			Adapter->SetLinkDispObjHandle(InSlotLayAcc[IMG_eqpouch_efftime_bg$(i)]);
		}

		GfMenuObjUtil::CreateFitPlugin(InSlotLayAcc[IMG_eqpouch_efftime_bg$(i)], InSlotLayAcc[TXT_eqpouch_efftime$(i)], ui::ObjFitFlag_None, mm::Vec2i16(8));
		GfMenuItemAdapter::CreateFromReferenceDriverPouch(InSlotLayAcc[TXT_eqpouch_name$(i)], GfMenuItemAdapterMode_Text_Name, 0, i, false);
	}
}

void GfMenuObjPouch::SetupItemList(ui::ObjAcc InItemListLayAcc)
{
	for (uint32 i = 0; i < ITEM_LIST_SIZE; ++i)
	{
		GfMenuItemAdapter::CreateFromList(InItemListLayAcc[IMG_fvstock_iticon$(i)], GfMenuItemAdapterMode_Img_IconAll, ItemList, i, false);

		if (GfMenuItemAdapter* ItemAdapter = GfMenuItemAdapter::CreateFromList(InItemListLayAcc[TXT_fvstock_itname$(i)], GfMenuItemAdapterMode_Text_Name, ItemList, i, false))
		{
			ItemAdapter->SetLinkDispObjHandle(InItemListLayAcc[LAY_fvstock_listtag$(i)]);
		}

		GfMenuItemAdapter::CreateFromList(InItemListLayAcc[IMG_fvstock_reaicon$(i)], GfMenuItemAdapterMode_Img_RareIcon, ItemList, i, false);
		GfMenuItemAdapter::CreateFromList(InItemListLayAcc[TXT_fvstock_stcknum$(i)], GfMenuItemAdapterMode_Num_Count, ItemList, i, false);

		InItemListLayAcc[IMG_fvstock_tagsellct$(i)].SetDisp(false);
	}

	for (uint32 i = 0; i < GF_POUCH_BUFF_EFFECT_MAX; ++i)
	{
		if (GfMenuItemAdapter* Adapter = GfMenuItemAdapter::CreateFromList(InItemListLayAcc[TXT_fvstock_info_eff$(i)], GfMenuItemAdapterMode_Text_EffectText, ItemList, NO_INDEX, false))
		{
			Adapter->SetIndex(i);
		}
	}

	GfMenuItemAdapter::CreateFromList(InItemListLayAcc[TXT_fvstock_info_time_num], GfMenuItemAdapterMode_Time_EffectTime, ItemList, NO_INDEX, false);
}

void GfMenuObjPouch::SetupPartyInfo(ui::ObjAcc InPartyInfoLayAcc)
{
	GfMenuCharDataAdapter::CreateFromReferenceDriver(InPartyInfoLayAcc[IMG_chr_fiface$(0)], GfMenuCharDataAdapterMode_Img_FaceIcon, 0, false);

	if (GfMenuCharDataAdapter* Adapter = GfMenuCharDataAdapter::CreateFromReferenceDriver(InPartyInfoLayAcc[IMG_chr_fvicon01$(0)], GfMenuCharDataAdapterMode_Img_HobbyIcon, 0, true))
	{
		Adapter->SetIndex(0);
	}

	if (GfMenuCharDataAdapter* Adapter = GfMenuCharDataAdapter::CreateFromReferenceDriver(InPartyInfoLayAcc[IMG_chr_fvicon02$(0)], GfMenuCharDataAdapterMode_Img_HobbyIcon, 0, true))
	{
		Adapter->SetIndex(1);
	}

	if (GfMenuCharDataAdapter* Adapter = GfMenuCharDataAdapter::CreateFromReferenceDriver(InPartyInfoLayAcc[IMG_chr_fviconit$(0)], GfMenuCharDataAdapterMode_Img_FavoriteItemIcon, 0, true))
	{
		Adapter->SetIndex(0);
	}

	if (GfMenuCharDataAdapter* Adapter = GfMenuCharDataAdapter::CreateFromReferenceDriver(InPartyInfoLayAcc[IMG_chr_fviconit2$(0)], GfMenuCharDataAdapterMode_Img_FavoriteItemIcon, 0, true))
	{
		Adapter->SetIndex(1);
	}

	if (GfMenuCharDataAdapter* Adapter = GfMenuCharDataAdapter::CreateFromReferenceDriver(InPartyInfoLayAcc[TXT_chr_fvitnameit$(0)], GfMenuCharDataAdapterMode_Text_FavoriteItemName, 0, true))
	{
		Adapter->SetIndex(0);
	}

	if (GfMenuCharDataAdapter* Adapter = GfMenuCharDataAdapter::CreateFromReferenceDriver(InPartyInfoLayAcc[TXT_chr_fvitnameit2$(0)], GfMenuCharDataAdapterMode_Text_FavoriteItemName, 0, true))
	{
		Adapter->SetIndex(1);
	}

	for (uint32 i = 0; i < GF_DRIVER_BLADE_SLOT_MAX; ++i)
	{
		if (GfMenuCharDataAdapter* Adapter = GfMenuCharDataAdapter::CreateFromReferenceBladeSet(InPartyInfoLayAcc[IMG_chr_fiface$(1 + i)], GfMenuCharDataAdapterMode_Img_FaceIcon, 0, i, false))
		{
			Adapter->SetLinkDispObjHandle(InPartyInfoLayAcc[LAY_chr_fi$(1 + i)]);
		}
		;
		if (GfMenuCharDataAdapter* Adapter = GfMenuCharDataAdapter::CreateFromReferenceBladeSet(InPartyInfoLayAcc[IMG_chr_fvicon01$(1 + i)], GfMenuCharDataAdapterMode_Img_HobbyIcon, 0, i, true))
		{
			Adapter->SetIndex(0);
		}

		if (GfMenuCharDataAdapter* Adapter = GfMenuCharDataAdapter::CreateFromReferenceBladeSet(InPartyInfoLayAcc[IMG_chr_fvicon02$(1 + i)], GfMenuCharDataAdapterMode_Img_HobbyIcon, 0, i, true))
		{
			Adapter->SetIndex(1);
		}

		if (GfMenuCharDataAdapter* Adapter = GfMenuCharDataAdapter::CreateFromReferenceBladeSet(InPartyInfoLayAcc[IMG_chr_fviconit$(1 + i)], GfMenuCharDataAdapterMode_Img_FavoriteItemIcon, 0, i, true))
		{
			Adapter->SetIndex(0);
		}

		if (GfMenuCharDataAdapter* Adapter = GfMenuCharDataAdapter::CreateFromReferenceBladeSet(InPartyInfoLayAcc[IMG_chr_fviconit2$(1 + i)], GfMenuCharDataAdapterMode_Img_FavoriteItemIcon, 0, i, true))
		{
			Adapter->SetIndex(1);
		}

		if (GfMenuCharDataAdapter* Adapter = GfMenuCharDataAdapter::CreateFromReferenceBladeSet(InPartyInfoLayAcc[TXT_chr_fvitnameit$(1 + i)], GfMenuCharDataAdapterMode_Text_FavoriteItemName, 0, i, true))
		{
			Adapter->SetIndex(0);
		}

		if (GfMenuCharDataAdapter* Adapter = GfMenuCharDataAdapter::CreateFromReferenceBladeSet(InPartyInfoLayAcc[TXT_chr_fvitnameit2$(1 + i)], GfMenuCharDataAdapterMode_Text_FavoriteItemName, 0, i, true))
		{
			Adapter->SetIndex(1);
		}
	}
}

void GfMenuObjPouch::SetupFilter(ui::ObjAcc InFilterLayAcc)
{
	for (uint32 i = 0; i < mm::CountOf(FilterCategories); ++i)
	{
		uint32 IconIndex;

		if (i != 0)
		{
			GfMenuItemUtil::GetIconIndex(GfItemType_Favorite, FilterCategories[i], IconIndex, false);
		}
		else
		{
			IconIndex = 14;
		}

		InFilterLayAcc[IMG_ficon$(i)].SetImageIndex(IconIndex);
	}

	mm::Recti16 CenterRect = InFilterLayAcc.GetLayoutRect("all_item");
	mm::Recti16 RangeRect = InFilterLayAcc.GetLayoutRect("all_item_range");

	GfMenuObjUtil::PlaceObjectsHorz(InFilterLayAcc, LAY_icon$, mm::CountOf(FilterCategories), mm::Recti16::GetCenter(CenterRect), RangeRect.X - CenterRect.X);

	InFilterLayAcc[TXT_fvstock_index].SetText(GetFilterText());
}

void GfMenuObjPouch::SetupResult(ui::ObjAcc InResultLayAcc)
{
	for (uint32 i = 0; i < GF_DRIVER_POUCH_MAX; ++i)
	{
		GfMenuItemAdapter::CreateFromReferenceDriverPouch(InResultLayAcc[TXT_res_item_name$(i)], GfMenuItemAdapterMode_Text_Name, 0, i, false);
		GfMenuItemAdapter::CreateFromReferenceDriverPouch(InResultLayAcc[IMG_res_item_icon$(i)], GfMenuItemAdapterMode_Img_IconAll, 0, i, false);

		if (GfMenuItemAdapter* Adapter = GfMenuItemAdapter::CreateFromReferenceDriverPouch(InResultLayAcc[TXT_res_time$(i)], GfMenuItemAdapterMode_Time_EffectTime, 0, i, false))
		{
			Adapter->SetLinkDispObjHandle(InResultLayAcc[IMG_res_time_bg$(i)]);
		}

		GfMenuObjUtil::CreateFitPlugin(InResultLayAcc[IMG_res_time_bg$(i)], InResultLayAcc[TXT_res_time$(i)], ui::ObjFitFlag_None, mm::Vec2i16(8));
		GfMenuObjUtil::CreateFitPlugin(InResultLayAcc[IMG_res_empty_bg$(i)], InResultLayAcc[TXT_res_empty$(i)], ui::ObjFitFlag_None, mm::Vec2i16(8));

		if (GfMenuItemAdapter* Adapter = GfMenuItemAdapter::CreateFromReferenceDriverPouch(InResultLayAcc[TXT_res_eff1$(i)], GfMenuItemAdapterMode_Text_EffectText, 0, i, false))
		{
			Adapter->SetIndex(0);
			Adapter->SetLinkDispObjHandle(InResultLayAcc[IMG_res_eff1_bg$(i)]);
		}

		if (GfMenuItemAdapter* Adapter = GfMenuItemAdapter::CreateFromReferenceDriverPouch(InResultLayAcc[TXT_res_eff2$(i)], GfMenuItemAdapterMode_Text_EffectText, 0, i, false))
		{
			Adapter->SetIndex(1);
			Adapter->SetLinkDispObjHandle(InResultLayAcc[IMG_res_eff2_bg$(i)]);
		}

		if (GfMenuItemAdapter* Adapter = GfMenuItemAdapter::CreateFromReferenceDriverPouch(InResultLayAcc[TXT_res_eff3$(i)], GfMenuItemAdapterMode_Text_EffectText, 0, i, false))
		{
			Adapter->SetIndex(2);
			Adapter->SetLinkDispObjHandle(InResultLayAcc[IMG_res_eff3_bg$(i)]);
		}

		GfMenuCharDataAdapter::CreateFromReferenceDriver(InResultLayAcc[IMG_res_char_icon1$(i)], GfMenuCharDataAdapterMode_Img_FaceIcon, 0, false);

		if (GfMenuCharDataAdapter* Adapter = GfMenuCharDataAdapter::CreateFromReferenceBladeSet(InResultLayAcc[IMG_res_char_icon2$(i)], GfMenuCharDataAdapterMode_Img_FaceIcon, 0, 0, false))
		{
			Adapter->SetLinkDispObjHandle(InResultLayAcc[LAY_res_char_icon2$(i)]);
		}

		if (GfMenuCharDataAdapter* Adapter = GfMenuCharDataAdapter::CreateFromReferenceBladeSet(InResultLayAcc[IMG_res_char_icon3$(i)], GfMenuCharDataAdapterMode_Img_FaceIcon, 0, 1, false))
		{
			Adapter->SetLinkDispObjHandle(InResultLayAcc[LAY_res_char_icon3$(i)]);
		}

		if (GfMenuCharDataAdapter* Adapter = GfMenuCharDataAdapter::CreateFromReferenceBladeSet(InResultLayAcc[IMG_res_char_icon4$(i)], GfMenuCharDataAdapterMode_Img_FaceIcon, 0, 2, false))
		{
			Adapter->SetLinkDispObjHandle(InResultLayAcc[LAY_res_char_icon4$(i)]);
		}

		if (GfMenuCharDataAdapter* Adapter = GfMenuCharDataAdapter::CreateFromReferenceBladeSet(InResultLayAcc[IMG_res_char_icon5$(i)], GfMenuCharDataAdapterMode_Img_FaceIcon, 0, 3, false))
		{
			Adapter->SetLinkDispObjHandle(InResultLayAcc[LAY_res_char_icon5$(i)]);
		}
	}
}

void GfMenuObjPouch::RefreshSlot(ui::ObjAcc InSlotLayAcc, uint32 InCursorIndex)
{
	uint32 DriverId = GfMenuReference::GetDriver(0);
	uint32 OpenCount = 0;

	InSlotLayAcc[IMG_slotcursor].SetImageIndex(GfGameUtilPouch::GetItem(DriverId, InCursorIndex) ? 1 : 0);

	for (uint32 i = 0; i < GF_DRIVER_POUCH_MAX; ++i)
	{
		if (GfGameUtilPouch::IsOpen(DriverId, i))
		{
			uint32 FavoriteItemId = GfGameUtilPouch::GetItem(DriverId, i);

			InSlotLayAcc[IMG_eqpouch_slbase$(i)].StartAnimation(FavoriteItemId ? "porch_full" : "porch1_idle");
			InSlotLayAcc[TXT_eqpouch_no$(i)].SetDisp(not FavoriteItemId);
			InSlotLayAcc[LAY_eqpouch_slot$(i)].SetDisp(true);

			OpenCount++;
		}
		else
		{
			InSlotLayAcc[LAY_eqpouch_slot$(i)].SetDisp(false);
		}
	}

	mm::Recti16 PlaceRect1 = InSlotLayAcc.GetLayoutRect("fev_slot02");
	mm::Recti16 PlaceRect2 = InSlotLayAcc.GetLayoutRect("fev_slot03");

	GfMenuObjUtil::PlaceObjectsHorz(InSlotLayAcc, LAY_eqpouch_slot$, OpenCount, mm::Recti16::GetCenter(PlaceRect1), PlaceRect2.X - PlaceRect1.X - 1);
}

void GfMenuObjPouch::RefreshItemList(ui::ObjAcc ItemListLayAcc, uint32 InSelectedItemId)
{
	for (uint32 i = 0; i < ItemObjList->GetSize(); ++i)
	{
		bool bSelected = i < ItemList->GetSize() and InSelectedItemId == ItemList->GetId(i, true);

		ItemListLayAcc[IMG_fvstock_tagsellct$(i)].SetDisp(bSelected);
		ItemListLayAcc[TXT_fvstock_itname$(i)].SetColor("txt_normal2");
		ItemListLayAcc[IMG_fvstock_eqicon$(i)].SetDisp(false);
	}
}

static void SetResultLikeFavorite(ui::ObjAcc InResultLayAcc, ui::Name InObjName, uint32 InItemId, uint32 InItemCategory, uint32 InObjId, uint32 InLikeWeight)
{
	uint32 LikeCount = 0;

	if (IsLikeFavorite(GfFavoriteType_Category1, InItemId, InItemCategory, InObjId, true)
		or IsLikeFavorite(GfFavoriteType_Category2, InItemId, InItemCategory, InObjId, true))
	{
		LikeCount += 1;
	}

	if (IsLikeFavorite(GfFavoriteType_Item1, InItemId, InItemCategory, InObjId, true)
		or IsLikeFavorite(GfFavoriteType_Item2, InItemId, InItemCategory, InObjId, true))
	{
		LikeCount += InLikeWeight;
	}

	if (LikeCount > 0)
	{
		InResultLayAcc[InObjName].SetImageIndex(LikeCount - 1);
		InResultLayAcc[InObjName].SetDisp(true);
	}
	else
	{
		InResultLayAcc[InObjName].SetDisp(false);
	}
}

void GfMenuObjPouch::RefreshResult(ui::ObjAcc InResultLayAcc)
{
	uint32 DriverId = GfMenuReference::GetDriver(0);
	uint32 OpenCount = 0;

	for (uint32 i = 0; i < GF_DRIVER_POUCH_MAX; ++i)
	{
		uint32 ItemId = GfGameUtilPouch::GetItem(DriverId, i);
		uint32 ItemCategory = GfDataItem::GetCategory(ItemId);

		SetResultLikeFavorite(InResultLayAcc, IMG_res_fv_icon1$(i), ItemId, ItemCategory, CharacterList->GetId(0), 1);
		SetResultLikeFavorite(InResultLayAcc, IMG_res_fv_icon2$(i), ItemId, ItemCategory, CharacterList->GetId(1), 2);
		SetResultLikeFavorite(InResultLayAcc, IMG_res_fv_icon3$(i), ItemId, ItemCategory, CharacterList->GetId(2), 2);
		SetResultLikeFavorite(InResultLayAcc, IMG_res_fv_icon4$(i), ItemId, ItemCategory, CharacterList->GetId(3), 2);
		SetResultLikeFavorite(InResultLayAcc, IMG_res_fv_icon5$(i), ItemId, ItemCategory, CharacterList->GetId(4), 2);

		if (GfGameUtilPouch::IsOpen(DriverId, i))
		{
			InResultLayAcc[IMG_res_item_icon_bg$(i)].StartAnimation(ItemId ? "porch_full" : "porch1_idle");
			InResultLayAcc[LAY_res_time$(i)].SetDisp(ItemId);
			InResultLayAcc[LAY_res_empty$(i)].SetDisp(not ItemId);
			InResultLayAcc[TXT_res_pouch_no$(i)].SetDisp(not ItemId);
			InResultLayAcc[LAY_res$(i)].SetDisp(true);

			OpenCount++;
		}
		else
		{
			InResultLayAcc[LAY_res$(i)].SetDisp(false);
		}
	}

	mm::Recti16 PlaceRect1 = InResultLayAcc.GetLayoutRect("rst_set02");
	mm::Recti16 PlaceRect2 = InResultLayAcc.GetLayoutRect("rst_set03");

	GfMenuObjUtil::PlaceObjectsHorz(InResultLayAcc, LAY_res$, OpenCount, mm::Recti16::GetCenter(PlaceRect1), PlaceRect2.X - PlaceRect1.X - 1);
}

ui::Str GfMenuObjPouch::GetFilterText()
{
	return ui::Str(menu_filter_category, MNU_Msg_PouchFilter_name(Filter + 1));
}

bool GfMenuObjPouch::SeqPouchOpen()
{
	bSlotAnimation = true;
	AnimCharIndex = 0;
	AnimFavoriteType = GfFavoriteType_Category1;
	AnimVoiceHandle = GfVoiceHandle();

	return true;
}

bool GfMenuObjPouch::SeqPouchLoop()
{
	if (AnimVoiceHandle)
	{
		if (GfMenuObjUtil::IsVoiceSkip())
		{
			GfGameVoice::StopVoice(AnimVoiceHandle);

			AnimVoiceHandle = GfVoiceHandle();

			return true;
		}

		if (GfGameVoice::GetResult(AnimVoiceHandle) >= GfGameVoiceResult_Stop)
		{
			AnimVoiceHandle = GfVoiceHandle();
		}

		return false;
	}

	while (not AnimVoiceHandle)
	{
		if (AnimCharIndex == 1 + GF_DRIVER_BLADE_SLOT_MAX)
		{
			return true;
		}

		if (uint32 Objid = CharacterList->GetId(AnimCharIndex))
		{
			if (bAnimNewKnown[AnimCharIndex][AnimFavoriteType])
			{
				ui::NameList FlashControls = nullptr;
				ui::NameList FadeControls = nullptr;

				switch (AnimFavoriteType)
				{
					case GfFavoriteType_Category1:
						FlashControls = IMG_chr_fvicon01eff$;
						FadeControls = IMG_chr_fvicon01anm$;
						break;
					case GfFavoriteType_Category2:
						FlashControls = IMG_chr_fvicon02eff$;
						FadeControls = IMG_chr_fvicon02anm$;
						break;
					case GfFavoriteType_Item1:
						FlashControls = IMG_chr_fviconit01eff$;
						FadeControls = IMG_chr_fviconit01anm$;
						break;
					case GfFavoriteType_Item2:
						FlashControls = IMG_chr_fviconit02eff$;
						FadeControls = IMG_chr_fviconit02anm$;
						break;
				}

				RootAcc[FlashControls(AnimCharIndex)].StartAnimation("flash");

				StartControl(RootAcc[FadeControls(AnimCharIndex)], GfMenuControlBuilder()
					.Motion("mnu070_heart", "fadein_a")
					.EventParam(1));

				AnimVoiceHandle = GfSmallComFieldVoice::CreateFavorite(Objid, AnimFavoriteType);
			}
			else if (IsLikeFavorite(AnimFavoriteType, AnimFavoriteItemId, AnimFavoriteItemCategory, Objid, false))
			{
				AnimVoiceHandle = GfSmallComFieldVoice::CreateFavorite(Objid, AnimFavoriteType);
			}
		}

		AnimFavoriteType++;

		if (AnimFavoriteType == GfFavoriteType_COUNT)
		{
			AnimCharIndex++;
			AnimFavoriteType = GfFavoriteType_Category1;
		}
	}

	return false;
}

bool GfMenuObjPouch::SeqPouchClose()
{
	SendEvent(RootAcc[LAY_fvstock_fevitem], GfMenuObjEvent_Close());
	SendEvent(RootAcc[LAY_stock_filter2], GfMenuObjEvent_Close());
	SendEvent(RootAcc[LAY_chr_fevinfo], GfMenuObjEvent_PouchDeactivate());
	SendEvent(RootAcc[LAY_eqp_fevitem], GfMenuObjEvent_PouchActivate(true));

	RootAcc[TXT_eqpouch_no$(SlotIndex)].SetDisp(false);

	return true;
}

bool GfMenuObjPouch::SeqPouchIn(uint32& InOutState)
{
	ui::ObjAcc SlotLayAcc = RootAcc[LAY_eqp_fevitem];

	if (InOutState == 0)
	{
		SlotLayAcc[IMG_eqpouch_slbase$(SlotIndex)].StartAnimation("porch1_itemin");

		StartControl(SlotLayAcc[IMG_eqpouch_slicon$(SlotIndex)], GfMenuControlBuilder()
			.Motion("mnu070_item", "item_throw")
			.StartDefault()
			.EndDefault());

		GfMenuObjUtil::PlaySe(GfMenuSeId_PouchIn);

		InOutState++;

		return false;
	}

	if (SlotLayAcc[IMG_eqpouch_slbase$(SlotIndex)].IsPlayingAnimation())
	{
		return false;
	}

	if (IsControlBusy(SlotLayAcc[IMG_eqpouch_slicon$(SlotIndex)]))
	{
		return false;
	}

	GfMenuObjMainMenu::OpenCharChange(SlotLayAcc, GfMainMenuCharChangeMode_Driver, false);

	RefreshSlot(SlotLayAcc, SlotItemList->GetIndex());

	EnableInput(SlotLayAcc);

	bSlotAnimation = false;
	SlotCursor->SetAlpha(1.0f);
	SlotCursor->SetDisp(true);

	return true;
}

void GfMenuObjPouch::MainListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc MainLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			This->SetFadeIn(MainLayAcc, GfMenuPouchFadeType_Alpha);

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (Event.Param == 2)
			{
				MainLayAcc.SetDisp(false);
				MainLayAcc.SetTerm();

				GfMenuObjCharSelect::ReturnSubMenu();

				ReturnFSLayer(MainLayAcc, 2);
			}

			break;
		}
		case GfMenuObjEvent_Open::EventType:
		{
			MainLayAcc.SetDisp(true);

			break;
		}
		case GfMenuObjEvent_Close::EventType:
		{
			This->SetFadeOut(MainLayAcc, GfMenuPouchFadeType_Alpha);

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}

void GfMenuObjPouch::SlotListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc SlotLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			This->UpdateSlotList();
			This->SetupSlot(SlotLayAcc);
			This->RefreshSlot(SlotLayAcc, 0);

			GfMenuCursorControlParams CursorParams;

			CursorParams.CursorParams.Type = ui::ControlCursorSelectType_Center;
			CursorParams.CursorParams.bDockAbsolute = true;
			CursorParams.ParentHandle = SlotLayAcc.GetParentHandle();
			CursorParams.CursorHandle = SlotLayAcc[IMG_slotcursor];
			CursorParams.ObjNameList = IMG_eqpouch_slbase$;

			This->SlotCursor <<= GfMenuObjUtil::CreateCursor(CursorParams);
			This->SlotCursor->Open(0);

			SetupInputSelect(SlotLayAcc, 0, This->SlotItemList->GetSize());
			DisableInput(SlotLayAcc);
			SendEvent(SlotLayAcc, GfMenuObjEvent_PouchActivate());

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (Event.Param == 1)
			{
				if (not This->bSlotAnimation)
				{
					This->SlotCursor->SetDisp(true);

					GfMenuObjMainMenu::OpenCharChange(SlotLayAcc, GfMainMenuCharChangeMode_Driver, false);

					EnableInput(SlotLayAcc);
				}
			}

			break;
		}
		case ui::ObjEvent_InputSelect::EventType:
		{
			const ui::ObjEvent_InputSelect& Event = InEvent.As<ui::ObjEvent_InputSelect>();

			if (This->SlotCursor->InputChange(Event.Index))
			{
				uint32 DriverId = GfMenuReference::GetDriver(0);

				This->SlotIndex = Event.Index;

				SlotLayAcc[IMG_slotcursor].SetImageIndex(GfGameUtilPouch::GetItem(DriverId, Event.Index) ? 1 : 0);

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

			if (GfMenuObjCharSelect::IsMoveBusy())
			{
				break;
			}

			if (Event.Action == ui::InputActionType_Confirm)
			{
				if (This->ItemList->IsEmpty())
				{
					This->CallContextWindowId = 0;
					This->CallContext->Reset();

					GfMenuObjCommonText::OpenError(This->CallContext, GfMenuErrorId_NoPouchFavorites, false);
					GfMenuObjUtil::PlaySeCancel();
				}
				else
				{
					This->UpdateCharacterList();

					SendEvent(SlotLayAcc, GfMenuObjEvent_PouchDeactivate());
					SendEvent(This->RootAcc[LAY_chr_fevinfo], GfMenuObjEvent_PouchActivate());
					SendEvent(This->RootAcc[LAY_fvstock_fevitem], GfMenuObjEvent_Open());
					SendEvent(This->RootAcc[LAY_stock_filter2], GfMenuObjEvent_Open());

					GfMenuObjMainMenu::CloseCharChange();
					GfMenuObjUtil::PlaySeConfirm();
				}
			}
			else if (Event.Action == ui::InputActionType_Cancel)
			{
				SendEvent(This->RootAcc[LAY_main], GfMenuObjEvent_Close());
				SendEvent(SlotLayAcc, GfMenuObjEvent_PouchDeactivate());

				GfMenuObjMainMenu::DisableCharChange();
				GfMenuObjUtil::PlaySeCancel();
			}
			else if (Event.Action == ui::InputActionType_Action1)
			{
				uint32 DriverId = GfMenuReference::GetDriver(0);

				if (GfGameUtilPouch::IsOpen(DriverId, 0) and GfGameUtilPouch::IsOpen(DriverId, 1))
				{
					This->CallContextWindowId = 0;
					This->CallContext->Reset();

					GfMenuObjCommonText::OpenError(This->CallContext, GfMenuErrorId_CannotOpenMorePouch, false);
					GfMenuObjUtil::PlaySeCancel();
				}
				else if (not GfGameUtilPouch::IsExistOpenItem())
				{
					This->CallContextWindowId = 0;
					This->CallContext->Reset();

					GfMenuObjCommonText::OpenError(This->CallContext, GfMenuErrorId_NoPouchOpenItem, false);
					GfMenuObjUtil::PlaySeCancel();
				}
				else
				{
					This->CallContextWindowId = GfMenuCommonWindowId_UseOpenPouch;
					This->CallContext->Reset();

					GfMenuObjCommonText::Open(This->CallContext, This->CallContextWindowId, false);

					SetCallContextEventHandler(This->CallContext, SlotLayAcc);
				}
			}
			else if (Event.Action == ui::InputActionType_Action2)
			{
				This->UpdateCharacterList();

				SendEvent(SlotLayAcc, GfMenuObjEvent_PouchDeactivate());
				SendEvent(This->RootAcc[LAY_result], GfMenuObjEvent_PouchActivate(false));

				GfMenuObjCharSelect::DispOffChar(false);
				GfMenuObjMainMenu::CloseCharChange();
				GfMenuObjUtil::PlaySe(GfMenuSeId_SubMenuOpen);
			}

			break;
		}
		case GfMenuObjEvent_CallContextResult::EventType:
		{
			const GfMenuObjEvent_CallContextResult& Event = InEvent.As<GfMenuObjEvent_CallContextResult>();

			if (Event.Id == This->CallContext->GetId())
			{
				if (Event.Result.Value1 == 0 and This->CallContextWindowId == GfMenuCommonWindowId_UseOpenPouch)
				{
					uint32 DriverId = GfMenuReference::GetDriver(0);

					GfGameUtilPouch::ExecOpen(DriverId);

					This->UpdateSlotList();
					This->RefreshSlot(SlotLayAcc, This->SlotItemList->GetIndex());

					ResetInputSelect(SlotLayAcc);
					SetupInputSelect(SlotLayAcc, 0, This->SlotItemList->GetSize());
				}
			}

			break;
		}
		case GfMenuObjEvent_PouchActivate::EventType:
		{
			GfMenuObjOperationInfo::SetGuideText(GfMenuOperationGuideId_Pouch, GfMenuOperationInfoGuideType_MainMenu);
			GfMenuObjOperationInfo::Add(SlotLayAcc);
			GfMenuObjMainMenu::SetSubIndexText(GfMenuMainSubContentsId_PouchSetup);

			This->SlotCursor->SetDisp(false);
			This->SetFadeIn(SlotLayAcc, GfMenuPouchFadeType_Left);

			break;
		}
		case GfMenuObjEvent_PouchDeactivate::EventType:
		{
			GfMenuObjOperationInfo::Remove(SlotLayAcc);

			DisableInput(SlotLayAcc);

			This->SetFadeOut(SlotLayAcc, GfMenuPouchFadeType_Left);

			break;
		}
		case GfMenuObjEvent_CharChange::EventType:
		{
			const GfMenuObjEvent_CharChange& Event = InEvent.As<GfMenuObjEvent_CharChange>();

			GfMenuReference::SetDriver(0, Event.Id);

			This->UpdateSlotList();
			This->RefreshSlot(SlotLayAcc, This->SlotItemList->GetIndex());

			ResetInputSelect(SlotLayAcc);
			SetupInputSelect(SlotLayAcc, 0, This->SlotItemList->GetSize());

			GfMenuObjCharSelect::ExecCharPosScale(false);

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}

void GfMenuObjPouch::ItemListListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc ItemListLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			This->UpdateItemList();
			This->SetupItemList(ItemListLayAcc);
			This->ItemObjList->PickupObj(ItemListLayAcc, LAY_fvstock_listtag$);

			GfMenuObjUtil::CreateScrollbarPlugin(ItemListLayAcc[IMG_fvstock_scpoint], This->ItemList, IMG_fvstock_scline, true);

			This->RefreshItemList(ItemListLayAcc, This->ItemList->GetSelectId());

			DisableInput(ItemListLayAcc);

			ItemListLayAcc.SetDisp(false);

			This->SortIndex = 0;

			uint32 SortId = GfMenuObjSort::GetSortId(GfMenuSortGroupId_DriverPouch, This->SortIndex);

			GfMenuObjSort::SetSortLabelText(This->RootAcc[TXT_item_sort_label], SortId);

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (Event.Param == 1)
			{
				EnableInput(ItemListLayAcc);
			}

			break;
		}
		case ui::ObjEvent_InputSelect::EventType:
		{
			const ui::ObjEvent_InputSelect& Event = InEvent.As<ui::ObjEvent_InputSelect>();

			This->ItemList->SetIndex(Event.Index);

			uint32 FavoriteItemId = This->ItemList->GetSelectId();

			This->RefreshItemList(ItemListLayAcc, FavoriteItemId);

			SendEvent(This->RootAcc[LAY_chr_fevinfo], GfMenuObjEvent_PouchPartyInfoSetItem(FavoriteItemId));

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
				uint32 DriverId = GfMenuReference::GetDriver(0);

				if (This->ItemList->IsEmpty())
				{
					GfMenuObjUtil::PlaySeCancel();
				}
				else
				{
					uint32 FavoriteItemId = This->ItemList->GetSelectId();

					if (GfGameUtilPouch::IsEnableSetItem(DriverId, This->SlotIndex, FavoriteItemId))
					{
						This->CallContextWindowId = PutItemCommonWindowIds[This->SlotIndex];
						This->CallContext->Reset();

						GfMenuObjCommonText::Open(This->CallContext, This->CallContextWindowId, false);

						SetCallContextEventHandler(This->CallContext, ItemListLayAcc);
						DisableInput(ItemListLayAcc);
						DisableInput(This->RootAcc[LAY_stock_filter2]);
					}
					else
					{
						This->CallContextWindowId = 0;
						This->CallContext->Reset();

						GfMenuObjCommonText::OpenError(This->CallContext, GfMenuErrorId_CannotSetPouchDuplicate, false);
						GfMenuObjUtil::PlaySeCancel();
					}
				}
			}
			else if (Event.Action == ui::InputActionType_Cancel)
			{
				SendEvent(ItemListLayAcc, GfMenuObjEvent_Close());
				SendEvent(This->RootAcc[LAY_stock_filter2], GfMenuObjEvent_Close());
				SendEvent(This->RootAcc[LAY_chr_fevinfo], GfMenuObjEvent_PouchDeactivate());
				SendEvent(This->RootAcc[LAY_eqp_fevitem], GfMenuObjEvent_PouchActivate());

				GfMenuObjUtil::PlaySeCancel();
			}
			else if (Event.Action == ui::InputActionType_Action2)
			{
				SendEvent(ItemListLayAcc, GfMenuObjEvent_PouchDeactivate());
				SendEvent(This->RootAcc[LAY_result], GfMenuObjEvent_PouchActivate(true));

				This->SetFadeOut(ItemListLayAcc, GfMenuPouchFadeType_Left);
				This->SetFadeOut(This->RootAcc[LAY_chr_fevinfo], GfMenuPouchFadeType_Right);

				GfMenuObjUtil::PlaySe(GfMenuSeId_SubMenuOpen);
			}
			else if (Event.Action == ui::InputActionType_Action4)
			{
				GfMenuObjSort::Open(ItemListLayAcc, This->RootAcc[TXT_item_sort_label], GfMenuSortGroupId_DriverPouch, This->SortIndex);

				DisableInput(ItemListLayAcc);

				GfMenuObjOperationInfo::Remove(ItemListLayAcc);
			}

			break;
		}
		case GfMenuObjEvent_Open::EventType:
		{
			GfMenuObjCharSelect::DispOffChar(false);

			This->SetFadeIn(ItemListLayAcc, GfMenuPouchFadeType_Left);

			SendEvent(ItemListLayAcc, GfMenuObjEvent_PouchActivate());
			DisableInput(ItemListLayAcc);

			break;
		}
		case GfMenuObjEvent_Close::EventType:
		{
			uint32 DriverId = GfMenuReference::GetDriver(0);

			GfMenuObjCharSelect::SetCharPosScale(false, DriverId);
			GfMenuObjCharSelect::DispOnChar(false);

			This->SetFadeOut(ItemListLayAcc, GfMenuPouchFadeType_Left);

			SendEvent(ItemListLayAcc, GfMenuObjEvent_PouchDeactivate());

			break;
		}
		case GfMenuObjEvent_CallContextResult::EventType:
		{
			const GfMenuObjEvent_CallContextResult& Event = InEvent.As<GfMenuObjEvent_CallContextResult>();

			if (Event.Id == This->CallContext->GetId() and mm::Algo::Any(PutItemCommonWindowIds, This->CallContextWindowId))
			{
				if (Event.Result.Value1 == 0)
				{
					uint32 DriverId = GfMenuReference::GetDriver(0);
					uint32 FavoriteItemId = This->ItemList->GetSelectId();

					bool bKnown[1 + GF_DRIVER_BLADE_SLOT_MAX][GfFavoriteType_COUNT];

					for (uint32 i = 0; i < 1 + GF_DRIVER_BLADE_SLOT_MAX; ++i)
					{
						for (uint32 j = 0; j < GfFavoriteType_COUNT; ++j)
						{
							bKnown[i][j] = IsKnowFavorite((GfFavoriteType)j, This->CharacterList->GetId(i));
						}
					}

					GfGameUtilPouch::SetItem(DriverId, This->SlotIndex, FavoriteItemId);

					for (uint32 i = 0; i < 1 + GF_DRIVER_BLADE_SLOT_MAX; ++i)
					{
						for (uint32 j = 0; j < GfFavoriteType_COUNT; ++j)
						{
							if (not bKnown[i][j] and IsKnowFavorite((GfFavoriteType)j, This->CharacterList->GetId(i)))
							{
								This->bAnimNewKnown[i][j] = true;
							}
							else
							{
								This->bAnimNewKnown[i][j] = false;
							}
						}
					}

					This->AnimFavoriteItemId = FavoriteItemId;
					This->AnimFavoriteItemCategory = GfDataItem::GetCategory(FavoriteItemId);

					This->Sequence.Clear();
					This->Sequence.Call(&GfMenuObjPouch::SeqPouchOpen);
					This->Sequence.Call(&GfMenuObjPouch::SeqPouchLoop);
					This->Sequence.Call(&GfMenuObjPouch::SeqPouchClose);
					This->Sequence.Wait(6);
					This->Sequence.Call(&GfMenuObjPouch::SeqPouchIn);

					DisableInput(ItemListLayAcc);

					This->SlotCursor->SetAlpha(0.0f);
				}
				else
				{
					EnableInput(ItemListLayAcc);
					EnableInput(This->RootAcc[LAY_stock_filter2]);
				}
			}

			break;
		}
		case GfMenuObjEvent_PouchChangeCategory::EventType:
		{
			This->ItemList->SetIndex(0);
			This->RefreshItemList(ItemListLayAcc, This->ItemList->GetSelectId());

			ResetInputSelect(ItemListLayAcc);
			SetupInputSelect(ItemListLayAcc, This->ItemList);

			break;
		}
		case GfMenuObjEvent_PouchActivate::EventType:
		{
			GfMenuObjOperationInfo::SetGuideText(GfMenuOperationGuideId_SelectPouchItem, GfMenuOperationInfoGuideType_MainMenu);
			GfMenuObjOperationInfo::Add(ItemListLayAcc);

			This->Filter = 0;
			This->SortIndex = 0;

			SendEvent(This->RootAcc[LAY_stock_filter2], GfMenuObjEvent_PouchActivate());
			SendEvent(ItemListLayAcc, GfMenuObjEvent_PouchChangeCategory());

			uint32 SortId = GfMenuObjSort::GetSortId(GfMenuSortGroupId_DriverPouch, This->SortIndex);

			GfMenuObjSort::SetSortLabelText(This->RootAcc[TXT_item_sort_label], SortId);

			This->UpdateItemList();

			break;
		}
		case GfMenuObjEvent_PouchDeactivate::EventType:
		{
			GfMenuObjOperationInfo::Remove(ItemListLayAcc);

			SendEvent(This->RootAcc[LAY_stock_filter2], GfMenuObjEvent_PouchDeactivate());

			This->RefreshItemList(ItemListLayAcc, 0);

			DisableInput(ItemListLayAcc);

			break;
		}
		case GfMenuObjEvent_Sort::EventType:
		{
			const GfMenuObjEvent_Sort& Event = InEvent.As<GfMenuObjEvent_Sort>();

			EnableInput(ItemListLayAcc);

			GfMenuObjOperationInfo::Add(ItemListLayAcc);

			if (This->SortIndex != Event.SortIndex)
			{
				This->SortIndex = Event.SortIndex;

				uint32 SortId = GfMenuObjSort::GetSortId(GfMenuSortGroupId_DriverPouch, Event.SortIndex);

				This->ItemList->Sort(SortId, false);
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

void GfMenuObjPouch::FilterListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc FilterLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			This->SetupFilter(FilterLayAcc);

			DisableInput(FilterLayAcc);

			FilterLayAcc.SetDisp(false);

			break;
		}
		case ui::ObjEvent_InputSelect::EventType:
		{
			const ui::ObjEvent_InputSelect& Event = InEvent.As<ui::ObjEvent_InputSelect>();

			if (Event.PrevIndex != NO_INDEX)
			{
				FilterLayAcc[IMG_ficon$(Event.PrevIndex)].LoadDefaultColor();
			}

			if (Event.Index != NO_INDEX)
			{
				FilterLayAcc[IMG_ficon$(Event.Index)].SetColorMul("sys_select");
			}

			This->Filter = Event.Index;

			FilterLayAcc[TXT_fvstock_index].SetText(This->GetFilterText());

			This->UpdateItemList();

			SendEvent(This->RootAcc[LAY_chr_fevinfo], GfMenuObjEvent_PouchPartyInfoSetItem(This->ItemList->GetSelectId()));
			SendEvent(This->RootAcc[LAY_fvstock_fevitem], GfMenuObjEvent_PouchChangeCategory());

			if (Event.PrevIndex != NO_INDEX and Event.Index != Event.PrevIndex)
			{
				GfMenuObjUtil::PlaySeTab();
			}

			break;
		}
		case GfMenuObjEvent_Open::EventType:
		{
			FilterLayAcc.SetDisp(true);

			break;
		}
		case GfMenuObjEvent_Close::EventType:
		{
			DisableInput(FilterLayAcc);

			FilterLayAcc.SetDisp(false);

			This->Filter = 0;
			This->UpdateItemList();

			break;
		}
		case GfMenuObjEvent_PouchActivate::EventType:
		{
			This->Filter = 0;

			This->SetFadeIn(FilterLayAcc[LAY_iconlist], GfMenuPouchFadeType_Alpha);

			SetupInputSelect(FilterLayAcc, 0, mm::CountOf(FilterCategories));
			EnableInput(FilterLayAcc);

			break;
		}
		case GfMenuObjEvent_PouchDeactivate::EventType:
		{
			This->SetFadeOut(FilterLayAcc[LAY_iconlist], GfMenuPouchFadeType_Alpha);

			DisableInput(FilterLayAcc);

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}

static void SetPartyInfoLikeFavorite(ui::ObjAcc InPartyInfoLayAcc, ui::Name InObjName, bool bInItem, bool bInDisp)
{
	if (bInDisp)
	{
		InPartyInfoLayAcc[InObjName].SetImageIndex(bInItem ? 1 : 0);
	}

	InPartyInfoLayAcc[InObjName].SetDisp(bInDisp);
}

static void SetPartyInfoLikeFavorite(ui::ObjAcc InPartyInfoLayAcc, uint32 InIndex, uint32 InItemId, uint32 InCategory, uint32 InObjId)
{
	SetPartyInfoLikeFavorite(InPartyInfoLayAcc, IMG_chr_fvicon01like$(InIndex), false, IsLikeFavorite(GfFavoriteType_Category1, InItemId, InCategory, InObjId, true));
	SetPartyInfoLikeFavorite(InPartyInfoLayAcc, IMG_chr_fvicon02like$(InIndex), false, IsLikeFavorite(GfFavoriteType_Category2, InItemId, InCategory, InObjId, true));
	SetPartyInfoLikeFavorite(InPartyInfoLayAcc, IMG_chr_fviconit01like$(InIndex), true, IsLikeFavorite(GfFavoriteType_Item1, InItemId, InCategory, InObjId, true));
	SetPartyInfoLikeFavorite(InPartyInfoLayAcc, IMG_chr_fviconit02like$(InIndex), true, IsLikeFavorite(GfFavoriteType_Item2, InItemId, InCategory, InObjId, true));
	SetPartyInfoLikeFavorite(InPartyInfoLayAcc, IMG_chr_fviconit01like2$(InIndex), true, false);
	SetPartyInfoLikeFavorite(InPartyInfoLayAcc, IMG_chr_fviconit02like2$(InIndex), true, false);
}

void GfMenuObjPouch::PartyInfoListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc PartyInfoLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			This->SetupPartyInfo(PartyInfoLayAcc);

			DisableInput(PartyInfoLayAcc);

			PartyInfoLayAcc.SetDisp(false);

			break;
		}
		case GfMenuObjEvent_PouchActivate::EventType:
		{
			This->SetFadeIn(PartyInfoLayAcc, GfMenuPouchFadeType_Right);

			break;
		}
		case GfMenuObjEvent_PouchDeactivate::EventType:
		{
			This->SetFadeOut(PartyInfoLayAcc, GfMenuPouchFadeType_Right);

			break;
		}
		case GfMenuObjEvent_PouchPartyInfoSetItem::EventType:
		{
			const GfMenuObjEvent_PouchPartyInfoSetItem& Event = InEvent.As<GfMenuObjEvent_PouchPartyInfoSetItem>();

			uint32 ItemId = Event.FavoriteItemId;
			uint32 ItemCategory = GfDataItem::GetCategory(ItemId);

			for (uint32 i = 0; i < 1 + GF_DRIVER_BLADE_SLOT_MAX; ++i)
			{
				SetPartyInfoLikeFavorite(PartyInfoLayAcc, i, ItemId, ItemCategory, This->CharacterList->GetId(i));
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

void GfMenuObjPouch::ResultListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc ResultLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			This->SetupResult(ResultLayAcc);

			DisableInput(ResultLayAcc);

			ResultLayAcc.SetDisp(false);

			break;
		}
		case ui::ObjEvent_InputAction::EventType:
		{
			const ui::ObjEvent_InputAction& Event = InEvent.As<ui::ObjEvent_InputAction>();

			if (mm::OneOf(Event.Action, ui::InputActionType_Cancel, ui::InputActionType_Action3))
			{
				SendEvent(ResultLayAcc, GfMenuObjEvent_PouchDeactivate());

				if (bReturnItemList)
				{
					SendEvent(This->RootAcc[LAY_fvstock_fevitem], GfMenuObjEvent_PouchActivate());

					This->SetFadeIn(This->RootAcc[LAY_fvstock_fevitem], GfMenuPouchFadeType_Left);
					This->SetFadeIn(This->RootAcc[LAY_chr_fevinfo], GfMenuPouchFadeType_Right);
				}
				else
				{
					SendEvent(This->RootAcc[LAY_eqp_fevitem], GfMenuObjEvent_PouchActivate());

					uint32 DriverId = GfMenuReference::GetDriver(0);

					GfMenuObjCharSelect::SetCharPosScale(false, DriverId);
					GfMenuObjCharSelect::DispOnChar(false);
				}

				GfMenuObjUtil::PlaySe(GfMenuSeId_SubMenuClose);
			}

			break;
		}
		case GfMenuObjEvent_PouchActivate::EventType:
		{
			const GfMenuObjEvent_PouchActivate& Event = InEvent.As<GfMenuObjEvent_PouchActivate>();

			bReturnItemList = Event.bParam;

			This->RefreshResult(ResultLayAcc);

			GfMenuObjOperationInfo::SetGuideText(GfMenuOperationGuideId_PouchInspect, GfMenuOperationInfoGuideType_MainMenu);
			GfMenuObjOperationInfo::Add(ResultLayAcc);

			This->SetFadeIn(ResultLayAcc, GfMenuPouchFadeType_Left);

			EnableInput(ResultLayAcc);

			break;
		}
		case GfMenuObjEvent_PouchDeactivate::EventType:
		{
			GfMenuObjOperationInfo::Remove(ResultLayAcc);

			This->SetFadeOut(ResultLayAcc, GfMenuPouchFadeType_Left);

			DisableInput(ResultLayAcc);

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}
