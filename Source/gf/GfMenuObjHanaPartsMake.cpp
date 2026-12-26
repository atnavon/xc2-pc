#include "GfMenuObjHanaPartsMake.h"

#include "GfBdat_MNU_HanaMode.h"
#include "GfDataHana.h"
#include "GfGameUtilHana.h"
#include "GfItemUtil.h"
#include "GfMenuAdapterManager.h"
#include "GfMenuFullscreen.h"
#include "GfMenuGameAdapter.h"
#include "GfMenuHanaAdapter.h"
#include "GfMenuHanaPartsAdapter.h"
#include "GfMenuHanaUtil.h"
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
#include "GfMenuReferenceAdapter.h"
#include "GfMenuReferenceNumber.h"
#include "UIO_mnu091_parts_make2.h"

#include "bdat/Sheet.h"

#include "ui/ControlCursorColor.h"
#include "ui/ControlCursorSelect.h"
#include "ui/SelectObjList.h"

void GfMenuObjHanaPartsMake::UpdateItemList()
{
	bUpdateItemList = true;
}

GfMenuObjHanaPartsMake::GfMenuObjHanaPartsMake(ui::ObjHandle InRootHandle)
	: GfMenuObj(InRootHandle)
{
}

GfMenuObjHanaPartsMake::~GfMenuObjHanaPartsMake()
{
}

void GfMenuObjHanaPartsMake::Initialize()
{
	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];

	CreateListener<MainListener>(this, MainLayAcc);
	AttachExternalCall(GfMenuCallContextType_HanaPartsMake, MainLayAcc);
	CreateListener<PartsListListener>(this, RootAcc[LAY_partsmake_window]);
	CreateListener<ItemListListener>(this, RootAcc[LAY_metl_window]);
	CreateListener<NumSelectListener>(this, RootAcc[LAY_make_diarog]);

	ItemList <<= GfMenuItemList::Create(MM_TAG_CALL());
	ItemObjList <<= ui::SelectObjList::Create(MM_TAG_CALL(), GfMem_Program);
	PartsIdList <<= GfMenuIdList::Create(MM_TAG_CALL());

	ui::ListInfoParams PartsIdListParams;

	PartsIdListParams.PageRowSize = 5;
	PartsIdListParams.PageColumnSize = 1;
	PartsIdListParams.bPageScroll = true;

	PartsIdList->Initialize(GfMem_Program, PartsIdListParams);

	PartsObjList <<= ui::SelectObjList::Create(MM_TAG_CALL(), GfMem_Program);
	CallContext <<= GfMenuCallContext::Create(MM_TAG_CALL());

	QuantityRef <<= GfMenuReferenceNumber::Create(MM_TAG_CALL());
	QuantityRef->SetValue(0);
	QuantityRef->SetMax(99);

	TotalCrystalRef <<= GfMenuReferenceNumber::Create(MM_TAG_CALL());
	TotalCrystalRef->SetValue(0);
	TotalCrystalRef->SetMax(GF_ETHER_CRYSTAL_MAX);

	DisableInput(RootAcc[LAY_partsmake_window]);
	DisableInput(RootAcc[LAY_metl_window]);
	DisableInput(RootAcc[LAY_make_diarog]);

	bUpdateItemList = false;

	GfMenuObj::Initialize();
}

void GfMenuObjHanaPartsMake::Update()
{
	if (bUpdateItemList)
	{
		if (not bCrystalMode)
		{
			for (uint32 i = 0; i < ItemList->GetSize(); ++i)
			{
				GfMenuItemInfo& ItemInfo = ItemList->GetContents(i);

				ItemInfo.Count = GfItemUtil::GetBoxItemCount(ItemInfo.Id);
			}
		}

		bUpdateItemList = false;
	}

	GfMenuObj::Update();
}

