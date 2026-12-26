#include "GfMenuObjItemList.h"

#include "GfBdat_MNU_Msg_ItemListFilter.h"
#include "GfBdat_MSG_menu_filter_category.h"
#include "GfDataItem.h"
#include "GfItemUtil.h"
#include "GfMenuAdapterManager.h"
#include "GfMenuCommon.h"
#include "GfMenuFlags.h"
#include "GfMenuGameAdapter.h"
#include "GfMenuItemAdapter.h"
#include "GfMenuItemList.h"
#include "GfMenuItemUtil.h"
#include "GfMenuObjMainMenu.h"
#include "GfMenuObjOperationInfo.h"
#include "GfMenuObjSort.h"
#include "GfMenuObjUtil.h"
#include "GfMenuReference.h"
#include "UIO_mnu048_itemlist_main.h"

#include "ui/ObjAcc.h"
#include "ui/SelectObjList.h"

struct ItemFilterInfo
{
	GfItemType ItemType;
	uint32 SortGroupId;
};

static constexpr ItemFilterInfo FilterInfos[] =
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

ui::ControlHandle GfMenuObjItemList::SetFadeIn(ui::ObjAcc InObjAcc)
{
	return SetCommonFadeIn(InObjAcc, GfMenuCommonFadeType_Alpha, 1);
}

ui::ControlHandle GfMenuObjItemList::SetFadeOut(ui::ObjAcc InObjAcc)
{
	return SetCommonFadeOut(InObjAcc, GfMenuCommonFadeType_Alpha, 2);
}

GfMenuObjItemList::GfMenuObjItemList(ui::ObjHandle InRootHandle)
	: GfMenuObj(InRootHandle)
{
}

GfMenuObjItemList::~GfMenuObjItemList()
{
}

void GfMenuObjItemList::Initialize()
{
	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];

	CreateListener<MainListener>(this, MainLayAcc);
	AttachExternalCall(GfMenuCallContextType_ItemList, MainLayAcc);
	CreateListener<ItemListListener>(this, MainLayAcc[LAY_mainwindow]);

	ui::ObjAcc FilterLayAcc = MainLayAcc[LAY_filter];

	CreateListener<FilterListener>(this, FilterLayAcc);

	ItemList <<= GfMenuItemList::Create(MM_TAG_CALL());
	ItemObjList <<= ui::SelectObjList::Create(MM_TAG_CALL(), GfMem_Program);

	Filters.Clear();

	for (uint32 i = 0; i < mm::CountOf(FilterInfos); ++i)
	{
		GfItemType ItemType = FilterInfos[i].ItemType;

		if (i == 0 or GfMenuFlags::Get(GfMenuFlag1_ItemFilterEnable_Start, ItemType))
		{
			ui::ObjAcc FilterIconImgAcc = FilterLayAcc[IMG_ficon$(Filters.GetSize())];

			Filters.Add(i);

			if (i == 0)
			{
				FilterIconImgAcc.SetImageIndex(14);
			}
			else
			{
				uint32 IconIndex;

				GfMenuItemUtil::GetIconIndex(ItemType, 0, IconIndex, true);

				FilterIconImgAcc.SetImageIndex(IconIndex);
				FilterIconImgAcc.SetDisp(true);
			}
		}
	}

	uint32 IconCount = FilterLayAcc.CountChildren(LAY_icon$);

	for (uint32 i = Filters.GetSize(); i < IconCount; ++i)
	{
		FilterLayAcc[IMG_ficon$(i)].SetDisp(false);
	}

	mm::Recti16 PlaceRect1 = FilterLayAcc.GetLayoutRect("all_item");
	mm::Recti16 PlaceRect2 = FilterLayAcc.GetLayoutRect("all_item_range");

	GfMenuObjUtil::PlaceObjectsHorz(FilterLayAcc, LAY_icon$, Filters.GetSize(), mm::Recti16::GetCenter(PlaceRect1), PlaceRect2.Pos.X - PlaceRect1.Pos.X);

	GfMenuAdapterManager::BeginAddAfterUpdate();

	ui::ObjAcc StockLayAcc = MainLayAcc[LAY_stock];

	GfMenuGameAdapter::Create(StockLayAcc[IMG_stock_icon], GfMenuGameAdapterMode_Img_BoxCapIcon, true);
	GfMenuGameAdapter::Create(StockLayAcc[TXT_stock_num], GfMenuGameAdapterMode_Num_BoxCapCount, true);
	GfMenuGameAdapter::Create(StockLayAcc[TXT_stock_max], GfMenuGameAdapterMode_Num_BoxCapMax, true);

	GfMenuReference::SetItemType(GfItemType_None);

	GfMenuAdapterManager::EndAddAfterUpdate();

	GfMenuObj::Initialize();
}

