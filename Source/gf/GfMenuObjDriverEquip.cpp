#include "GfMenuObjDriverEquip.h"

#include "GfDataDriver.h"
#include "GfEquipUtil.h"
#include "GfGameManager.h"
#include "GfItemUtil.h"
#include "GfMenuDriverList.h"
#include "GfMenuFullscreen.h"
#include "GfMenuItemAdapter.h"
#include "GfMenuItemList.h"
#include "GfMenuItemUtil.h"
#include "GfMenuObjCharSelect.h"
#include "GfMenuObjCommonStatus.h"
#include "GfMenuObjCommonText.h"
#include "GfMenuObjMainMenu.h"
#include "GfMenuObjOperationInfo.h"
#include "GfMenuObjSort.h"
#include "GfMenuObjUtil.h"
#include "GfMenuReference.h"
#include "UIO_mnu084_dr_equip.h"

#include "ui/SelectObjList.h"

GfMenuObjDriverEquip::GfMenuObjDriverEquip(ui::ObjHandle InRootHandle)
	: GfMenuObj(InRootHandle)
{
}

GfMenuObjDriverEquip::~GfMenuObjDriverEquip()
{
}

void GfMenuObjDriverEquip::Initialize()
{
	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];

	CreateListener<MainListener>(this, MainLayAcc);
	AttachExternalCall(GfMenuCallContextType_DriverEquip, MainLayAcc);
	CreateListener<SlotListener>(this, RootAcc[LAY_equip_slot]);
	CreateListener<ItemListListener>(this, RootAcc[LAY_item_list]);
	CreateListener<EquipItemListener>(this, RootAcc[LAY_equip]);

	BoxItemObjList <<= ui::SelectObjList::Create(MM_TAG_CALL(), GfMem_Program);
	BoxItemObjList->PickupObj(RootAcc[LAY_item_list], LAY_item$);

	BoxItemList <<= GfMenuItemList::Create(MM_TAG_CALL());
	SlotItemList <<= GfMenuItemList::Create(MM_TAG_CALL());

	ui::ListInfoParams SlotItemListParams;

	SlotItemListParams.PageRowSize = GF_DRIVER_ACCESSORY_MAX;

	SlotItemList->Initialize(GfMem_Program, SlotItemListParams);

	DriverList <<= GfMenuDriverList::Create(MM_TAG_CALL());

	GfMenuDriverListPartyParams DriverListParams;

	DriverListParams.Type = GfMenuDriverListPartyType_All;

	DriverList->SetupFromParty(DriverListParams);

	CallContext <<= GfMenuCallContext::Create(MM_TAG_CALL());

	DisableInput(RootAcc[LAY_equip_slot]);
	DisableInput(RootAcc[LAY_item_list]);

	GfMenuObj::Initialize();
}

void GfMenuObjDriverEquip::UpdateEquipItemList()
{
	uint32 DriverId = GfMenuReference::GetDriver(0);

	SlotItemList->Clear();

	uint32 SlotCount = GfMenuItemUtil::GetAccessorySlotCount(DriverId);

	for (uint32 i = 0; i < SlotCount; ++i)
	{
		GfMenuItemInfo ItemInfo;

		ItemInfo.Type = GfItemType_Accessory;
		ItemInfo.Id = GfDataDriver::GetAccessoryItemId(DriverId, i);
		ItemInfo.Count = ItemInfo.Id ? 1 : 0;

		SlotItemList->AddContents(ItemInfo);
	}
}

void GfMenuObjDriverEquip::UpdateBoxItemList()
{
	GfMenuItemListBoxParams ItemListParams;

	ItemListParams.Type = GfItemType_Accessory;
	ItemListParams.PageRowSize = BoxItemObjList->GetSize();
	ItemListParams.bPageScroll = true;

	BoxItemList->SetupFromBox(ItemListParams);
}