void GfMenuObjHanaPartsMake::SetupMain(ui::ObjAcc InMainLayAcc)
{
	GfMenuHanaAdapter::CreateFromReferenceIndex(InMainLayAcc[TXT_hplist_etnum], GfMenuHanaAdapterMode_Num_Crystal, 0, true);
	GfMenuHanaAdapter::CreateFromReferenceIndex(InMainLayAcc[TXT_hn_enu_num], GfMenuHanaAdapterMode_Num_EquipPower, 0, true);
	GfMenuHanaAdapter::CreateFromReferenceIndex(InMainLayAcc[TXT_hn_enu_max], GfMenuHanaAdapterMode_Num_MaxPower, 0, true);
	GfMenuHanaAdapter::CreateFromReferenceIndex(InMainLayAcc[TXT_hn_rol], GfMenuHanaAdapterMode_Text_Role, 0, true);
	GfMenuHanaAdapter::CreateFromReferenceIndex(InMainLayAcc[IMG_hn_elml], GfMenuHanaAdapterMode_Img_Attribute, 0, true);
	GfMenuHanaAdapter::CreateFromReferenceIndex(InMainLayAcc[IMG_hana], GfMenuHanaAdapterMode_Img_Bustup, 0, false);

	GfMenuAdapterManager::BeginAddAfterUpdate();

	ui::ObjAcc StockLayAcc = InMainLayAcc[LAY_stock];

	GfMenuGameAdapter::Create(StockLayAcc[IMG_stock_icon], GfMenuGameAdapterMode_Img_BoxCapIcon, true);
	GfMenuGameAdapter::Create(StockLayAcc[TXT_stock_num], GfMenuGameAdapterMode_Num_BoxCapCount, true);
	GfMenuGameAdapter::Create(StockLayAcc[TXT_stock_max], GfMenuGameAdapterMode_Num_BoxCapMax, true);

	GfMenuReference::SetItemType(GfItemType_None);

	StockLayAcc.SetDisp(false);

	GfMenuAdapterManager::EndAddAfterUpdate();
}

void GfMenuObjHanaPartsMake::SetupPartsList(ui::ObjAcc InPartsLayAcc)
{
	PartsObjList->Clear();
	PartsObjList->PickupObj(InPartsLayAcc, LAY_hplist_tag$);

	for (uint32 i = 0; i < PartsObjList->GetSize(); ++i)
	{
		if (GfMenuHanaPartsAdapter* Adapter = GfMenuHanaPartsAdapter::CreateFromList(InPartsLayAcc[TXT_partsname$(i)], GfMenuHanaPartsAdapterMode_Text_Name, PartsIdList, i, false))
		{
			Adapter->SetLinkDispObjHandle(InPartsLayAcc[LAY_hplist_tag$(i)]);
		}

		GfMenuHanaPartsAdapter::CreateFromList(InPartsLayAcc[IMG_partsicon$((i + 1) * 100)], GfMenuHanaPartsAdapterMode_Img_Icon, PartsIdList, i, false);
	}
}

void GfMenuObjHanaPartsMake::SetupItemList(ui::ObjAcc InItemListLayAcc)
{
	for (uint32 i = 0; i < ItemObjList->GetSize(); ++i)
	{
		if (GfMenuItemAdapter* Adapter = GfMenuItemAdapter::CreateFromList(InItemListLayAcc[TXT_sbpartsname$(i)], GfMenuItemAdapterMode_Text_Name, ItemList, i, false))
		{
			Adapter->SetLinkDispObjHandle(InItemListLayAcc[LAY_sbparts_num$(i)]);
		}

		GfMenuItemAdapter::CreateFromList(InItemListLayAcc[IMG_sbpartsicon$(i)], GfMenuItemAdapterMode_Img_IconAll, ItemList, i, false);
		GfMenuItemAdapter::CreateFromList(InItemListLayAcc[TXT_sbparts_num$(i)], GfMenuItemAdapterMode_Num_Count, ItemList, i, true);
		GfMenuItemAdapter::CreateFromList(InItemListLayAcc[TXT_sbparts_etlnum$(i)], GfMenuItemAdapterMode_Num_HanaNeedEther, ItemList, i, false);
		GfMenuItemAdapter::CreateFromList(InItemListLayAcc[TXT_reclist_stcnum$(i)], GfMenuItemAdapterMode_Num_HanaDustEther, ItemList, i, false);
	}

	SetupItemInfo(InItemListLayAcc);
}