void GfMenuObjItemList::SetupItemList(ui::ObjAcc InItemListLayAcc)
{
	for (uint32 i = 0; i < ItemObjList->GetSize(); ++i)
	{
		GfMenuItemAdapter::CreateFromList(InItemListLayAcc[IMG_itemicon$(i)], GfMenuItemAdapterMode_Img_IconAll, ItemList, i, false);

		if (GfMenuItemAdapter* Adapter = GfMenuItemAdapter::CreateFromList(InItemListLayAcc[TXT_itemname$(i)], GfMenuItemAdapterMode_Text_Name, ItemList, i, false))
		{
			Adapter->SetLinkDispObjHandle(InItemListLayAcc[LAY_listtag$(i)]);
		}

		GfMenuItemAdapter::CreateFromList(InItemListLayAcc[IMG_reaicon$(i)], GfMenuItemAdapterMode_Img_RareIcon, ItemList, i, false);
		GfMenuItemAdapter::CreateFromList(InItemListLayAcc[TXT_pricenum$(i)], GfMenuItemAdapterMode_Num_SellPrice, ItemList, i, false);
		GfMenuItemAdapter::CreateFromList(InItemListLayAcc[TXT_stc_num$(i)], GfMenuItemAdapterMode_Num_Count, ItemList, i, false);
		GfMenuItemAdapter::CreateFromList(InItemListLayAcc[TXT_stc_maxnum$(i)], GfMenuItemAdapterMode_Num_CountMax, ItemList, i, false);
	}

	GfMenuAdapterManager::BeginAddAfterUpdate();

	if (GfMenuItemAdapter* Adapter = GfMenuItemAdapter::CreateFromList(InItemListLayAcc[TXT_infotxt], GfMenuItemAdapterMode_Text_Caption, ItemList, NO_INDEX, false))
	{
		Adapter->SetLinkDispObjHandle(InItemListLayAcc[LAY_info_text]);
	}

	for (uint32 i = 0; i < 2; ++i)
	{
		if (GfMenuItemAdapter* Adapter = GfMenuItemAdapter::CreateFromList(InItemListLayAcc[TXT_getarea$(i)], GfMenuItemAdapterMode_Text_AreaText, ItemList, NO_INDEX, false))
		{
			if (i == 0)
			{
				Adapter->SetLinkDispObjHandle(InItemListLayAcc[LAY_getinfo]);
			}

			Adapter->SetIndex(i);
		}
	}

	for (uint32 i = 0; i < 3; ++i)
	{
		if (GfMenuItemAdapter* Adapter = GfMenuItemAdapter::CreateFromList(InItemListLayAcc[TXT_iteminfo_pouch_eff$(i)], GfMenuItemAdapterMode_Text_EffectText, ItemList, NO_INDEX, false))
		{
			Adapter->SetIndex(i);
		}
	}

	GfMenuItemAdapter::CreateFromList(InItemListLayAcc[TXT_iteminfo_pouch_time], GfMenuItemAdapterMode_Time_EffectTime, ItemList, NO_INDEX, false);

	GfMenuAdapterManager::EndAddAfterUpdate();
}

void GfMenuObjItemList::SetupFilter(ui::ObjAcc InItemListLayAcc, uint32 InFilter)
{
	InItemListLayAcc[TXT_filterlabel].SetText(ui::Str(menu_filter_category, MNU_Msg_ItemListFilter_name(InFilter + 1)));
}

void GfMenuObjItemList::UpdateItemList()
{
	GfMenuItemListBoxParams ItemListParams;

	ItemListParams.PageRowSize = ItemObjList->GetSize();
	ItemListParams.bPageScroll = true;

	uint32 Filter = Filters[FilterIndex];

	if (Filter)
	{
		ItemListParams.Type = FilterInfos[Filter].ItemType;

		ItemList->SetupFromBox(ItemListParams);

		GfMenuReference::SetItemType(ItemListParams.Type);
	}
	else
	{
		ItemList->Initialize(GfMem_Program, ItemListParams);

		for (uint32 i = 1; i < mm::CountOf(FilterInfos); ++i)
		{
			ItemListParams.Type = FilterInfos[i].ItemType;

			ItemList->AddFromBox(ItemListParams);
		}

		GfMenuReference::SetItemType(GfItemType_None);
	}

	uint32 SortId = GfMenuObjSort::GetSortId(FilterInfos[Filter].SortGroupId, 0);

	ItemList->Sort(SortId, false);
	ItemList->SetIndex(0);
}