void GfMenuObjDriverEquip::SetupEquipItem(ui::ObjAcc InEquipItemLayAcc)
{
	GfMenuItemAdapter::CreateFromList(InEquipItemLayAcc[TXT_equip_item_tag], GfMenuItemAdapterMode_Text_Name, SlotItemList, NO_INDEX, false);
	GfMenuItemAdapter::CreateFromList(InEquipItemLayAcc[TXT_equip_item_info], GfMenuItemAdapterMode_Text_Caption, SlotItemList, NO_INDEX, false);
	GfMenuItemAdapter::CreateFromList(InEquipItemLayAcc[IMG_equip_item_reality_icon], GfMenuItemAdapterMode_Img_RareIcon, SlotItemList, NO_INDEX, false);
}

void GfMenuObjDriverEquip::SetupItemList(ui::ObjAcc InItemListLayAcc)
{
	for (uint32 i = 0; i < BoxItemObjList->GetSize(); ++i)
	{
		GfMenuItemAdapter::CreateFromList(InItemListLayAcc[IMG_item_tag_icon$(i)], GfMenuItemAdapterMode_Img_IconAll, BoxItemList, i, false);
		GfMenuItemAdapter::CreateFromList(InItemListLayAcc[TXT_item_tag$(i)], GfMenuItemAdapterMode_Text_Name, BoxItemList, i, false);
		GfMenuItemAdapter::CreateFromList(InItemListLayAcc[IMG_item_rarity$(i)], GfMenuItemAdapterMode_Img_RareIcon, BoxItemList, i, false);

		InItemListLayAcc[IMG_item_tag_select$(i)].SetDisp(false);
	}

	GfMenuItemAdapter::CreateFromList(InItemListLayAcc[TXT_item_list_info], GfMenuItemAdapterMode_Text_Caption, BoxItemList, NO_INDEX, false);
}

void GfMenuObjDriverEquip::RefreshItemList(ui::ObjAcc InItemListLayAcc, uint32 InSlotIndex)
{
	uint32 DriverId = GfMenuReference::GetDriver(0);

	for (uint32 i = 0; i < BoxItemObjList->GetSize(); ++i)
	{
		const GfMenuItemInfo& ItemInfo = BoxItemList->GetContents(i, true);
		uint32 EquipDriverId = GfMenuItemUtil::SearchEquipAccessory(ItemInfo.Id, ItemInfo.Handle);
		ui::ObjAcc EquipTxtAcc = InItemListLayAcc[TXT_item_qeuip_driver$(i)];

		EquipTxtAcc.SetDisp(EquipDriverId != 0);

		if (EquipDriverId)
		{
			EquipTxtAcc.SetText(GfDataDriver::GetName(EquipDriverId));

			if (EquipDriverId == DriverId)
			{
				EquipTxtAcc.SetColor("txt_normal");
			}
			else
			{
				EquipTxtAcc.SetColor("txt_disable");
			}
		}

		GfMenuCanEquipResult Result = GfMenuItemUtil::CanEquipAccessory(ItemInfo.Id, ItemInfo.Handle, DriverId, InSlotIndex);

		if (mm::OneOf(Result, GfMenuCanEquipResult_OK, GfMenuCanEquipResult_EquippedByOther, GfMenuCanEquipResult_InvalidModelChange))
		{
			InItemListLayAcc[TXT_item_tag$(i)].LoadDefaultColor();
		}
		else
		{
			InItemListLayAcc[TXT_item_tag$(i)].SetColor("txt_disable");
		}
	}
}

void GfMenuObjDriverEquip::EquipItem(ui::ObjAcc InItemListLayAcc, uint32 InDriverId, uint32 InSlotIndex, const GfMenuItemInfo& InItemInfo)
{
	GfEquipUtil::EquipAccessory(InDriverId, InSlotIndex, InItemInfo.Id, InItemInfo.Handle);

	SlotItemList->GetSelectContents() = InItemInfo;

	RefreshItemList(InItemListLayAcc, InSlotIndex);
}