void GfMenuObjHanaPartsMake::SetupItemInfo(ui::ObjAcc InItemInfoLayAcc)
{
	GfMenuItemAdapter::CreateFromList(InItemInfoLayAcc[TXT_parts_ennum$01], GfMenuItemAdapterMode_Num_HanaUseEnergy, ItemList, NO_INDEX, false);
	GfMenuItemAdapter::CreateFromList(InItemInfoLayAcc[TXT_sparts_etxt$01], GfMenuItemAdapterMode_Text_Caption, ItemList, NO_INDEX, false);
	GfMenuItemAdapter::CreateFromList(InItemInfoLayAcc[TXT_ptpdf_num$01], GfMenuItemAdapterMode_Num_HanaRolePhysicalArmor, ItemList, NO_INDEX, false);
	GfMenuItemAdapter::CreateFromList(InItemInfoLayAcc[TXT_ptedf_num$01], GfMenuItemAdapterMode_Num_HanaRoleEtherArmor, ItemList, NO_INDEX, false);
	GfMenuItemAdapter::CreateFromList(InItemInfoLayAcc[TXT_ptsp_num$01], GfMenuItemAdapterMode_Num_HanaRoleRevise, ItemList, NO_INDEX, false);
	GfMenuItemAdapter::CreateFromList(InItemInfoLayAcc[TXT_ptrl_name$01], GfMenuItemAdapterMode_Text_HanaRoleText, ItemList, NO_INDEX, false);

	if (GfMenuItemAdapter* Adapter = GfMenuItemAdapter::CreateFromList(InItemInfoLayAcc[TXT_ptsp_id_hpmax$01], GfMenuItemAdapterMode_Disp_HanaRoleRevise, ItemList, NO_INDEX, false))
	{
		Adapter->SetIndex(0);
	}

	if (GfMenuItemAdapter* Adapter = GfMenuItemAdapter::CreateFromList(InItemInfoLayAcc[TXT_ptsp_id_str$01], GfMenuItemAdapterMode_Disp_HanaRoleRevise, ItemList, NO_INDEX, false))
	{
		Adapter->SetIndex(1);
	}

	if (GfMenuItemAdapter* Adapter = GfMenuItemAdapter::CreateFromList(InItemInfoLayAcc[TXT_ptsp_id_ether$01], GfMenuItemAdapterMode_Disp_HanaRoleRevise, ItemList, NO_INDEX, false))
	{
		Adapter->SetIndex(2);
	}

	if (GfMenuItemAdapter* Adapter = GfMenuItemAdapter::CreateFromList(InItemInfoLayAcc[TXT_ptsp_id_dex$01], GfMenuItemAdapterMode_Disp_HanaRoleRevise, ItemList, NO_INDEX, false))
	{
		Adapter->SetIndex(3);
	}

	if (GfMenuItemAdapter* Adapter = GfMenuItemAdapter::CreateFromList(InItemInfoLayAcc[TXT_ptsp_id_agi$01], GfMenuItemAdapterMode_Disp_HanaRoleRevise, ItemList, NO_INDEX, false))
	{
		Adapter->SetIndex(4);
	}

	if (GfMenuItemAdapter* Adapter = GfMenuItemAdapter::CreateFromList(InItemInfoLayAcc[TXT_ptsp_id_luck$01], GfMenuItemAdapterMode_Disp_HanaRoleRevise, ItemList, NO_INDEX, false))
	{
		Adapter->SetIndex(5);
	}
}

void GfMenuObjHanaPartsMake::SetupNumSelect(ui::ObjAcc InNumSelectLayAcc)
{
	GfMenuReferenceAdapter::Create(InNumSelectLayAcc[TXT_num_select_value], QuantityRef, true);
	GfMenuReferenceAdapter::Create(InNumSelectLayAcc[TXT_num_select_total_price], TotalCrystalRef, true);
}

void GfMenuObjHanaPartsMake::RefreshItemList(ui::ObjAcc InItemListLayAcc)
{
	InItemListLayAcc[IMG_melist_base_make].SetDisp(not bCrystalMode);
	InItemListLayAcc[IMG_melist_base_crystal].SetDisp(bCrystalMode);
	InItemListLayAcc[TXT_melist_title_make].SetDisp(not bCrystalMode);
	InItemListLayAcc[TXT_melist_title_crystal].SetDisp(bCrystalMode);
	InItemListLayAcc[TXT_melist_col_make].SetDisp(not bCrystalMode);
	InItemListLayAcc[TXT_melist_col_crystal].SetDisp(bCrystalMode);

	for (uint32 i = 0; i < 9; ++i)
	{
		InItemListLayAcc[LAY_sbparts_make$(i)].SetDisp(not bCrystalMode);
		InItemListLayAcc[LAY_sbparts_crystal$(i)].SetDisp(bCrystalMode);
	}

	uint32 PartsId = PartsIdList->GetSelectId();

	for (uint32 i = 0; i < ItemObjList->GetSize(); ++i)
	{
		const GfMenuItemInfo& ItemInfo = ItemList->GetContents(i, true);
		ui::ObjAcc ItemLayAcc(ItemObjList->GetObj(i));
		GfHanaResult Result;
		bool bEnable;

		if (bCrystalMode)
		{
			bEnable = GfMenuHanaUtil::IsCrystalParts(PartsId, ItemInfo.Id, Result);
		}
		else
		{
			bEnable = GfMenuHanaUtil::IsMakeParts(PartsId, ItemInfo.Id, Result);
		}

		ItemLayAcc[TXT_sbpartsname$(i)].SetColor(bEnable ? "txt_normal2" : "txt_disable");
	}

	GfItemType ItemType = GfMenuReference::GetItemType();
	ui::ObjAcc ParentLayAcc(InItemListLayAcc.GetParentHandle());

	ParentLayAcc[LAY_stock].SetDisp(GfMenuHanaUtil::IsHanaItemType(ItemType));
}

