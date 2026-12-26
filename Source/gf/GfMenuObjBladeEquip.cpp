#include "GfMenuObjBladeEquip.h"

#include "GfDataBlade.h"
#include "GfEquipUtil.h"
#include "GfItemUtil.h"
#include "GfMenuAdapterManager.h"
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
#include "GfOrbRecipeUtil.h"
#include "UIO_mnu072_blade_orb.h"

#include "ui/SelectObjList.h"

GfMenuObjBladeEquip::GfMenuObjBladeEquip(ui::ObjHandle InRootHandle)
	: GfMenuObj(InRootHandle)
{
}

GfMenuObjBladeEquip::~GfMenuObjBladeEquip()
{
}

void GfMenuObjBladeEquip::Initialize()
{
	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];

	CreateListener<MainListener>(this, MainLayAcc);
	AttachExternalCall(GfMenuCallContextType_BladeEquip, MainLayAcc);
	CreateListener<SlotListener>(this, RootAcc[LAY_eqpac_slot]);
	CreateListener<ItemListListener>(this, RootAcc[LAY_stockac_list]);

	BoxItemObjList <<= ui::SelectObjList::Create(MM_TAG_CALL(), GfMem_Program);
	BoxItemObjList->PickupObj(RootAcc[LAY_stockac_list], LAY_stcklist$);

	BoxItemList <<= GfMenuItemList::Create(MM_TAG_CALL());
	SlotItemList <<= GfMenuItemList::Create(MM_TAG_CALL());

	ui::ListInfoParams SlotListParams;

	SlotListParams.PageRowSize = GF_BLADE_ORB_MAX;

	SlotItemList->Initialize(GfMem_Program, SlotListParams);

	CallContext <<= GfMenuCallContext::Create(MM_TAG_CALL());

	DisableInput(RootAcc[LAY_eqpac_slot]);
	DisableInput(RootAcc[LAY_stockac_list]);

	GfMenuObj::Initialize();
}

void GfMenuObjBladeEquip::UpdateSlotItemList()
{
	uint32 BladeId = GfMenuReference::GetBlade(0);
	uint32 OrbSlotCount = GfDataBlade::GetOrbSlotCount(BladeId);

	SlotItemList->Clear();

	for (uint32 i = 0; i < OrbSlotCount; ++i)
	{
		GfMenuItemInfo ItemInfo;

		ItemInfo.Type = GfItemType_Orb;
		ItemInfo.Id = GfDataBlade::GetOrbItemId(BladeId, i);
		ItemInfo.Count = ItemInfo.Id != 0;

		SlotItemList->AddContents(ItemInfo);
	}
}

void GfMenuObjBladeEquip::UpdateBoxItemList()
{
	BoxItemList->Clear();

	GfMenuItemListBoxParams ItemListBoxParams;

	ItemListBoxParams.Type = GfItemType_Orb;
	ItemListBoxParams.PageRowSize = BoxItemObjList->GetSize();
	ItemListBoxParams.bPageScroll = true;

	BoxItemList->SetupFromBox(ItemListBoxParams);

	if (BoxItemList->IsEmpty())
	{
		BoxItemList->Initialize(GfMem_Program, ItemListBoxParams);
	}

	mm::InlineVector<GfItem, 1024> EmptyOrbItems;

	GfItemUtil::GetInfo(EmptyOrbItems, GfItemType_EmptyOrb, false);

	for (const GfItem& Item : EmptyOrbItems)
	{
		GfMenuItemInfo ItemInfo;

		ItemInfo.Type = GfItemType_EmptyOrb;
		ItemInfo.Id = Item.Id;
		ItemInfo.Count = Item.Count;
		ItemInfo.Handle = Item.Handle;

		BoxItemList->AddContents(ItemInfo);
	}
}