void GfMenuObjItemList::RefreshItemList(ui::ObjAcc InItemListLayAcc)
{
	for (uint32 i = 0; i < ItemObjList->GetSize(); ++i)
	{
		InItemListLayAcc[IMG_tagsellect$(i)].SetDisp(i == ItemList->GetIndex(true));
		InItemListLayAcc[LAY_stock$(i)].SetDisp(GfItemUtil::IsStackable(ItemList->GetType(i, true)));
	}

	if (FilterIndex == 0)
	{
		if (ItemList->IsEmpty())
		{
			GfMenuReference::SetItemType(GfItemType_None);
		}
		else
		{
			GfMenuReference::SetItemType(ItemList->GetSelectType());
		}
	}

	bool bDispStock = false;

	switch (GfMenuReference::GetItemType())
	{
		case GfItemType_Accessory:
		case GfItemType_Orb:
			bDispStock = true;
			break;
	}

	InItemListLayAcc[LAY_stock].SetDisp(bDispStock);

	bool bFavorite = GfDataItem::GetItemType(ItemList->GetSelectId()) == GfItemType_Favorite;

	InItemListLayAcc[LAY_iteminfo_normal].SetDisp(not bFavorite);
	InItemListLayAcc[LAY_iteminfo_pouch].SetDisp(bFavorite);
}

void GfMenuObjItemList::RefreshFilterIcon()
{
	ui::ObjAcc FilterLayAcc = RootAcc[LAY_filter];

	for (uint32 i = 0; i < Filters.GetSize(); ++i)
	{
		if (i == FilterIndex)
		{
			FilterLayAcc[IMG_ficon$(i)].SetColorMul("sys_select");
		}
		else
		{
			FilterLayAcc[IMG_ficon$(i)].LoadDefaultColor();
		}
	}
}