void GfMenuObjHanaPartsMake::RefreshItemInfo(ui::ObjAcc InItemInfoLayAcc)
{
	uint32 PartsId = PartsIdList->GetSelectId();

	InItemInfoLayAcc[LAY_ptinfo02$01].SetDisp(PartsId and not mm::OneOf(PartsId, GfMenuHanaPartsId_Role, GfMenuHanaPartsId_Power));
	InItemInfoLayAcc[LAY_ptinfo03$01].SetDisp(PartsId == GfMenuHanaPartsId_Role);
}

void GfMenuObjHanaPartsMake::UpdatePartsList()
{
	PartsIdList->Clear();

	for (uint32 i = 0; i < MNU_HanaMode->GetRowCount(); ++i)
	{
		uint32 PartsId = MNU_HanaMode_ITEM_MAKE(MNU_HanaMode->GetFirstRowId() + i);

		if (PartsId)
		{
			PartsIdList->AddId(PartsId);
		}
	}
}

void GfMenuObjHanaPartsMake::MakePartsItemList()
{
	GfItemType ItemType;

	switch (PartsIdList->GetSelectId())
	{
		case GfMenuHanaPartsId_Role:
			ItemType = GfItemType_HanaRole;
			break;
		case GfMenuHanaPartsId_Attribute:
			ItemType = GfItemType_HanaAttribute;
			break;
		case GfMenuHanaPartsId_SupportArt1:
			ItemType = GfItemType_HanaSupportArt;
			break;
		case GfMenuHanaPartsId_ArtsEnhance1:
			ItemType = GfItemType_HanaArtsEnhance;
			break;
		case GfMenuHanaPartsId_Skill1:
			ItemType = GfItemType_HanaSkill;
			break;
		default:
			return;
	}

	UpdateItemList(ItemType);

	GfMenuReference::SetItemType(ItemType);

	ItemList->Sort(GfMenuObjSort::GetSortId(GetFirstSortGroupId(), SortIndex), false);
}

void GfMenuObjHanaPartsMake::UpdateItemList(GfItemType InType)
{
	ItemList->Clear();

	if (bCrystalMode)
	{
		GfMenuItemListBoxParams ItemListParams;

		ItemListParams.PageRowSize = 9;
		ItemListParams.PageColumnSize = 1;
		ItemListParams.bPageScroll = true;
		ItemListParams.Type = InType;

		ItemList->SetupFromBox(ItemListParams);

		static const uint32 PartsIds[] =
		{
			GfMenuHanaPartsId_Role,
			GfMenuHanaPartsId_Attribute,
			GfMenuHanaPartsId_ArtsEnhance1,
			GfMenuHanaPartsId_SupportArt1,
			GfMenuHanaPartsId_Skill1,
		};

		for (uint32 i = 0; i < ItemList->GetSize(); ++i)
		{
			const GfMenuItemInfo& ItemInfo = ItemList->GetContents(i);

			if (GfMenuHanaUtil::IsHanaItemType(ItemInfo.Type))
			{
				uint32 PartsId = PartsIds[ItemInfo.Type - GfItemType_HanaRole];

				if (GfMenuItemUtil::SearchEquipHanaParts(PartsId, ItemInfo.Id, ItemInfo.Handle))
				{
					ItemList->RemoveContents(i);

					i--;
				}
			}
		}

		for (uint32 i = 0; i + 1 < ItemList->GetSize(); ++i)
		{
			GfItemType ItemType = ItemList->GetContents(i).Type;
			uint32 ItemId = ItemList->GetContents(i).Id;

			for (uint32 j = i + 1; j < ItemList->GetSize(); ++j)
			{
				const GfMenuItemInfo& ItemInfo = ItemList->GetContents(j);

				if (ItemInfo.Type == ItemType and ItemInfo.Id == ItemId)
				{
					ItemList->GetContents(i).Count++;
					ItemList->RemoveContents(j);

					j--;
				}
			}
		}
	}
	else
	{
		GfMenuItemListHanaPartsParams ItemListParams;

		ItemListParams.PageRowSize = 9;
		ItemListParams.PageColumnSize = 1;
		ItemListParams.bPageScroll = true;
		ItemListParams.Type = InType;

		ItemList->SetupFromHanaParts(ItemListParams);
	}
}

uint32 GfMenuObjHanaPartsMake::GetFirstSortGroupId()
{
	uint32 PartsId = PartsIdList->GetSelectId();

	if (bCrystalMode)
	{
		return GfMenuHanaUtil::GetSortGroupId(PartsId);
	}
	else
	{
		return GfMenuHanaUtil::GetMakeSortGroupId(PartsId);
	}
}