void GfMenuObjBladeEquip::SetupSlot(ui::ObjAcc InSlotLayAcc)
{
	GfMenuAdapterManager::BeginAddAfterUpdate();

	GfMenuItemAdapter::CreateFromList(InSlotLayAcc[TXT_eqasc_name], GfMenuItemAdapterMode_Text_Name, SlotItemList, NO_INDEX, false);
	GfMenuItemAdapter::CreateFromList(InSlotLayAcc[TXT_eqpasc_iftxt], GfMenuItemAdapterMode_Text_Caption, SlotItemList, NO_INDEX, false);
	GfMenuItemAdapter::CreateFromList(InSlotLayAcc[IMG_eqp_raicon], GfMenuItemAdapterMode_Img_RareIcon, SlotItemList, NO_INDEX, false);

	for (uint32 i = 0; i < GF_BLADE_ORB_MAX; ++i)
	{
		GfMenuItemAdapter::CreateFromList(InSlotLayAcc[IMG_asc_icon$(i)], GfMenuItemAdapterMode_Img_CategoryIcon, SlotItemList, i, false);

		InSlotLayAcc[IMG_slot_select$(i)].SetDisp(false);
		InSlotLayAcc[IMG_slot_hold$(i)].SetDisp(false);
	}

	GfMenuAdapterManager::EndAddAfterUpdate();
}

void GfMenuObjBladeEquip::SetupItemList(ui::ObjAcc InItemListLayAcc)
{
	GfMenuAdapterManager::BeginAddAfterUpdate();

	for (uint32 i = 0; i < BoxItemObjList->GetSize(); ++i)
	{
		GfMenuItemAdapter::CreateFromList(InItemListLayAcc[IMG_aslist_icon$(i)], GfMenuItemAdapterMode_Img_IconAll, BoxItemList, i, false);

		if (GfMenuItemAdapter* Adapter = GfMenuItemAdapter::CreateFromList(InItemListLayAcc[TXT_aslist_name$(i)], GfMenuItemAdapterMode_Text_Name, BoxItemList, i, false))
		{
			Adapter->SetLinkDispObjHandle(InItemListLayAcc[LAY_stcklist$(i)]);
		}

		GfMenuItemAdapter::CreateFromList(InItemListLayAcc[IMG_list_rea$(i)], GfMenuItemAdapterMode_Img_RareIcon, BoxItemList, i, false);
		GfMenuItemAdapter::CreateFromList(InItemListLayAcc[TXT_list_num$(i)], GfMenuItemAdapterMode_Num_Count, BoxItemList, i, false);
		GfMenuItemAdapter::CreateFromList(InItemListLayAcc[TXT_list_max$(i)], GfMenuItemAdapterMode_Num_CountMax, BoxItemList, i, false);
	}

	GfMenuAdapterManager::EndAddAfterUpdate();

	GfMenuItemAdapter::CreateFromList(InItemListLayAcc[TXT_stockasc_info], GfMenuItemAdapterMode_Text_Caption, BoxItemList, NO_INDEX, false);
}

void GfMenuObjBladeEquip::RefreshSlot(ui::ObjAcc InSlotLayAcc)
{
	uint32 BladeId = GfMenuReference::GetBlade(0);
	uint32 OrbSlotCount = GfDataBlade::GetOrbSlotCount(BladeId);

	for (uint32 i = 0; i < GF_BLADE_ORB_MAX; ++i)
	{
		InSlotLayAcc[LAY_slot$(i)].SetDisp(i < OrbSlotCount);
	}

	if (OrbSlotCount > 0)
	{
		InSlotLayAcc[TXT_no_slot].SetDisp(false);

		mm::Recti16 PlaceRect1 = InSlotLayAcc.GetLayoutRect("slot_1");
		mm::Recti16 PlaceRect2 = InSlotLayAcc.GetLayoutRect("slot_2");

		GfMenuObjUtil::PlaceObjectsHorz(InSlotLayAcc, LAY_slot$, OrbSlotCount, mm::Recti16::GetCenter(PlaceRect2), PlaceRect2.X - PlaceRect1.X - 1);
	}
	else
	{
		InSlotLayAcc[TXT_no_slot].SetDisp(true);
	}
}