void GfMenuObjDriverEquip::RemoveItem(ui::ObjAcc InItemListLayAcc, uint32 InDriverId, uint32 InSlotIndex)
{
	GfEquipUtil::EquipAccessory(InDriverId, InSlotIndex, 0);

	SlotItemList->GetSelectContents() = GfMenuItemInfo();

	RefreshItemList(InItemListLayAcc, InSlotIndex);
}

void GfMenuObjDriverEquip::SetupSlot(ui::ObjAcc InSlotLayAcc)
{
	UpdateEquipItemList();

	for (uint32 i = 0; i < GF_DRIVER_ACCESSORY_MAX; ++i)
	{
		GfMenuItemAdapter::CreateFromList(InSlotLayAcc[IMG_slot_icon$(i)], GfMenuItemAdapterMode_Img_IconAll, SlotItemList, i, false);

		InSlotLayAcc[IMG_slot_select$(i)].SetDisp(false);
		InSlotLayAcc[IMG_slot_hold$(i)].SetDisp(false);
	}
}

void GfMenuObjDriverEquip::RefreshSlot(ui::ObjAcc InSlotLayAcc)
{
	uint32 SlotCount = SlotItemList->GetSize();

	for (uint32 i = 0; i < GF_DRIVER_ACCESSORY_MAX; ++i)
	{
		ui::ObjAcc SlotLayAcc = InSlotLayAcc[LAY_slot$(i)];

		SlotLayAcc.SetDisp(SlotCount > i);
		SlotLayAcc.UpdateLayoutSize();

		ui::ObjAcc SelectImgAcc = InSlotLayAcc[IMG_slot_select$(i)];

		SelectImgAcc.StopAnimation();
		SelectImgAcc.SetDisp(false);
	}

	mm::Recti16 CenterRect = InSlotLayAcc.GetLayoutRect("slot_center");
	mm::Recti16 RangeRect = InSlotLayAcc.GetLayoutRect("slot_range");

	GfMenuObjUtil::PlaceObjectsHorz(InSlotLayAcc, LAY_slot$, SlotCount, mm::Recti16::GetCenter(CenterRect), RangeRect.X - CenterRect.X);
}

void GfMenuObjDriverEquip::RefreshExpandOperation()
{
	bool bEnable = false;

	if (GfGameManager::IsClearGame())
	{
		if (not GfDataDriver::IsAccessoryExEnable(GfMenuReference::GetDriver(0)))
		{
			bEnable = GfItemUtil::GetBoxItemCount(GfPreciousItemId_EquipSlotExpand) > 0;
		}
	}

	GfMenuObjOperationInfo::SetActionEnable(RootAcc[LAY_equip_slot], ui::InputActionType_Action2, bEnable);
}