void GfMenuObjHanaPartsMake::ExecMakeParts(uint32 InPartsId, uint32 InItemId)
{
	switch (InPartsId)
	{
		case GfMenuHanaPartsId_Role:
			GfGameUtilHana::ExchangeRoleParts(InItemId);
			break;
		case GfMenuHanaPartsId_Attribute:
			GfGameUtilHana::ExchangeAttributeParts(InItemId);
			break;
		case GfMenuHanaPartsId_SupportArt1:
			GfGameUtilHana::ExchangeSupportArtsParts(InItemId);
			break;
		case GfMenuHanaPartsId_Skill1:
			GfGameUtilHana::ExchangeSkillParts(InItemId);
			break;
		case GfMenuHanaPartsId_ArtsEnhance1:
			GfGameUtilHana::ExchangeArtsEnhanceParts(InItemId);
			break;
	}
}

void GfMenuObjHanaPartsMake::ExecConvertToCrystal(uint32 InPartsId, uint32 InItemId)
{
	switch (InPartsId)
	{
		case GfMenuHanaPartsId_Role:
		case GfMenuHanaPartsId_Attribute:
		case GfMenuHanaPartsId_SupportArt1:
		case GfMenuHanaPartsId_Skill1:
		case GfMenuHanaPartsId_ArtsEnhance1:
			GfGameUtilHana::ExecConvertToCrystal(InItemId);
			break;
	}
}

uint32 GfMenuObjHanaPartsMake::GetMakeItemCount(uint32 InItemId)
{
	uint32 CrystalCount = GfDataHana::GetCrystal() / GfDataHana::GetItemNeedCrystal(InItemId);
	uint32 EmptyParts = GfGameUtilHana::GetEmptyParts(InItemId);

	return mm::Math::Min(EmptyParts, CrystalCount);
}

void GfMenuObjHanaPartsMake::MainListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc MainLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			This->SetupMain(MainLayAcc);

			GfMenuObjOperationInfo::SetGuideText(GfMenuOperationGuideId_HanaPartsMake, GfMenuOperationInfoGuideType_MainMenu);
			GfMenuObjMainMenu::SetSubIndexText(GfMenuMainSubContentsId_HanaPartsMake);
			GfMenuObjMainMenu::CloseCharChange();

			ui::ControlHandle ControlHandle = SetCommonFadeIn(MainLayAcc, GfMenuCommonFadeType_Alpha, 1);

			HookControlEvent(MainLayAcc, ControlHandle);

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

				ReturnFSLayer(This->RootAcc, GfMenuFullscreen::GetLayerIndex(This->LayerId));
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
			ui::ControlHandle ControlHandle = SetCommonFadeOut(MainLayAcc, GfMenuCommonFadeType_Alpha, 2);

			HookControlEvent(MainLayAcc, ControlHandle);

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}