void GfMenuObjBladeEquip::RefreshItemList(ui::ObjAcc InItemListLayAcc, uint32 InSlotIndex)
{
	uint32 BladeId = GfMenuReference::GetBlade(0);

	for (uint32 i = 0; i < BoxItemObjList->GetSize(); ++i)
	{
		const GfMenuItemInfo& ItemInfo = BoxItemList->GetContents(i, true);
		uint32 EquipBladeId = GfMenuItemUtil::SearchEquipOrb(ItemInfo.Id, ItemInfo.Handle);

		ui::ObjAcc UseTxtAcc = InItemListLayAcc[TXT_list_use$(i)];

		UseTxtAcc.SetDisp(EquipBladeId != 0);

		if (EquipBladeId)
		{
			UseTxtAcc.SetText(GfDataBlade::GetName(EquipBladeId));

			if (EquipBladeId == BladeId)
			{
				UseTxtAcc.SetColor("txt_normal");
			}
			else
			{
				UseTxtAcc.SetColor("txt_disable");
			}
		}

		InItemListLayAcc[LAY_list_use$(i)].SetDisp(ItemInfo.Type == GfItemType_Orb);
		InItemListLayAcc[LAY_list_num$(i)].SetDisp(ItemInfo.Type != GfItemType_Orb);

		GfMenuCanEquipResult Result = GfMenuItemUtil::CanEquipOrb(ItemInfo.Id, ItemInfo.Handle, BladeId, InSlotIndex);

		if (mm::OneOf(Result, GfMenuCanEquipResult_OK, GfMenuCanEquipResult_EquippedByOther))
		{
			InItemListLayAcc[TXT_aslist_name$(i)].LoadDefaultColor();
		}
		else
		{
			InItemListLayAcc[TXT_aslist_name$(i)].SetColor("txt_disable");
		}
	}
}

void GfMenuObjBladeEquip::EquipItem(ui::ObjAcc InItemListLayAcc, uint32 InBladeId, uint32 InSlotIndex, const GfMenuItemInfo& InItemInfo)
{
	GfEquipUtil::EquipOrb(InBladeId, InSlotIndex, InItemInfo.Id, InItemInfo.Handle);

	SlotItemList->GetSelectContents() = InItemInfo;

	RefreshItemList(InItemListLayAcc, InSlotIndex);
}

void GfMenuObjBladeEquip::RemoveItem(ui::ObjAcc InItemListLayAcc, uint32 InBladeId, uint32 InSlotIndex)
{
	GfEquipUtil::EquipOrb(InBladeId, InSlotIndex, 0);

	GfMenuItemInfo& ItemInfo = SlotItemList->GetContents(InSlotIndex);

	ItemInfo.Id = 0;
	ItemInfo.Count = 0;

	RefreshItemList(InItemListLayAcc, InSlotIndex);
}

void GfMenuObjBladeEquip::SortItemList(uint32 InSortId)
{
	GfMenuItemList* OrbItemList = GfMenuItemList::Create(MM_TAG_CALL());
	GfMenuItemList* EmptyOrbItemList = GfMenuItemList::Create(MM_TAG_CALL());

	OrbItemList->Initialize(GfMem_Program, ui::ListInfoParams());
	EmptyOrbItemList->Initialize(GfMem_Program, ui::ListInfoParams());

	for (uint32 i = 0; i < BoxItemList->GetSize(); ++i)
	{
		const GfMenuItemInfo& ItemInfo = BoxItemList->GetContents(i);

		if (ItemInfo.Type == GfItemType_Orb)
		{
			OrbItemList->AddContents(ItemInfo);
		}
	}

	for (uint32 i = 0; i < BoxItemList->GetSize(); ++i)
	{
		const GfMenuItemInfo& ItemInfo = BoxItemList->GetContents(i);

		if (ItemInfo.Type == GfItemType_EmptyOrb)
		{
			EmptyOrbItemList->AddContents(ItemInfo);
		}
	}

	OrbItemList->Sort(InSortId, false);
	EmptyOrbItemList->Sort(InSortId, false);

	for (uint32 i = 0; i < OrbItemList->GetSize(); ++i)
	{
		BoxItemList->GetContents(i) = OrbItemList->GetContents(i);
	}

	for (uint32 i = 0; i < EmptyOrbItemList->GetSize(); ++i)
	{
		BoxItemList->GetContents(i + OrbItemList->GetSize()) = EmptyOrbItemList->GetContents(i);
	}

	OrbItemList->Release();
	EmptyOrbItemList->Release();
}

void GfMenuObjBladeEquip::MainListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc MainLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			MainLayAcc.SetDisp(true);

			SetCommonFadeIn(MainLayAcc, GfMenuCommonFadeType_Left, 1);

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (Event.Param == 1)
			{
				SendEvent(MainLayAcc[LAY_eqpac_slot], GfMenuObjEvent_BladeEquipEnable());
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
			SetCommonFadeOut(MainLayAcc, GfMenuCommonFadeType_Left, 2);

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}