void GfMenuObjDriverEquip::MainListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc MainLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			MainLayAcc.SetDisp(true);

			StartControl(MainLayAcc, GfMenuControlBuilder()
				.Motion("cmn_fade_motion_lr", "fade_in_l_early")
				.EventParam(1));

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (Event.Param == 1)
			{
				SendEvent(MainLayAcc[LAY_equip_slot], GfMenuObjEvent_Open());
			}
			else if (Event.Param == 2)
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
			StartControl(MainLayAcc, GfMenuControlBuilder()
				.Motion("cmn_fade_motion_lr", "fade_out_l_early")
				.EndDefault()
				.EndHide()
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

void GfMenuObjDriverEquip::SlotListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc SlotLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			This->SetupSlot(SlotLayAcc);
			This->RefreshSlot(SlotLayAcc);
			This->RefreshExpandOperation();

			GfMenuReference::SetDriverVirtualAccessorySlot(0);

			break;
		}
		case ui::ObjEvent_InputSelect::EventType:
		{
			const ui::ObjEvent_InputSelect& Event = InEvent.As<ui::ObjEvent_InputSelect>();

			This->SlotItemList->SetIndex(Event.Index);

			if (Event.PrevIndex != NO_INDEX)
			{
				ui::ObjAcc PrevSelectImgAcc = SlotLayAcc[IMG_slot_select$(Event.PrevIndex)];

				PrevSelectImgAcc.StopAnimation();
				PrevSelectImgAcc.SetDisp(false);
			}

			ui::ObjAcc SelectImgAcc = SlotLayAcc[IMG_slot_select$(Event.Index)];

			SelectImgAcc.SetDisp(true);
			SelectImgAcc.StartAnimation("loop");

			GfMenuReference::SetDriverVirtualAccessorySlot(Event.Index);

			uint32 SelectItemId = This->SlotItemList->GetSelectId();

			GfMenuObjOperationInfo::SetActionEnable(SlotLayAcc, ui::InputActionType_Action1, SelectItemId != 0);

			This->RefreshItemList(This->RootAcc[LAY_item_list], Event.Index);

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
				if (not This->BoxItemList->IsEmpty())
				{
					SendEvent(SlotLayAcc, GfMenuObjEvent_DriverEquipDisable());
					SendEvent(This->RootAcc[LAY_item_list], GfMenuObjEvent_DriverEquipEnable());

					GfMenuObjMainMenu::CloseCharChange();
					GfMenuObjUtil::PlaySeConfirm();
				}
				else
				{
					GfMenuObjUtil::PlaySeCancel();
				}
			}
			else if (Event.Action == ui::InputActionType_Cancel)
			{
				GfMenuObjOperationInfo::Remove(SlotLayAcc);

				SendEvent(This->RootAcc[LAY_main], GfMenuObjEvent_Close());
				DisableInput(SlotLayAcc);

				GfMenuObjMainMenu::DisableCharChange();
				GfMenuReference::SetDriverVirtualAccessorySlot(0);

				GfMenuObjUtil::PlaySeCancel();
			}
			else if (Event.Action == ui::InputActionType_Action1)
			{
				uint32 DriverId = GfMenuReference::GetDriver(0);
				uint32 SlotIndex = This->SlotItemList->GetIndex(true);

				if (GfDataDriver::GetAccessoryItemId(DriverId, SlotIndex))
				{
					This->RemoveItem(This->RootAcc[LAY_item_list], DriverId, SlotIndex);

					GfMenuObjOperationInfo::SetActionEnable(SlotLayAcc, ui::InputActionType_Action1, false);
					GfMenuObjUtil::PlaySe(GfMenuSeId_EquipAccessory);
				}
			}
			else if (Event.Action == ui::InputActionType_Action2)
			{
				if (not GfDataDriver::IsAccessoryExEnable(GfMenuReference::GetDriver(0)))
				{
					This->CallContextWindowId = GfMenuCommonWindowId_ExpandEquipSlot;
					This->CallContext->Reset();

					GfMenuObjCommonText::Open(This->CallContext, This->CallContextWindowId, false);

					SetCallContextEventHandler(This->CallContext, SlotLayAcc);
				}
			}
			else if (Event.Action == ui::InputActionType_ToggleStatus)
			{
				GfMenuObjCommonStatus::ToggleDriver();
				GfMenuObjOperationInfo::SetActionText(SlotLayAcc, ui::InputActionType_ToggleStatus, GfMenuObjCommonStatus::IsOpenDriver() ? 0 : 1);
			}

			break;
		}
		case GfMenuObjEvent_Open::EventType:
		{
			GfMenuObjMainMenu::SetSubIndexText(GfMenuMainSubContentsId_Accessories);

			ResetInputSelect(SlotLayAcc);
			SetupInputSelect(SlotLayAcc, 0, This->SlotItemList->GetSize());
			SendEvent(SlotLayAcc, GfMenuObjEvent_DriverEquipEnable());

			break;
		}
		case GfMenuObjEvent_CallContextResult::EventType:
		{
			const GfMenuObjEvent_CallContextResult& Event = InEvent.As<GfMenuObjEvent_CallContextResult>();

			if (Event.Result.Value1 == 0 and Event.Id == This->CallContext->GetId())
			{
				if (This->CallContextWindowId == GfMenuCommonWindowId_ExpandEquipSlot)
				{
					uint32 DriverId = GfMenuReference::GetDriver(0);

					GfItemUtil::DecItemBox(GfPreciousItemId_EquipSlotExpand, 1);
					GfDataDriver::SetAccessoryExEnable(DriverId, true);

					This->UpdateEquipItemList();
					This->RefreshSlot(SlotLayAcc);

					ResetInputSelect(SlotLayAcc);
					SetupInputSelect(SlotLayAcc, This->SlotItemList);

					This->RefreshExpandOperation();
				}
			}

			break;
		}
		case GfMenuObjEvent_DriverEquipEnable::EventType:
		{
			GfMenuObjOperationInfo::Add(SlotLayAcc);

			uint32 SelectItemId = This->SlotItemList->GetSelectId();

			GfMenuObjOperationInfo::SetActionEnable(SlotLayAcc, ui::InputActionType_Action1, SelectItemId != 0);
			GfMenuObjOperationInfo::SetGuideText(GfMenuOperationGuideId_SelectEquipSlot, GfMenuOperationInfoGuideType_MainMenu);
			GfMenuObjMainMenu::OpenCharChange(SlotLayAcc, GfMainMenuCharChangeMode_Driver, false);

			EnableInput(SlotLayAcc);

			GfMenuReference::SetDriverVirtualAccessoryItem(0);

			break;
		}
		case GfMenuObjEvent_DriverEquipDisable::EventType:
		{
			GfMenuObjOperationInfo::Remove(SlotLayAcc);

			DisableInput(SlotLayAcc);

			break;
		}
		case GfMenuObjEvent_CharChange::EventType:
		{
			const GfMenuObjEvent_CharChange& Event = InEvent.As<GfMenuObjEvent_CharChange>();

			GfMenuReference::SetDriver(0, Event.Id);

			ui::ObjAcc SelectImgAcc = SlotLayAcc[IMG_slot_select$(This->SlotItemList->GetIndex(true))];

			SelectImgAcc.StopAnimation();
			SelectImgAcc.SetDisp(false);

			This->UpdateEquipItemList();
			This->RefreshSlot(SlotLayAcc);
			This->RefreshItemList(This->RootAcc[LAY_item_list], This->SlotItemList->GetIndex(true));
			This->RefreshExpandOperation();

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

void GfMenuObjDriverEquip::ItemListListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc ItemListLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			This->UpdateBoxItemList();
			This->SetupItemList(ItemListLayAcc);

			GfMenuObjUtil::CreateScrollbarPlugin(ItemListLayAcc[IMG_item_list_scroll_bar], This->BoxItemList, IMG_item_list_scroll_base, true);

			SendEvent(ItemListLayAcc, GfMenuObjEvent_DriverEquipDisable());

			This->SortIndex = 0;

			uint32 SortId = GfMenuObjSort::GetSortId(GfMenuSortGroupId_Accessory, This->SortIndex);

			GfMenuObjSort::SetSortLabelText(This->RootAcc[TXT_item_sort_label], SortId);

			This->BoxItemList->Sort(SortId, false);

			This->RefreshItemList(ItemListLayAcc, This->SlotItemList->GetIndex(true));

			break;
		}
		case ui::ObjEvent_InputSelect::EventType:
		{
			const ui::ObjEvent_InputSelect& Event = InEvent.As<ui::ObjEvent_InputSelect>();

			uint32 PrevPageIndex = This->BoxItemList->GetIndex(true);

			This->BoxItemList->SetIndex(Event.Index);

			GfMenuReference::SetDriverVirtualAccessoryItem(This->BoxItemList->GetSelectId());

			uint32 PageIndex = This->BoxItemList->GetIndex(true);

			if (Event.PrevIndex != NO_INDEX)
			{
				ItemListLayAcc[IMG_item_tag_select$(PrevPageIndex)].SetDisp(false);
			}

			ItemListLayAcc[IMG_item_tag_select$(PageIndex)].SetDisp(true);

			This->RefreshItemList(ItemListLayAcc, This->SlotItemList->GetIndex(true));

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
				uint32 SlotIndex = This->SlotItemList->GetIndex(true);
				const GfMenuItemInfo& ItemInfo = This->BoxItemList->GetSelectContents();
				GfMenuCanEquipResult Result = GfMenuItemUtil::CanEquipAccessory(ItemInfo.Id, ItemInfo.Handle, DriverId, SlotIndex);

				if (Result == GfMenuCanEquipResult_OK)
				{
					This->EquipItem(ItemListLayAcc, DriverId, SlotIndex, ItemInfo);

					SendEvent(ItemListLayAcc, GfMenuObjEvent_DriverEquipDisable());
					SendEvent(This->RootAcc[LAY_equip_slot], GfMenuObjEvent_DriverEquipEnable());

					GfMenuObjOperationInfo::SetActionEnable(This->RootAcc[LAY_equip_slot], ui::InputActionType_Action1, true);
					GfMenuObjUtil::PlaySe(GfMenuSeId_EquipAccessory);
				}
				else if (Result == GfMenuCanEquipResult_EquippedByOther)
				{
					This->CallContextWindowId = GfMenuCommonWindowId_EquippedByOtherRemove;
					This->CallContext->Reset();

					GfMenuObjCommonText::Open(This->CallContext, This->CallContextWindowId, false);

					SetCallContextEventHandler(This->CallContext, ItemListLayAcc);
				}
				else if (Result == GfMenuCanEquipResult_InvalidModelChange)
				{
					This->CallContextWindowId = GfMenuCommonWindowId_CannotEquipMultipleModelChangeItem;
					This->CallContext->Reset();

					GfMenuObjCommonText::Open(This->CallContext, This->CallContextWindowId, false);
					GfMenuObjUtil::PlaySeCancel();
				}
				else if (uint32 ErrorId = GfMenuItemUtil::GetEquipErrorWindowId(Result))
				{
					This->CallContextWindowId = 0;
					This->CallContext->Reset();

					GfMenuObjCommonText::OpenError(This->CallContext, ErrorId, false);
					GfMenuObjUtil::PlaySeCancel();
				}
			}
			else if (Event.Action == ui::InputActionType_Cancel)
			{
				SendEvent(ItemListLayAcc, GfMenuObjEvent_DriverEquipDisable());
				SendEvent(This->RootAcc[LAY_equip_slot], GfMenuObjEvent_DriverEquipEnable());

				GfMenuObjOperationInfo::Remove(ItemListLayAcc);
				GfMenuObjUtil::PlaySeCancel();
			}
			else if (Event.Action == ui::InputActionType_Sort)
			{
				GfMenuObjSort::Open(ItemListLayAcc, This->RootAcc[TXT_item_sort_label], GfMenuSortGroupId_Accessory, This->SortIndex);

				DisableInput(ItemListLayAcc);

				GfMenuObjOperationInfo::Remove(ItemListLayAcc);
			}
			else if (Event.Action == ui::InputActionType_ToggleStatus)
			{
				GfMenuObjCommonStatus::ToggleDriver();
				GfMenuObjOperationInfo::SetActionText(ItemListLayAcc, ui::InputActionType_ToggleStatus, GfMenuObjCommonStatus::IsOpenDriver() ? 0 : 1);
			}

			break;
		}
		case GfMenuObjEvent_CallContextResult::EventType:
		{
			const GfMenuObjEvent_CallContextResult& Event = InEvent.As<GfMenuObjEvent_CallContextResult>();

			if (Event.Result.Value1 == 0 and Event.Id == This->CallContext->GetId())
			{
				if (This->CallContextWindowId == GfMenuCommonWindowId_EquippedByOtherRemove)
				{
					const GfMenuItemInfo& ItemInfo = This->BoxItemList->GetSelectContents();
					uint32 DriverId = GfMenuReference::GetDriver(0);
					uint32 SlotIndex = This->SlotItemList->GetIndex(true);
					uint32 EquipSlotIndex;
					uint32 EquipDriverId = GfMenuItemUtil::SearchEquipAccessory(ItemInfo.Id, ItemInfo.Handle, &EquipSlotIndex);

					if (EquipDriverId)
					{
						GfEquipUtil::EquipAccessory(EquipDriverId, EquipSlotIndex, 0);

						This->EquipItem(ItemListLayAcc, DriverId, SlotIndex, ItemInfo);

						SendEvent(ItemListLayAcc, GfMenuObjEvent_DriverEquipDisable());
						SendEvent(This->RootAcc[LAY_equip_slot], GfMenuObjEvent_DriverEquipEnable());

						GfMenuObjOperationInfo::SetActionEnable(This->RootAcc[LAY_equip_slot], ui::InputActionType_Action1, true);
						GfMenuObjUtil::PlaySe(GfMenuSeId_EquipAccessory);
					}
				}
			}

			break;
		}
		case GfMenuObjEvent_DriverEquipEnable::EventType:
		{
			GfMenuObjOperationInfo::Add(ItemListLayAcc);
			GfMenuObjOperationInfo::SetActionText(ItemListLayAcc, ui::InputActionType_ToggleStatus, GfMenuObjCommonStatus::IsOpenDriver() ? 0 : 1);
			GfMenuObjOperationInfo::SetGuideText(GfMenuOperationGuideId_EquipAccessory, GfMenuOperationInfoGuideType_MainMenu);

			uint32 PageIndex = This->BoxItemList->GetIndex(true);

			for (uint32 i = 0; i < This->BoxItemObjList->GetSize(); ++i)
			{
				ItemListLayAcc[IMG_item_tag_select$(i)].SetDisp(i == PageIndex);
			}

			uint32 SlotIndex = This->SlotItemList->GetIndex(true);

			This->RootAcc[IMG_slot_hold$(SlotIndex)].SetDisp(true);
			This->RootAcc[IMG_slot_hold$(SlotIndex)].StartAnimation("loop");

			ResetInputSelect(ItemListLayAcc);
			SetupInputSelect(ItemListLayAcc, This->BoxItemList);
			EnableInput(ItemListLayAcc);

			break;
		}
		case GfMenuObjEvent_DriverEquipDisable::EventType:
		{
			GfMenuObjOperationInfo::Remove(ItemListLayAcc);

			for (uint32 i = 0; i < This->BoxItemObjList->GetSize(); ++i)
			{
				ItemListLayAcc[IMG_item_tag_select$(i)].SetDisp(false);
			}

			uint32 SlotIndex = This->SlotItemList->GetIndex(true);

			This->RootAcc[IMG_slot_hold$(SlotIndex)].StopAnimation();
			This->RootAcc[IMG_slot_hold$(SlotIndex)].SetDisp(false);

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

				uint32 SortId = GfMenuObjSort::GetSortId(GfMenuSortGroupId_Accessory, This->SortIndex);

				This->BoxItemList->Sort(SortId, false);

				This->RefreshItemList(ItemListLayAcc, This->SlotItemList->GetIndex(true));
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

void GfMenuObjDriverEquip::EquipItemListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc EquipItemLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			This->SetupEquipItem(EquipItemLayAcc);

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}