void GfMenuObjHanaPartsMake::PartsListListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc PartsLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			This->SetupPartsList(PartsLayAcc);

			static constexpr ui::Name PartsNames[] =
			{
				LAY_parts$0101,
				LAY_parts$0201,
				LAY_parts$0301,
				LAY_parts$0401,
				LAY_parts$0501,
			};

			GfMenuCursorControlParams CursorParams;

			CursorParams.ParentHandle = PartsLayAcc;
			CursorParams.CursorHandle = PartsLayAcc[IMG_parts_cursor];
			CursorParams.ObjNames = PartsNames;
			CursorParams.ObjNameCount = mm::CountOf(PartsNames);
			CursorParams.CursorParams.Type = ui::ControlCursorSelectType_Center;
			CursorParams.CursorParams.bDockAbsolute = true;

			This->PartsIdCursor <<= GfMenuObjUtil::CreateCursor(CursorParams);
			This->PartsIdCursor->Open(0);

			This->UpdatePartsList();

			SetupInputSelect(PartsLayAcc, 0, mm::CountOf(PartsNames));

			SendEvent(PartsLayAcc, GfMenuObjEvent_HanaPartsMakeEnable());

			break;
		}
		case ui::ObjEvent_InputSelect::EventType:
		{
			const ui::ObjEvent_InputSelect& Event = InEvent.As<ui::ObjEvent_InputSelect>();

			This->PartsIdList->SetIndex(Event.Index);

			if (This->PartsIdCursor->InputChange(This->PartsIdList->GetIndex(true)))
			{
				This->SortIndex = 0;
				This->MakePartsItemList();

				This->ItemCursor->SetDisp(false);

				This->RefreshItemList(This->RootAcc[LAY_metl_window]);
				This->RefreshItemInfo(This->RootAcc[LAY_metl_window]);

				if (Event.PrevIndex != NO_INDEX and Event.Index != Event.PrevIndex)
				{
					GfMenuObjUtil::PlaySeCursor();
				}

				uint32 SortId = GfMenuObjSort::GetSortId(This->GetFirstSortGroupId(), 0);

				GfMenuObjSort::SetSortLabelText(This->RootAcc[TXT_item_sort_label], SortId);
			}

			break;
		}
		case ui::ObjEvent_InputAction::EventType:
		{
			const ui::ObjEvent_InputAction& Event = InEvent.As<ui::ObjEvent_InputAction>();

			if (Event.Action == ui::InputActionType_Confirm)
			{
				if (not This->ItemList->IsEmpty())
				{
					SendEvent(PartsLayAcc, GfMenuObjEvent_HanaPartsMakeDisable());
					SendEvent(This->RootAcc[LAY_metl_window], GfMenuObjEvent_HanaPartsMakeEnable());

					GfMenuObjUtil::PlaySeConfirm();
				}
			}
			else if (Event.Action == ui::InputActionType_Cancel)
			{
				SendEvent(PartsLayAcc, GfMenuObjEvent_HanaPartsMakeDisable());
				SendEvent(This->RootAcc[LAY_main], GfMenuObjEvent_Close());

				GfMenuObjUtil::PlaySeCancel();
			}
			else if (Event.Action == ui::InputActionType_Action1)
			{
				This->bCrystalMode = not This->bCrystalMode;

				GfMenuObjOperationInfo::SetActionText(PartsLayAcc, ui::InputActionType_Action1, This->bCrystalMode);
				GfMenuObjOperationInfo::SetGuideText(This->bCrystalMode ? GfMenuOperationGuideId_HanaPartsCrystal : GfMenuOperationGuideId_HanaPartsMake, GfMenuOperationInfoGuideType_MainMenu);

				DisableInput(PartsLayAcc);

				if (This->bCrystalMode)
				{
					SendEvent(This->RootAcc[LAY_metl_window], GfMenuObjEvent_HanaPartsMakeCrystalMode());
				}
				else
				{
					SendEvent(This->RootAcc[LAY_metl_window], GfMenuObjEvent_HanaPartsMakeMode());
				}

				This->SortIndex = 0;
				This->MakePartsItemList();

				This->RefreshItemList(This->RootAcc[LAY_metl_window]);
				This->RefreshItemInfo(This->RootAcc[LAY_metl_window]);

				GfMenuObjUtil::PlaySeConfirm();

				uint32 SortId = GfMenuObjSort::GetSortId(This->GetFirstSortGroupId(), 0);

				GfMenuObjSort::SetSortLabelText(This->RootAcc[TXT_item_sort_label], SortId);
			}

			break;
		}
		case GfMenuObjEvent_HanaPartsMakeEnable::EventType:
		{
			GfMenuObjOperationInfo::Add(PartsLayAcc);
			GfMenuObjOperationInfo::SetActionText(PartsLayAcc, ui::InputActionType_Action1, This->bCrystalMode);

			EnableInput(PartsLayAcc);

			break;
		}
		case GfMenuObjEvent_HanaPartsMakeDisable::EventType:
		{
			GfMenuObjOperationInfo::Remove(PartsLayAcc);

			DisableInput(PartsLayAcc);

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}