void GfMenuObjBladeEquip::SlotListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc SlotLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			This->UpdateSlotItemList();
			This->SetupSlot(SlotLayAcc);
			This->RefreshSlot(SlotLayAcc);

			GfMenuObjMainMenu::SetSubIndexText(GfMenuMainSubContentsId_EquipOrbs);

			GfMenuCursorControlParams CursorParams;

			CursorParams.CursorParams.Type = ui::ControlCursorSelectType_Center;
			CursorParams.CursorParams.bDockAbsolute = true;
			CursorParams.CursorParams.IdleAnimationName = "loop";
			CursorParams.ParentHandle = SlotLayAcc.GetParentHandle();
			CursorParams.CursorHandle = SlotLayAcc[IMG_slot_cursor];
			CursorParams.ObjNameList = IMG_asc_icon$;

			This->SlotCursor <<= GfMenuObjUtil::CreateCursor(CursorParams);
			This->SlotCursor->Open(0);
			This->SlotCursor->SetDisp(false);

			SetupInputSelect(SlotLayAcc, 0, This->SlotItemList->GetSize());
			SendEvent(This->RootAcc[LAY_stockac_list], GfMenuObjEvent_BladeEquipDisable());

			GfMenuReference::SetBladeVirtualOrbSlot(0);

			break;
		}
		case ui::ObjEvent_InputSelect::EventType:
		{
			const ui::ObjEvent_InputSelect& Event = InEvent.As<ui::ObjEvent_InputSelect>();

			if (This->SlotCursor->InputChange(Event.Index))
			{
				This->SlotItemList->SetIndex(Event.Index);

				if (Event.PrevIndex != NO_INDEX)
				{
					SlotLayAcc[IMG_slot_select$(Event.PrevIndex)].StopAnimation();
					SlotLayAcc[IMG_slot_select$(Event.PrevIndex)].SetDisp(false);
				}

				SlotLayAcc[IMG_slot_select$(Event.Index)].SetDisp(true);
				SlotLayAcc[IMG_slot_select$(Event.Index)].StartAnimation("loop");

				GfMenuReference::SetBladeVirtualOrbSlot(Event.Index);
				GfMenuObjOperationInfo::SetActionEnable(SlotLayAcc, ui::InputActionType_Action1, This->SlotItemList->GetSelectId() != 0);

				This->RefreshItemList(This->RootAcc[LAY_stockac_list], Event.Index);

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
				uint32 BladeId = GfMenuReference::GetBlade(0);
				uint32 SlotIndex = This->SlotItemList->GetIndex(true);

				if (SlotIndex < GfDataBlade::GetOrbSlotCount(BladeId) and not This->BoxItemList->IsEmpty())
				{
					SendEvent(SlotLayAcc, GfMenuObjEvent_BladeEquipDisable());
					SendEvent(This->RootAcc[LAY_stockac_list], GfMenuObjEvent_BladeEquipEnable());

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

				GfMenuReference::SetBladeVirtualOrbSlot(0);
				GfMenuObjMainMenu::DisableCharChange();
				GfMenuObjUtil::PlaySeCancel();
			}
			else if (Event.Action == ui::InputActionType_Action1)
			{
				uint32 BladeId = GfMenuReference::GetBlade(0);
				uint32 SlotIndex = This->SlotItemList->GetIndex(true);

				if (GfDataBlade::GetOrbItemId(BladeId, SlotIndex))
				{
					This->RemoveItem(This->RootAcc[LAY_stockac_list], BladeId, SlotIndex);

					GfMenuObjOperationInfo::SetActionEnable(SlotLayAcc, ui::InputActionType_Action1, false);
					GfMenuObjUtil::PlaySe(GfMenuSeId_EquipAccessory);
				}
			}
			else if (Event.Action == ui::InputActionType_ToggleStatus)
			{
				GfMenuObjCommonStatus::ToggleBlade();
				GfMenuObjOperationInfo::SetActionText(SlotLayAcc, ui::InputActionType_ToggleStatus, GfMenuObjCommonStatus::IsOpenBlade() ? 0 : 1);
			}

			break;
		}
		case GfMenuObjEvent_BladeEquipEnable::EventType:
		{
			GfMenuObjOperationInfo::SetGuideText(GfMenuOperationGuideId_SelectEquipSlot, GfMenuOperationInfoGuideType_MainMenu);
			GfMenuObjOperationInfo::Add(SlotLayAcc);
			GfMenuObjOperationInfo::SetActionText(SlotLayAcc, ui::InputActionType_ToggleStatus, GfMenuObjCommonStatus::IsOpenBlade() ? 0 : 1);

			EnableInput(SlotLayAcc);

			GfMenuReference::SetBladeVirtualOrbItem(0);

			if (GfMenuObjMainMenu::IsOpenCharMenu())
			{
				GfMenuObjMainMenu::OpenCharChange(SlotLayAcc, GfMainMenuCharChangeMode_BladeNoHana, false);
			}

			break;
		}
		case GfMenuObjEvent_BladeEquipDisable::EventType:
		{
			GfMenuObjOperationInfo::Remove(SlotLayAcc);

			DisableInput(SlotLayAcc);

			break;
		}
		case GfMenuObjEvent_CharChange::EventType:
		{
			const GfMenuObjEvent_CharChange& Event = InEvent.As<GfMenuObjEvent_CharChange>();

			GfMenuReference::SetBlade(0, Event.Id);

			uint32 SlotIndex = This->SlotItemList->GetIndex(true);

			SlotLayAcc[IMG_slot_select$(SlotIndex)].StopAnimation();
			SlotLayAcc[IMG_slot_select$(SlotIndex)].SetDisp(false);

			This->UpdateSlotItemList();
			This->RefreshItemList(This->RootAcc[LAY_stockac_list], This->SlotItemList->GetIndex(true));
			This->RefreshSlot(SlotLayAcc);

			ResetInputSelect(SlotLayAcc);
			SetupInputSelect(SlotLayAcc, 0, This->SlotItemList->GetSize());

			GfMenuObjCharSelect::ExecCharPosScale(true);

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}

void GfMenuObjBladeEquip::ItemListListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc ItemListLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			This->UpdateBoxItemList();
			This->SetupItemList(ItemListLayAcc);

			GfMenuObjUtil::CreateScrollbarPlugin(ItemListLayAcc[IMG_scroll_point], This->BoxItemList, IMG_scroll_line, false);

			SendEvent(ItemListLayAcc, GfMenuObjEvent_BladeEquipDisable());

			This->RefreshItemList(ItemListLayAcc, This->SlotItemList->GetIndex(true));
			This->SortIndex = 0;

			uint32 SortId = GfMenuObjSort::GetSortId(GfMenuSortGroupId_BladeEquip, This->SortIndex);

			GfMenuObjSort::SetSortLabelText(This->RootAcc[TXT_item_sort_label], SortId);

			This->SortItemList(SortId);

			break;
		}
		case ui::ObjEvent_InputSelect::EventType:
		{
			const ui::ObjEvent_InputSelect& Event = InEvent.As<ui::ObjEvent_InputSelect>();

			uint32 PrevPageIndex = This->BoxItemList->GetIndex(true);

			This->BoxItemList->SetIndex(Event.Index);

			uint32 PageIndex = This->BoxItemList->GetIndex(true);

			if (PrevPageIndex != NO_INDEX)
			{
				ItemListLayAcc[IMG_listcursor$(PrevPageIndex)].SetDisp(false);
			}

			ItemListLayAcc[IMG_listcursor$(PageIndex)].SetDisp(true);

			This->RefreshItemList(ItemListLayAcc, This->SlotItemList->GetIndex(true));

			const GfMenuItemInfo& ItemInfo = This->BoxItemList->GetSelectContents();

			if (ItemInfo.Type == GfItemType_EmptyOrb)
			{
				GfMenuReference::SetBladeVirtualOrbItem(GfOrbRecipeUtil::GetEquipOrb(ItemInfo.Id));
			}
			else
			{
				GfMenuReference::SetBladeVirtualOrbItem(ItemInfo.Id);
			}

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
				uint32 BladeId = GfMenuReference::GetBlade(0);
				const GfMenuItemInfo& ItemInfo = This->BoxItemList->GetSelectContents();

				if (ItemInfo.Count == 0)
				{
					break;
				}

				if (ItemInfo.Type == GfItemType_EmptyOrb)
				{
					This->CallContextWindowId = 0;
					This->CallContext->Reset();

					GfMenuObjCommonText::OpenError(This->CallContext, GfMenuErrorId_CannotEquipEmptyOrb, false);
					GfMenuObjUtil::PlaySeCancel();
				}
				else
				{
					uint32 SlotIndex = This->SlotItemList->GetIndex(true);
					GfMenuCanEquipResult Result = GfMenuItemUtil::CanEquipOrb(ItemInfo.Id, ItemInfo.Handle, BladeId, SlotIndex);

					if (Result == GfMenuCanEquipResult_OK)
					{
						This->EquipItem(ItemListLayAcc, BladeId, SlotIndex, ItemInfo);

						SendEvent(ItemListLayAcc, GfMenuObjEvent_BladeEquipDisable());
						SendEvent(This->RootAcc[LAY_eqpac_slot], GfMenuObjEvent_BladeEquipEnable());

						GfMenuObjOperationInfo::SetActionEnable(This->RootAcc[LAY_eqpac_slot], ui::InputActionType_Action1, true);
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
			}
			else if (Event.Action == ui::InputActionType_Cancel)
			{
				SendEvent(ItemListLayAcc, GfMenuObjEvent_BladeEquipDisable());
				SendEvent(This->RootAcc[LAY_eqpac_slot], GfMenuObjEvent_BladeEquipEnable());

				GfMenuObjUtil::PlaySeCancel();
			}
			else if (Event.Action == ui::InputActionType_Sort)
			{
				GfMenuObjSort::Open(ItemListLayAcc, This->RootAcc[TXT_item_sort_label], GfMenuSortGroupId_BladeEquip, This->SortIndex);

				DisableInput(ItemListLayAcc);

				GfMenuObjOperationInfo::Remove(ItemListLayAcc);
			}
			else if (Event.Action == ui::InputActionType_ToggleStatus)
			{
				GfMenuObjCommonStatus::ToggleBlade();
				GfMenuObjOperationInfo::SetActionText(ItemListLayAcc, ui::InputActionType_ToggleStatus, GfMenuObjCommonStatus::IsOpenBlade() ? 0 : 1);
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
					uint32 BladeId = GfMenuReference::GetBlade(0);
					uint32 SlotIndex = This->SlotItemList->GetIndex(true);
					uint32 EquipSlotIndex;
					uint32 EquipBladeId = GfMenuItemUtil::SearchEquipOrb(ItemInfo.Id, ItemInfo.Handle, &EquipSlotIndex);

					if (EquipBladeId)
					{
						GfEquipUtil::EquipOrb(EquipBladeId, EquipSlotIndex, 0);

						This->EquipItem(ItemListLayAcc, BladeId, SlotIndex, ItemInfo);

						SendEvent(ItemListLayAcc, GfMenuObjEvent_BladeEquipDisable());
						SendEvent(This->RootAcc[LAY_eqpac_slot], GfMenuObjEvent_BladeEquipEnable());

						GfMenuObjOperationInfo::SetActionEnable(This->RootAcc[LAY_eqpac_slot], ui::InputActionType_Action1, true);
						GfMenuObjUtil::PlaySe(GfMenuSeId_EquipAccessory);
					}
				}
			}

			break;
		}
		case GfMenuObjEvent_BladeEquipEnable::EventType:
		{
			GfMenuObjOperationInfo::SetGuideText(GfMenuOperationGuideId_OrbSelect, GfMenuOperationInfoGuideType_MainMenu);
			GfMenuObjOperationInfo::Add(ItemListLayAcc);
			GfMenuObjOperationInfo::SetActionText(ItemListLayAcc, ui::InputActionType_ToggleStatus, GfMenuObjCommonStatus::IsOpenBlade() ? 0 : 1);

			uint32 PageIndex = This->BoxItemList->GetIndex(true);

			for (uint32 i = 0; i < This->BoxItemObjList->GetSize(); ++i)
			{
				ItemListLayAcc[IMG_listcursor$(i)].SetDisp(i == PageIndex);
			}

			uint32 SlotIndex = This->SlotItemList->GetIndex(true);

			This->RootAcc[IMG_slot_hold$(SlotIndex)].SetDisp(true);
			This->RootAcc[IMG_slot_hold$(SlotIndex)].StartAnimation("loop");

			ResetInputSelect(ItemListLayAcc);
			SetupInputSelect(ItemListLayAcc, This->BoxItemList);
			EnableInput(ItemListLayAcc);

			break;
		}
		case GfMenuObjEvent_BladeEquipDisable::EventType:
		{
			GfMenuObjOperationInfo::Remove(ItemListLayAcc);

			for (uint32 i = 0; i < This->BoxItemObjList->GetSize(); ++i)
			{
				ItemListLayAcc[IMG_listcursor$(i)].SetDisp(false);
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

				uint32 SortId = GfMenuObjSort::GetSortId(GfMenuSortGroupId_BladeEquip, Event.SortIndex);

				This->SortItemList(SortId);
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