void GfMenuObjItemList::MainListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc MainLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			GfMenuObjOperationInfo::SetGuideText(GfMenuOperationGuideId_Items, GfMenuOperationInfoGuideType_MainMenu);

			SetFadeIn(MainLayAcc);

			break;
		}
		case ui::ObjEvent_Terminate::EventType:
		{
			SendEvent(MainLayAcc, GfMenuObjEvent_Close());

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (Event.Param == 1)
			{
				SendEvent(MainLayAcc[LAY_mainwindow], GfMenuObjEvent_ItemListEnableInput());
				SendEvent(MainLayAcc[LAY_filter], GfMenuObjEvent_ItemListEnableInput());

				GfMenuObjMainMenu::SetCancelKeyEnable(true);
				GfMenuObjOperationInfo::Add(MainLayAcc[LAY_mainwindow]);
			}
			else if (Event.Param == 2)
			{
				GfMenuObjOperationInfo::Remove(MainLayAcc[LAY_mainwindow]);

				MainLayAcc.SetDisp(false);
				MainLayAcc.SetTerm();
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
			if (This->bFadeOut)
			{
				SetFadeOut(MainLayAcc);
			}
			else
			{
				SendEvent(MainLayAcc, ui::ObjEvent_ControlEnd(2, MainLayAcc));
			}

			break;
		}
		case GfMenuObjEvent_FadeOut::EventType:
		{
			DisableInput(MainLayAcc[LAY_mainwindow]);
			SetFadeOut(MainLayAcc);

			This->bFadeOut = false;

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}

void GfMenuObjItemList::ItemListListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc ItemListLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			This->FilterIndex = 0;
			This->ItemObjList->Clear();
			This->ItemObjList->PickupObj(ItemListLayAcc, LAY_listtag$);

			This->SetupItemList(ItemListLayAcc);

			GfMenuObjUtil::CreateScrollbarPlugin(ItemListLayAcc[IMG_scroll_point], This->ItemList, IMG_scroll_line, true);

			This->UpdateItemList();
			This->RefreshItemList(ItemListLayAcc);
			This->SetupFilter(ItemListLayAcc, 0);

			SortIndex = 0;

			uint32 SortId = GfMenuObjSort::GetSortId(FilterInfos[0].SortGroupId, SortIndex);

			GfMenuObjSort::SetSortLabelText(ItemListLayAcc[TXT_sort_label], SortId);

			SendEvent(ItemListLayAcc, GfMenuObjEvent_ItemListEnableInput());

			break;
		}
		case ui::ObjEvent_InputSelect::EventType:
		{
			const ui::ObjEvent_InputSelect& Event = InEvent.As<ui::ObjEvent_InputSelect>();

			if (Event.Index != NO_INDEX)
			{
				This->ItemList->SetIndex(Event.Index);

				This->RefreshItemList(ItemListLayAcc);
			}

			if (Event.PrevIndex != NO_INDEX and Event.Index != Event.PrevIndex)
			{
				GfMenuObjUtil::PlaySeTab();
			}

			break;
		}
		case ui::ObjEvent_InputAction::EventType:
		{
			const ui::ObjEvent_InputAction& Event = InEvent.As<ui::ObjEvent_InputAction>();

			if (Event.Action == ui::InputActionType_Cancel)
			{
				SendEvent(ItemListLayAcc, GfMenuObjEvent_ItemListDisableInput());
				SendEvent(This->RootAcc[LAY_main], GfMenuObjEvent_Close());
			}
			else if (Event.Action == ui::InputActionType_Action1)
			{
				GfMenuObjSort::Open(ItemListLayAcc, ItemListLayAcc[TXT_sort_label], FilterInfos[This->Filters[This->FilterIndex]].SortGroupId, SortIndex);

				DisableInput(ItemListLayAcc);

				GfMenuObjOperationInfo::Remove(ItemListLayAcc);

				SendEvent(ItemListLayAcc[LAY_filter], GfMenuObjEvent_ItemListDisableInput());
			}

			break;
		}
		case GfMenuObjEvent_ItemListEnableInput::EventType:
		{
			SetupInputSelect(ItemListLayAcc, This->ItemList);
			EnableInput(ItemListLayAcc);

			break;
		}
		case GfMenuObjEvent_ItemListDisableInput::EventType:
		{
			DisableInput(ItemListLayAcc);

			break;
		}
		case GfMenuObjEvent_ItemListFilter::EventType:
		{
			uint32 Filter = This->Filters[This->FilterIndex];

			This->SetupFilter(ItemListLayAcc, Filter);

			SortIndex = 0;

			uint32 SortId = GfMenuObjSort::GetSortId(FilterInfos[Filter].SortGroupId, SortIndex);

			GfMenuObjSort::SetSortLabelText(ItemListLayAcc[TXT_sort_label], SortId);

			This->UpdateItemList();

			This->ItemList->SetIndex(0);

			This->RefreshItemList(ItemListLayAcc);

			break;
		}
		case GfMenuObjEvent_ItemListResetSelection::EventType:
		{
			ResetInputSelect(ItemListLayAcc);
			SetupInputSelect(ItemListLayAcc, This->ItemList);

			break;
		}
		case GfMenuObjEvent_Sort::EventType:
		{
			const GfMenuObjEvent_Sort& Event = InEvent.As<GfMenuObjEvent_Sort>();

			EnableInput(ItemListLayAcc);

			GfMenuObjOperationInfo::Add(ItemListLayAcc);

			SendEvent(ItemListLayAcc[LAY_filter], GfMenuObjEvent_ItemListEnableInput());

			if (SortIndex != Event.SortIndex)
			{
				SortIndex = Event.SortIndex;

				uint32 SortId = GfMenuObjSort::GetSortId(FilterInfos[This->Filters[This->FilterIndex]].SortGroupId, SortIndex);

				This->ItemList->Sort(SortId, false);

				This->RefreshItemList(ItemListLayAcc);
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

void GfMenuObjItemList::FilterListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc FilterLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			DisableInput(FilterLayAcc);

			break;
		}
		case ui::ObjEvent_InputSelect::EventType:
		{
			const ui::ObjEvent_InputSelect& Event = InEvent.As<ui::ObjEvent_InputSelect>();

			if (This->FilterIndex != Event.Index)
			{
				This->FilterIndex = Event.Index;

				This->RefreshFilterIcon();

				SendEvent(FilterLayAcc.GetParentHandle(), GfMenuObjEvent_ItemListFilter());
				SendEvent(FilterLayAcc.GetParentHandle(), GfMenuObjEvent_ItemListResetSelection(), mm::Math::Rcp(ml::FRAME_RATE));
			}

			if (Event.PrevIndex != NO_INDEX and Event.Index != Event.PrevIndex)
			{
				GfMenuObjUtil::PlaySeTab();
			}

			break;
		}
		case GfMenuObjEvent_ItemListEnableInput::EventType:
		{
			ResetInputSelect(FilterLayAcc);
			SetupInputSelect(FilterLayAcc, This->FilterIndex, This->Filters.GetSize());
			EnableInput(FilterLayAcc);

			This->RefreshFilterIcon();

			break;
		}
		case GfMenuObjEvent_ItemListDisableInput::EventType:
		{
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