void GfMenuObjHanaPartsMake::ItemListListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc ItemListLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			This->ItemObjList->Clear();
			This->ItemObjList->PickupObj(ItemListLayAcc, LAY_hpsub_tag$);

			This->SetupItemList(ItemListLayAcc);

			ui::ControlCursorColorParams CursorParams;

			CursorParams.DispObjNameList = IMG_hpsub_sltag$;
			CursorParams.ColorObjNameList = TXT_sbpartsname$;

			This->ItemCursor <<= ui::ControlCursorColor::Create(MM_TAG_CALL(), ItemListLayAcc, CursorParams, This->ItemObjList);
			This->ItemCursor->SetDisp(false);

			GfMenuObjUtil::CreateScrollbarPlugin(ItemListLayAcc[IMG_hpsub_scr_point], This->ItemList, IMG_hpsub_scr_line, true);

			This->SortIndex = 0;
			This->MakePartsItemList();

			This->RefreshItemList(ItemListLayAcc);
			This->RefreshItemInfo(ItemListLayAcc);

			DisableInput(ItemListLayAcc);

			GfMenuObjSort::SetSortLabelText(This->RootAcc[TXT_item_sort_label], GfMenuObjSort::GetSortId(GfMenuSortGroupId_HanaMakeRole, 0));

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (Event.Param == 1)
			{
				EnableInput(This->RootAcc[LAY_partsmake_window]);
			}

			break;
		}
		case ui::ObjEvent_InputSelect::EventType:
		{
			const ui::ObjEvent_InputSelect& Event = InEvent.As<ui::ObjEvent_InputSelect>();

			This->ItemList->SetIndex(Event.Index);

			if (This->ItemCursor->InputChange(This->ItemList->GetIndex(true)))
			{
				This->RefreshItemList(ItemListLayAcc);
				This->RefreshItemInfo(ItemListLayAcc);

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
				uint32 ItemId = This->ItemList->GetSelectId();
				uint32 PartsId = This->PartsIdList->GetSelectId();
				GfHanaResult Result;
				bool bEnable;

				if (This->bCrystalMode)
				{
					bEnable = GfMenuHanaUtil::IsCrystalParts(PartsId, ItemId, Result);
				}
				else
				{
					bEnable = GfMenuHanaUtil::IsMakeParts(PartsId, ItemId, Result);
				}

				if (bEnable)
				{
					SendEvent(ItemListLayAcc, GfMenuObjEvent_HanaPartsMakeDisable());
					SendEvent(This->RootAcc[LAY_make_diarog], GfMenuObjEvent_HanaPartsMakeEnable());

					if (not This->bCrystalMode)
					{
						GfMenuObjUtil::PlaySeConfirm();
					}
				}
				else
				{
					uint32 ErrorId;

					if (not This->bCrystalMode and Result == GfHanaResult_Condition)
					{
						ErrorId = GfMenuErrorId_MissingManual;
					}
					else if (Result == GfHanaResult_BoxFull)
					{
						ErrorId = GfMenuErrorId_ItemsFull;
					}
					else
					{
						ErrorId = GfMenuErrorId_NotEnoughCrystals;
					}

					GfMenuObjCommonText::OpenError(This->CallContext, ErrorId, false);

					GfMenuObjUtil::PlaySeError();
				}
			}
			else if (Event.Action == ui::InputActionType_Cancel)
			{
				SendEvent(ItemListLayAcc, GfMenuObjEvent_HanaPartsMakeDisable());
				SendEvent(This->RootAcc[LAY_partsmake_window], GfMenuObjEvent_HanaPartsMakeEnable());

				GfMenuObjUtil::PlaySeCancel();
			}
			else if (Event.Action == ui::InputActionType_Sort)
			{
				uint32 SortGroupId = This->GetFirstSortGroupId();

				if (SortGroupId)
				{
					GfMenuObjSort::Open(ItemListLayAcc, This->RootAcc[TXT_item_sort_label], SortGroupId, This->SortIndex);

					DisableInput(ItemListLayAcc);

					GfMenuObjOperationInfo::Remove(ItemListLayAcc);
				}
			}

			break;
		}
		case GfMenuObjEvent_HanaPartsMakeEnable::EventType:
		{
			GfMenuObjOperationInfo::Add(ItemListLayAcc);

			SetupInputSelect(ItemListLayAcc, This->ItemList);
			EnableInput(ItemListLayAcc);

			break;
		}
		case GfMenuObjEvent_HanaPartsMakeDisable::EventType:
		{
			GfMenuObjOperationInfo::Remove(ItemListLayAcc);

			This->ItemCursor->SetDisp(false);

			This->RefreshItemList(ItemListLayAcc);

			DisableInput(ItemListLayAcc);

			break;
		}
		case GfMenuObjEvent_HanaPartsMakeMode::EventType:
		case GfMenuObjEvent_HanaPartsMakeCrystalMode::EventType:
		{
			ui::ControlHandle ControlHandle = StartControl(ItemListLayAcc, GfMenuControlBuilder()
				.Motion("cmn_fade_motion_lr", "fade_in_r_early")
				.EndDefault()
				.EventParam(1));

			HookControlEvent(ItemListLayAcc, ControlHandle);

			break;
		}
		case GfMenuObjEvent_Sort::EventType:
		{
			const GfMenuObjEvent_Sort& Event = InEvent.As<GfMenuObjEvent_Sort>();

			EnableInput(ItemListLayAcc);

			GfMenuObjOperationInfo::Add(ItemListLayAcc);

			if (This->SortIndex != Event.SortIndex)
			{
				uint32 SortGroupId = This->GetFirstSortGroupId();

				if (SortGroupId)
				{
					This->ItemList->Sort(GfMenuObjSort::GetSortId(SortGroupId, Event.SortIndex), false);
					This->SortIndex = Event.SortIndex;

					This->RefreshItemList(ItemListLayAcc);
				}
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

void GfMenuObjHanaPartsMake::NumSelectListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc NumSelectLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			This->SetupNumSelect(NumSelectLayAcc);

			NumSelectLayAcc.SetDisp(false);

			break;
		}
		case ui::ObjEvent_InputSelect::EventType:
		{
			const ui::ObjEvent_InputSelect& Event = InEvent.As<ui::ObjEvent_InputSelect>();

			This->QuantityRef->SetValue(Event.Index);

			uint32 ItemId = This->ItemList->GetSelectId();
			uint32 CrystalCount;

			if (This->bCrystalMode)
			{
				CrystalCount = GfDataHana::GetItemDustCrystal(ItemId);
			}
			else
			{
				CrystalCount = GfDataHana::GetItemNeedCrystal(ItemId);
			}

			This->TotalCrystalRef->SetValue(CrystalCount * Event.Index);

			if (Event.PrevIndex != NO_INDEX and Event.Index != Event.PrevIndex)
			{
				GfMenuObjUtil::PlaySeCursor();
			}

			break;
		}
		case ui::ObjEvent_InputAction::EventType:
		{
			const ui::ObjEvent_InputAction& Event = InEvent.As<ui::ObjEvent_InputAction>();

			if (Event.Action == ui::InputActionType_Cancel)
			{
				SendEvent(NumSelectLayAcc, GfMenuObjEvent_HanaPartsMakeDisable());
				SendEvent(This->RootAcc[LAY_metl_window], GfMenuObjEvent_HanaPartsMakeEnable());

				GfMenuObjUtil::PlaySeCancel();

				break;
			}

			if (Event.Action != ui::InputActionType_Confirm)
			{
				break;
			}

			uint32 PartsId = This->PartsIdList->GetSelectId();
			uint32 ItemId = This->ItemList->GetSelectId();
			uint32 Quantity = This->QuantityRef->GetValue();

			if (Quantity == 0)
			{
				break;
			}

			for (uint32 i = 0; i < Quantity; ++i)
			{
				if (This->bCrystalMode)
				{
					This->ExecConvertToCrystal(PartsId, ItemId);
				}
				else
				{
					This->ExecMakeParts(PartsId, ItemId);
				}
			}

			GfMenuObjUtil::PlaySe(This->bCrystalMode ? GfMenuSeId_CrystalHanaParts : GfMenuSeId_MakeHanaParts);

			if (This->bCrystalMode)
			{
				GfMenuItemInfo ItemInfo = This->ItemList->GetSelectContents();

				ItemInfo.Count = Quantity;

				This->ItemList->DecItem(ItemInfo, false);

				This->RefreshItemList(This->RootAcc[LAY_metl_window]);

				if (This->ItemList->IsEmpty())
				{
					SendEvent(NumSelectLayAcc, GfMenuObjEvent_HanaPartsMakeDisable());
					SendEvent(This->RootAcc[LAY_partsmake_window], GfMenuObjEvent_HanaPartsMakeEnable());

					break;
				}
			}
			else
			{
				This->ItemList->GetSelectContents().Count += Quantity;
			}

			SendEvent(NumSelectLayAcc, GfMenuObjEvent_HanaPartsMakeDisable());
			SendEvent(This->RootAcc[LAY_metl_window], GfMenuObjEvent_HanaPartsMakeEnable());

			break;
		}
		case GfMenuObjEvent_HanaPartsMakeEnable::EventType:
		{
			GfMenuObjOperationInfo::Add(NumSelectLayAcc);

			ui::ControlHandle ControlHandle = SetCommonFadeIn(NumSelectLayAcc, GfMenuCommonFadeType_Alpha, 1);

			HookControlEvent(NumSelectLayAcc, ControlHandle);

			uint32 ItemId = This->ItemList->GetSelectId();

			NumSelectLayAcc[LAY_select_make].SetDisp(not This->bCrystalMode);
			NumSelectLayAcc[LAY_select_crystal].SetDisp(This->bCrystalMode);

			uint32 ItemCount;

			if (This->bCrystalMode)
			{
				ItemCount = GfGameUtilHana::GetConvertToCrystal(ItemId);
			}
			else
			{
				ItemCount = This->GetMakeItemCount(ItemId);
			}

			SetupInputSelect(NumSelectLayAcc, 0, ItemCount + 1);
			EnableInput(NumSelectLayAcc);

			This->QuantityRef->SetMax(ItemCount);

			break;
		}
		case GfMenuObjEvent_HanaPartsMakeDisable::EventType:
		{
			GfMenuObjOperationInfo::Remove(NumSelectLayAcc);

			ui::ControlHandle ControlHandle = SetCommonFadeOut(NumSelectLayAcc, GfMenuCommonFadeType_Alpha, 2);

			HookControlEvent(NumSelectLayAcc, ControlHandle);

			DisableInput(NumSelectLayAcc);

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}
