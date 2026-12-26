#include "GfMenuObjBladeWeapon.h"

#include "GfDataObjAcc.h"
#include "GfDataUtil.h"
#include "GfDataWeapon.h"
#include "GfEquipUtil.h"
#include "GfGameUtilShop.h"
#include "GfItemUtil.h"
#include "GfMenuBladeList.h"
#include "GfMenuCharDataAdapter.h"
#include "GfMenuFullscreen.h"
#include "GfMenuItemAdapter.h"
#include "GfMenuItemList.h"
#include "GfMenuObjCharSelect.h"
#include "GfMenuObjCommonStatus.h"
#include "GfMenuObjCommonText.h"
#include "GfMenuObjMainMenu.h"
#include "GfMenuObjOperationInfo.h"
#include "GfMenuObjShop.h"
#include "GfMenuObjSort.h"
#include "GfMenuObjUtil.h"
#include "GfMenuReference.h"
#include "GfMenuReferenceNumber.h"
#include "GfMenuWeaponAdapter.h"
#include "UIO_mnu071_blade_weapon.h"

#include "ui/Manager.h"
#include "ui/ObjPluginSync.h"
#include "ui/SelectObjList.h"

void GfMenuObjBladeWeapon::OpenForShop(uint32 InShopId)
{
	RegisterFSLayerParam(GetFSMenuLayerId(GfFSMenuId_WeaponModification), InShopId);

	ui::Manager::Get().CreateLayer(GfMenuLayerId_BladeWeapon);
}

bool GfMenuObjBladeWeapon::Attach(GfMenuCallContext* InCallContext)
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_BladeWeapon));

	if (MainLayAcc.IsTerm())
	{
		return false;
	}

	StartCallContext(InCallContext, GfMenuCallContextType_BladeWeapon, MainLayAcc);

	return true;
}

GfMenuObjBladeWeapon::GfMenuObjBladeWeapon(ui::ObjHandle InRootHandle)
	: GfMenuObj(InRootHandle)
	, Sequence(this)
{
}

GfMenuObjBladeWeapon::~GfMenuObjBladeWeapon()
{
}

void GfMenuObjBladeWeapon::Initialize()
{
	PopFSLayerParam(LayerId, ShopId);

	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];

	CreateListener<MainListener>(this, MainLayAcc);
	AttachExternalCall(GfMenuCallContextType_BladeWeapon, MainLayAcc);
	CreateListener<ItemSelectListener>(this, RootAcc[LAY_chips]);
	CreateListener<WeaponListener>(this, RootAcc[LAY_weapon]);
	CreateListener<CharChangeListener>(this, RootAcc[LAY_chr_change]);

	ItemObjList <<= ui::SelectObjList::Create(MM_TAG_CALL(), GfMem_Program);
	ItemList <<= GfMenuItemList::Create(MM_TAG_CALL());
	ChipItemIdRef <<= GfMenuReferenceNumber::Create(MM_TAG_CALL());
	ActionCallContext <<= GfMenuCallContext::Create(MM_TAG_CALL());
	BladeList <<= GfMenuBladeList::Create(MM_TAG_CALL());

	DisableInput(RootAcc[LAY_chips]);
	DisableInput(RootAcc[LAY_chr_change]);

	GfMenuObj::Initialize();
}

void GfMenuObjBladeWeapon::Update()
{
	Sequence.Update();
}

void GfMenuObjBladeWeapon::SetupWeapon(ui::ObjAcc InWeaponLayAcc)
{
	if (GfMenuWeaponAdapter* Adapter = GfMenuWeaponAdapter::CreateFromReferenceBlade(InWeaponLayAcc[TXT_wpname_$01], GfMenuWeaponAdapterMode_Text_Name, 0, false))
	{
		Adapter->SetLinkDispObjHandle(InWeaponLayAcc[LAY_bl_weapon_text$01]);
	}

	GfMenuCharDataAdapter::CreateFromReferenceBlade(InWeaponLayAcc[IMG_wpn_img$01], GfMenuCharDataAdapterMode_Img_BladeWeaponImage, 0, true);
	GfMenuCharDataAdapter::CreateFromReferenceBlade(InWeaponLayAcc[IMG_wpn_img_eff$01], GfMenuCharDataAdapterMode_Img_BladeWeaponImage, 0, true);
	GfMenuWeaponAdapter::CreateFromReferenceBlade(InWeaponLayAcc[TXT_wp_text_$01], GfMenuWeaponAdapterMode_Text_Caption, 0, false);

	GfMenuObjUtil::CreateSyncPlugin(InWeaponLayAcc[TXT_wp_text_no_eff$01], InWeaponLayAcc[TXT_wp_text_$01], ui::ObjSyncFlag_DispRev);

	if (GfMenuWeaponAdapter* Adapter = GfMenuWeaponAdapter::CreateFromReferenceChip(InWeaponLayAcc[TXT_wpname_$02], GfMenuWeaponAdapterMode_Text_Name, 0, ChipItemIdRef, false))
	{
		Adapter->SetLinkDispObjHandle(InWeaponLayAcc[LAY_bl_weapon_text$02]);
	}

	if (GfMenuCharDataAdapter* Adapter = GfMenuCharDataAdapter::CreateFromReferenceBlade(InWeaponLayAcc[IMG_wpn_img$02], GfMenuCharDataAdapterMode_Img_BladeWeaponImage, 0, true))
	{
		Adapter->SetVirtual(true);
	}

	GfMenuWeaponAdapter::CreateFromReferenceChip(InWeaponLayAcc[TXT_wp_text_$02], GfMenuWeaponAdapterMode_Text_Caption, 0, ChipItemIdRef, false);

	GfMenuObjUtil::CreateSyncPlugin(InWeaponLayAcc[TXT_wp_text_no_eff$02], InWeaponLayAcc[TXT_wp_text_$02], ui::ObjSyncFlag_DispRev);
}

void GfMenuObjBladeWeapon::SetupItemList(ui::ObjAcc InItemSelectLayAcc)
{
	ItemObjList->PickupObj(InItemSelectLayAcc, LAY_ch_listtag$);

	if (ShopId)
	{
		GfMenuItemListShopParams ItemListParams;

		ItemListParams.PageRowSize = ItemObjList->GetSize();
		ItemListParams.ShopId = ShopId;

		ItemList->SetupFromShop(ItemListParams);
	}
	else
	{
		GfMenuItemListBoxParams itemListParams;

		itemListParams.PageRowSize = ItemObjList->GetSize();
		itemListParams.bPageScroll = true;
		itemListParams.Type = GfItemType_WeaponChip;
		itemListParams.bEmptyStack = true;

		ItemList->SetupFromBox(itemListParams);
	}

	for (uint32 i = 0; i < ItemObjList->GetSize(); ++i)
	{
		ui::ObjAcc ItemLayAcc(ItemObjList->GetObj(i));

		GfMenuItemAdapter::CreateFromList(ItemLayAcc[IMG_itemicon_$(i)], GfMenuItemAdapterMode_Img_IconAll, ItemList, i, false);
		GfMenuItemAdapter::CreateFromList(ItemLayAcc[IMG_ch_reaicon$(i)], GfMenuItemAdapterMode_Img_RareIcon, ItemList, i, false);

		if (GfMenuItemAdapter* Adapter = GfMenuItemAdapter::CreateFromList(ItemLayAcc[TXT_chipname_$(i)], GfMenuItemAdapterMode_Text_Name, ItemList, i, false))
		{
			Adapter->SetLinkDispObjHandle(ItemLayAcc[LAY_ch_listtag_item$(i)]);
		}

		GfMenuItemAdapter::CreateFromList(ItemLayAcc[TXT_shstnum_$(i)], GfMenuItemAdapterMode_Num_Count, ItemList, i, false);
		GfMenuItemAdapter::CreateFromList(ItemLayAcc[TXT_price$(i)], GfMenuItemAdapterMode_Num_Price, ItemList, i, false);
	}
}

void GfMenuObjBladeWeapon::RefreshItemList(ui::ObjAcc InItemSelectLayAcc)
{
	for (uint32 i = 0; i < ItemObjList->GetSize(); ++i)
	{
		const char* ColorName = "txt_normal";

		if (ShopId)
		{
			uint32 ItemId = ItemList->GetId(i, true);
			GfItemPrice ItemPrice = GfItemUtil::GetPrice(ItemId, ShopId);

			if (GfItemUtil::GetBoxItemCount(ItemId) == GfItemUtil::GetBoxItemMax(ItemId) or ItemPrice.Buy > GfDataUtil::GetMoney())
			{
				ColorName = "txt_disable";
			}
		}

		InItemSelectLayAcc[TXT_chipname_$(i)].SetColor(ColorName);
	}
}

void GfMenuObjBladeWeapon::OpenCharChange()
{
	if (ShopId)
	{
		SendEvent(RootAcc[LAY_chr_change], GfMenuObjEvent_Open());
	}
	else if (GfMenuObjMainMenu::IsOpenCharMenu())
	{
		GfMenuObjMainMenu::OpenCharChange(RootAcc[LAY_chips], GfMainMenuCharChangeMode_Blade, false);
	}
}

void GfMenuObjBladeWeapon::CloseCharChange()
{
	if (ShopId)
	{
		SendEvent(RootAcc[LAY_chr_change], GfMenuObjEvent_BladeWeaponDisableCharChange());
	}
	else if (GfMenuObjMainMenu::IsOpenCharMenu())
	{
		GfMenuObjMainMenu::DisableCharChange();
	}
}

void GfMenuObjBladeWeapon::BuyWeaponChip(uint32 InChipItemId)
{
	GfGameUtilShop::Buy(InChipItemId, BuyCount, ShopId);

	GfMenuItemInfo ItemInfo;

	ItemInfo.Id = InChipItemId;
	ItemInfo.Type = GfItemUtil::GetType(InChipItemId);
	ItemInfo.Count = BuyCount;

	ItemList->AddItem(ItemInfo, false);

	GfMenuObjUtil::PlaySe(GfMenuSeId_BuySell);
}

bool GfMenuObjBladeWeapon::SeqStart()
{
	GfMenuObjOperationInfo::SetDisp(false);
	GfMenuObjMainMenu::SetCloseKeyEnable(false);

	return true;
}

bool GfMenuObjBladeWeapon::SeqSrcLeave(uint32& InOutState)
{
	ui::ObjAcc WeaponImgAcc = RootAcc[LAY_wpn_img$01];

	if (InOutState == 0)
	{
		StartControl(WeaponImgAcc, GfMenuControlBuilder()
			.Motion("cmn_fade_motion_zoom_2", "fade_out")
			.StartDefault()
			.EndDefault()
			.EndHide());
		StartControl(RootAcc[LAY_bl_weapon$02], GfMenuControlBuilder()
			.Duration(GetControlMotionDuration("cmn_fade_motion_zoom_2", "fade_out"))
			.FadeOut());
		StartControl(RootAcc[IMG_weapon_arrow], GfMenuControlBuilder()
			.Duration(GetControlMotionDuration("cmn_fade_motion_zoom_2", "fade_out"))
			.FadeOut());

		InOutState++;

		return false;
	}

	if (IsControlBusy(WeaponImgAcc))
	{
		return false;
	}

	Sequence.Wait(15);
	Sequence.Call(&GfMenuObjBladeWeapon::SeqSrcAppear);

	return true;
}

bool GfMenuObjBladeWeapon::SeqSrcAppear(uint32& InOutState)
{
	ui::ObjAcc WeaponImgAcc = RootAcc[LAY_wpn_img$01];

	if (InOutState == 0)
	{
		GfEquipUtil::EquipWeaponChip(GfMenuReference::GetBlade(0), ChipItemIdRef->GetValue());

		GfMenuObjUtil::PlaySe(GfMenuSeId_EquipWeapon);

		uint32 PrevIndex = ItemList->GetIndex();
		GfMenuItemInfo ItemInfo = ItemList->GetSelectContents();

		ItemInfo.Count = 1;

		ItemList->DecItem(ItemInfo, false);

		if (ShopId)
		{
			GfMenuItemListShopParams ItemListParams;

			ItemListParams.StartIndex = PrevIndex;
			ItemListParams.PageRowSize = ItemObjList->GetSize();
			ItemListParams.ShopId = ShopId;

			ItemList->SetupFromShop(ItemListParams);
		}

		ui::ObjAcc ItemSelectLayAcc = RootAcc[LAY_chips];

		for (uint32 i = 0; i < ItemObjList->GetSize(); ++i)
		{
			ItemSelectLayAcc[IMG_ch_listcrsor_$(i)].SetDisp(false);
		}

		ResetInputSelect(ItemSelectLayAcc);
		SetupInputSelect(ItemSelectLayAcc, ItemList);

		ChipItemIdRef->SetValue(0);

		WeaponImgAcc.SetDisp(true);

		StartControl(WeaponImgAcc, GfMenuControlBuilder()
			.Motion("sample", "fadein")
			.StartDefault()
			.EndDefault());

		InOutState++;

		return false;
	}

	if (IsControlBusy(WeaponImgAcc))
	{
		return false;
	}

	Sequence.Call(&GfMenuObjBladeWeapon::SeqSrcEffect);

	return true;
}

bool GfMenuObjBladeWeapon::SeqSrcEffect(uint32& InOutState)
{
	ui::ObjAcc WeaponTagEffImgAcc = RootAcc[IMG_wpn_tag_eff$01];

	if (InOutState == 0)
	{
		WeaponTagEffImgAcc.StartAnimationIndex(1);

		StartControl(RootAcc[IMG_wpn_img_eff$01], GfMenuControlBuilder()
			.Motion("mnu071_wep_flash", "flash")
			.StartDefault()
			.EndDefault());

		InOutState++;

		return false;
	}

	if (WeaponTagEffImgAcc.IsPlayingAnimation())
	{
		return false;
	}

	ui::ObjAcc WeaponLayAcc = RootAcc[LAY_bl_weapon$02];

	WeaponLayAcc.SetDisp(true);

	ChipItemIdRef->SetValue(ItemList->GetSelectId());

	GfMenuReference::SetBladeVirtualWeaponChipItem(ItemList->GetSelectId());

	if (ItemList->IsEmpty())
	{
		WeaponLayAcc[LAY_wpn_img$02].SetDisp(false);
	}

	Sequence.Call(&GfMenuObjBladeWeapon::SeqDstResume);

	return true;
}

bool GfMenuObjBladeWeapon::SeqDstResume(uint32& InOutState)
{
	ui::ObjAcc WeaponLayAcc = RootAcc[LAY_bl_weapon$02];

	if (InOutState == 0)
	{
		StartControl(WeaponLayAcc, GfMenuControlBuilder()
			.Duration(0.25f)
			.FadeIn());
		StartControl(RootAcc[IMG_weapon_arrow], GfMenuControlBuilder()
			.Duration(0.25f)
			.FadeIn());

		InOutState++;

		return false;
	}

	if (IsControlBusy(WeaponLayAcc))
	{
		return false;
	}

	Sequence.Call(&GfMenuObjBladeWeapon::SeqEnd);

	return true;
}

bool GfMenuObjBladeWeapon::SeqEnd()
{
	GfMenuObjOperationInfo::SetDisp(true);
	GfMenuObjMainMenu::SetCloseKeyEnable(true);

	SendEvent(RootAcc[LAY_chips], GfMenuObjEvent_BladeWeaponReturn());

	OpenCharChange();

	return true;
}

bool GfMenuObjBladeWeapon::IsSameWeapon(uint32 InBladeId, uint32 InChipItemId)
{
	GfDataObjAcc BladeDataAcc(GfObjType_Blade, InBladeId);
	uint32 WeaponItemId = BladeDataAcc.GetWeaponItemId();

	return WeaponItemId == GfDataWeapon::GetNewWeapon(WeaponItemId, InChipItemId);
}

void GfMenuObjBladeWeapon::MainListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc MainLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			MainLayAcc.SetDisp(true);

			SetCommonFadeIn(MainLayAcc[LAY_base], GfMenuCommonFadeType_Alpha);
			SendEvent(MainLayAcc[LAY_chips], GfMenuObjEvent_Open());
			SendEvent(MainLayAcc[LAY_weapon], GfMenuObjEvent_Open());

			if (This->ShopId)
			{
				GfMenuBladeListDriverParams BladeListParams;

				BladeListParams.PageRowSize = 5;
				BladeListParams.Type = GfMenuBladeListDriverType_Party;

				This->BladeList->SetupFromDriver(BladeListParams);

				GfMenuReference::SetBlade(0, This->BladeList->GetId(0));

				for (uint32 i = 0; i < 6; ++i)
				{
					MainLayAcc[LAY_menu$(i)].SetDisp(false);
					MainLayAcc[LAY_shop$(i)].SetDisp(true);
				}

				GfMenuObjCommonStatus::OpenBlade(GfMenuCommonStatusAlign_Right);
			}
			else
			{
				for (uint32 i = 0; i < 6; ++i)
				{
					MainLayAcc[LAY_menu$(i)].SetDisp(true);
					MainLayAcc[LAY_shop$(i)].SetDisp(false);
				}
			}

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (Event.Param == 2)
			{
				MainLayAcc.SetDisp(false);
				MainLayAcc.SetTerm();

				if (This->ShopId)
				{
					TermCallContext(MainLayAcc);

					ui::Manager::Get().TerminateLayer(GfMenuLayerId_BladeWeapon, true);
				}
				else
				{
					GfMenuObjCharSelect::ReturnSubMenu();

					ReturnFSLayer(This->RootAcc, GfMenuFullscreen::GetLayerIndex(This->LayerId));
				}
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
			SetCommonFadeOut(MainLayAcc[LAY_base], GfMenuCommonFadeType_Alpha, 2, MainLayAcc);
			SendEvent(MainLayAcc[LAY_chips], GfMenuObjEvent_Close());
			SendEvent(MainLayAcc[LAY_weapon], GfMenuObjEvent_Close());

			if (This->ShopId)
			{
				GfMenuObjShop::DispBlade(false);
				GfMenuObjCommonStatus::CloseBlade();

				SendEvent(MainLayAcc[LAY_chr_change], GfMenuObjEvent_Close());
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

void GfMenuObjBladeWeapon::ItemSelectListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc ItemSelectLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			This->SetupItemList(ItemSelectLayAcc);

			GfMenuObjOperationInfo::SetActionText(ItemSelectLayAcc, ui::InputActionType_ToggleStatus, GfMenuObjCommonStatus::IsOpenBlade() ? 0 : 1);
			GfMenuObjOperationInfo::SetGuideText(GfMenuOperationGuideId_WeaponChipSelect, GfMenuOperationInfoGuideType_MainMenu);
			GfMenuObjMainMenu::SetSubIndexText(GfMenuMainSubContentsId_WeaponModification);

			GfMenuObjUtil::CreateScrollbarPlugin(ItemSelectLayAcc[IMG_ch_list_scroll_bar], This->ItemList, IMG_ch_list_scroll_base, true);

			SetupInputSelect(ItemSelectLayAcc, This->ItemList);

			if (This->ShopId)
			{
				ItemSelectLayAcc[LAY_index_equip].SetDisp(false);
				ItemSelectLayAcc[LAY_index_shop].SetDisp(true);
				ItemSelectLayAcc[LAY_item_sort].SetDisp(false);
			}
			else if (GfMenuObjMainMenu::IsOpenCharMenu())
			{
				ItemSelectLayAcc[LAY_index_equip].SetDisp(true);
				ItemSelectLayAcc[LAY_index_shop].SetDisp(false);
				ItemSelectLayAcc[LAY_item_sort].SetDisp(true);
			}

			This->OpenCharChange();

			if (not This->ShopId)
			{
				SortIndex = 0;

				uint32 SortId = GfMenuObjSort::GetSortId(GfMenuSortGroupId_WeaponModification, SortIndex);

				GfMenuObjSort::SetSortLabelText(ItemSelectLayAcc[TXT_item_sort_label], SortId);

				This->ItemList->Sort(SortId, false);
			}

			This->RefreshItemList(ItemSelectLayAcc);

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (Event.Param == 1)
			{
				EnableInput(ItemSelectLayAcc);

				GfMenuObjOperationInfo::Add(ItemSelectLayAcc);

				if (This->ShopId)
				{
					GfMenuObjOperationInfo::SetActionEnable(ItemSelectLayAcc, ui::InputActionType_Sort, false);
					GfMenuObjShop::DispBlade(true);
				}
				else
				{
					GfMenuObjOperationInfo::SetActionEnable(ItemSelectLayAcc, ui::InputActionType_Sort, true);
				}
			}

			break;
		}
		case ui::ObjEvent_InputSelect::EventType:
		{
			const ui::ObjEvent_InputSelect& Event = InEvent.As<ui::ObjEvent_InputSelect>();

			if (not This->ItemList->IsEmpty())
			{
				uint32 PrevPageIndex = This->ItemList->GetIndex(true);

				This->ItemList->SetIndex(Event.Index);

				uint32 PageIndex = This->ItemList->GetIndex(true);

				if (Event.PrevIndex != NO_INDEX)
				{
					ItemSelectLayAcc[IMG_ch_listcrsor_$(PrevPageIndex)].SetDisp(false);
				}

				ItemSelectLayAcc[IMG_ch_listcrsor_$(PageIndex)].SetDisp(true);

				This->ChipItemIdRef->SetValue(This->ItemList->GetSelectId());

				GfMenuReference::SetBladeVirtualWeaponChipItem(This->ItemList->GetSelectId());

				if (Event.PrevIndex != NO_INDEX and Event.Index != Event.PrevIndex)
				{
					StartControl(This->RootAcc[IMG_wpn_img$02], GfMenuControlBuilder()
						.Motion("mnu071_wep_select", "select")
						.StartDefault()
						.EndDefault());

					GfMenuObjUtil::PlaySeCursor();
				}
			}
			else
			{
				for (uint32 i = 0; i < This->ItemObjList->GetSize(); ++i)
				{
					ItemSelectLayAcc[IMG_ch_listcrsor_$(i)].SetDisp(false);
				}
			}

			break;
		}
		case ui::ObjEvent_InputAction::EventType:
		{
			const ui::ObjEvent_InputAction& Event = InEvent.As<ui::ObjEvent_InputAction>();

			if (Event.Action == ui::InputActionType_Confirm)
			{
				if (This->ItemList->IsEmpty())
				{
					break;
				}

				uint32 ChipItemId = This->ItemList->GetSelectId();
				uint32 BladeId = GfMenuReference::GetBlade(0);

				This->ActionCallContext->Reset();

				if (This->ShopId)
				{
					GfItemPrice ItemPrice = GfItemUtil::GetPrice(ChipItemId, This->ShopId);
					uint32 CountMax = GfItemUtil::GetBoxItemMax(ChipItemId) - GfItemUtil::GetBoxItemCount(ChipItemId);

					if (GfDataUtil::GetMoney() < CountMax * ItemPrice.Buy)
					{
						CountMax = GfDataUtil::GetMoney() / ItemPrice.Buy;
					}

					if (not CountMax)
					{
						GfMenuObjUtil::PlaySeCancel();

						break;
					}

					GfMenuCommonTextBuySellParams BuySellParams;

					BuySellParams.Max = CountMax;
					BuySellParams.Price = ItemPrice.Buy;

					GfMenuObjCommonText::OpenBuySell(This->ActionCallContext, BuySellParams);

					This->Action = GfMenuBladeWeaponAction_Buy;

					DisableInput(ItemSelectLayAcc);
				}
				else
				{
					if (GfMenuObjUtil::IsBladeNoBuildWeapon(BladeId))
					{
						GfMenuObjCommonText::Open(This->ActionCallContext, GfMenuCommonWindowId_CannotModifyWeapon, false);

						This->Action = GfMenuBladeWeaponAction_NoApply;

						GfMenuObjUtil::PlaySeCancel();
					}
					else if (This->IsSameWeapon(BladeId, ChipItemId))
					{
						GfMenuObjCommonText::OpenError(This->ActionCallContext, GfMenuErrorId_WeaponAlreadyInUse, false);

						This->Action = GfMenuBladeWeaponAction_SameWeapon;

						GfMenuObjUtil::PlaySeCancel();
					}
					else
					{
						GfMenuObjCommonText::Open(This->ActionCallContext, GfMenuCommonWindowId_ModifyWeapon, false);

						This->Action = GfMenuBladeWeaponAction_Apply;

						DisableInput(ItemSelectLayAcc);
					}
				}

				if (This->ActionCallContext->IsActive())
				{
					This->CloseCharChange();
				}

				SetCallContextEventHandler(This->ActionCallContext, ItemSelectLayAcc);
			}
			else if (Event.Action == ui::InputActionType_Cancel)
			{
				GfMenuObjOperationInfo::Remove(ItemSelectLayAcc);

				SendEvent(This->RootAcc[LAY_main], GfMenuObjEvent_Close());
				DisableInput(ItemSelectLayAcc);

				GfMenuReference::SetBladeVirtualWeaponChipItem(0);
				GfMenuObjMainMenu::DisableCharChange();

				GfMenuObjUtil::PlaySeCancel();
			}
			else if (Event.Action == ui::InputActionType_Sort)
			{
				GfMenuObjSort::Open(ItemSelectLayAcc, ItemSelectLayAcc[TXT_item_sort_label], GfMenuSortGroupId_WeaponModification, SortIndex);

				DisableInput(ItemSelectLayAcc);

				GfMenuObjOperationInfo::Remove(ItemSelectLayAcc);
			}
			else if (Event.Action == ui::InputActionType_ToggleStatus)
			{
				GfMenuObjCommonStatus::ToggleBlade();
				GfMenuObjOperationInfo::SetActionText(ItemSelectLayAcc, ui::InputActionType_ToggleStatus, GfMenuObjCommonStatus::IsOpenBlade() ? 0 : 1);
			}

			break;
		}
		case GfMenuObjEvent_Open::EventType:
		{
			SetCommonFadeIn(ItemSelectLayAcc, GfMenuCommonFadeType_Left, 1);

			break;
		}
		case GfMenuObjEvent_Close::EventType:
		{
			SetCommonFadeOut(ItemSelectLayAcc, GfMenuCommonFadeType_Left, 2);

			break;
		}
		case GfMenuObjEvent_CallContextResult::EventType:
		{
			const GfMenuObjEvent_CallContextResult& Event = InEvent.As<GfMenuObjEvent_CallContextResult>();

			if (Event.Id != This->ActionCallContext->GetId())
			{
				break;
			}

			if (Event.Result.Value1 == 0)
			{
				uint32 BladeId = GfMenuReference::GetBlade(0);
				uint32 ChipItemId = This->ChipItemIdRef->GetValue();

				switch (This->Action)
				{
					case GfMenuBladeWeaponAction_Apply:
					{
						DisableInput(ItemSelectLayAcc);

						This->Sequence.Call(&GfMenuObjBladeWeapon::SeqStart);
						This->Sequence.Call(&GfMenuObjBladeWeapon::SeqSrcLeave);

						break;
					}
					case GfMenuBladeWeaponAction_Buy:
					{
						This->BuyCount = Event.Result.Value2;

						if (This->BuyCount)
						{
							if (GfMenuObjUtil::IsBladeNoBuildWeapon(BladeId))
							{
								This->ActionCallContext->Reset();

								GfMenuObjCommonText::Open(This->ActionCallContext, GfMenuCommonWindowId_CannotModifyWeaponBuyChips, false);

								This->Action = GfMenuBladeWeaponAction_BuyNoApply;

								SetCallContextEventHandler(This->ActionCallContext, ItemSelectLayAcc);
								DisableInput(ItemSelectLayAcc);
							}
							else
							{
								This->BuyWeaponChip(ChipItemId);

								SendEvent(ItemSelectLayAcc, GfMenuObjEvent_BladeWeaponBuyApply());
							}
						}

						break;
					}
					case GfMenuBladeWeaponAction_BuyApply:
					{
						if (This->IsSameWeapon(BladeId, ChipItemId))
						{
							This->ActionCallContext->Reset();

							GfMenuObjCommonText::OpenError(This->ActionCallContext, GfMenuErrorId_WeaponAlreadyInUse, false);

							This->Action = GfMenuBladeWeaponAction_SameWeapon;

							SetCallContextEventHandler(This->ActionCallContext, ItemSelectLayAcc);
						}
						else
						{
							DisableInput(ItemSelectLayAcc);

							This->Sequence.Call(&GfMenuObjBladeWeapon::SeqStart);
							This->Sequence.Call(&GfMenuObjBladeWeapon::SeqSrcLeave);
						}

						break;
					}
					case GfMenuBladeWeaponAction_BuyNoApply:
					{
						This->BuyWeaponChip(ChipItemId);
						This->OpenCharChange();

						EnableInput(ItemSelectLayAcc);

						break;
					}
					default:
					{
						This->OpenCharChange();

						EnableInput(ItemSelectLayAcc);

						break;
					}
				}
			}
			else
			{
				This->OpenCharChange();

				EnableInput(ItemSelectLayAcc);
			}

			This->RefreshItemList(ItemSelectLayAcc);

			break;
		}
		case GfMenuObjEvent_BladeWeaponReturn::EventType:
		{
			EnableInput(ItemSelectLayAcc);

			break;
		}
		case GfMenuObjEvent_BladeWeaponBuyApply::EventType:
		{
			if (GfMenuObjUtil::IsBladeNoBuildWeapon(GfMenuReference::GetBlade(0)))
			{
				EnableInput(ItemSelectLayAcc);
			}
			else
			{
				GfMenuObjCommonText::Open(This->ActionCallContext, GfMenuCommonWindowId_ApplyBoughtWeaponChip, false);

				This->Action = GfMenuBladeWeaponAction_BuyApply;

				SetCallContextEventHandler(This->ActionCallContext, ItemSelectLayAcc);
			}

			break;
		}
		case GfMenuObjEvent_CharChange::EventType:
		{
			const GfMenuObjEvent_CharChange& Event = InEvent.As<GfMenuObjEvent_CharChange>();

			GfMenuReference::SetBlade(0, Event.Id);
			GfMenuObjCharSelect::ExecCharPosScale(true);

			break;
		}
		case GfMenuObjEvent_Sort::EventType:
		{
			const GfMenuObjEvent_Sort& Event = InEvent.As<GfMenuObjEvent_Sort>();

			EnableInput(ItemSelectLayAcc);

			GfMenuObjOperationInfo::Add(ItemSelectLayAcc);

			if (SortIndex != Event.SortIndex)
			{
				SortIndex = Event.SortIndex;

				uint32 SortId = GfMenuObjSort::GetSortId(GfMenuSortGroupId_WeaponModification, SortIndex);

				This->ItemList->Sort(SortId, false);

				ResetInputSelect(ItemSelectLayAcc);
				SetupInputSelect(ItemSelectLayAcc, This->ItemList);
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

void GfMenuObjBladeWeapon::WeaponListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc WeaponLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			This->SetupWeapon(WeaponLayAcc);

			if (This->ItemList->IsEmpty())
			{
				WeaponLayAcc[LAY_wpn_img$02].SetDisp(false);
			}

			break;
		}
		case GfMenuObjEvent_Open::EventType:
		{
			SetCommonFadeIn(WeaponLayAcc[LAY_bl_weapon$01], GfMenuCommonFadeType_Right);
			SetCommonFadeIn(WeaponLayAcc[LAY_bl_weapon$02], GfMenuCommonFadeType_Left);

			break;
		}
		case GfMenuObjEvent_Close::EventType:
		{
			SetCommonFadeOut(WeaponLayAcc[LAY_bl_weapon$01], GfMenuCommonFadeType_Right);
			SetCommonFadeOut(WeaponLayAcc[LAY_bl_weapon$02], GfMenuCommonFadeType_Left);

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}

void GfMenuObjBladeWeapon::CharChangeListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc CharChangeLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			GfMenuObjMainMenu::CharChangeInitBlade(This->RootAcc, This->BladeList);

			CharChangeLayAcc.SetDisp(false);

			DisableInput(CharChangeLayAcc);

			bOpen = false;
			OpenMode = (GfMainMenuCharChangeMode)-1;

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (Event.Param == 1)
			{
				if (mm::OneOf(OpenMode, GfMainMenuCharChangeMode_Blade, GfMainMenuCharChangeMode_BladeNoHana))
				{
					ResetInputSelect(CharChangeLayAcc);
					SetupInputSelect(CharChangeLayAcc, This->BladeList);
				}

				EnableInput(CharChangeLayAcc);
			}
			else if (Event.Param == 2)
			{
				CharChangeLayAcc.SetDisp(false);
			}

			break;
		}
		case ui::ObjEvent_InputSelect::EventType:
		{
			const ui::ObjEvent_InputSelect& Event = InEvent.As<ui::ObjEvent_InputSelect>();
			GfMainMenuCharChangeParams CharChangeParams;

			CharChangeParams.Mode = OpenMode;
			CharChangeParams.InputListenerObjHandle = This->RootAcc[LAY_chips];
			CharChangeParams.BladeList = This->BladeList;

			GfMenuObjMainMenu::CharChangeInputSub(CharChangeLayAcc, CharChangeParams, Event.Index);

			if (Event.PrevIndex != NO_INDEX and Event.Index != Event.PrevIndex)
			{
				GfMenuObjUtil::PlaySeTab();
			}

			break;
		}
		case GfMenuObjEvent_Open::EventType:
		{
			GfMainMenuCharChangeParams CharChangeParams;

			CharChangeParams.Mode = GfMainMenuCharChangeMode_Blade;
			CharChangeParams.PrevMode = OpenMode;
			CharChangeParams.PrevCount = OpenCount;
			CharChangeParams.bPrevOpen = bOpen;
			CharChangeParams.InputListenerObjHandle = CharChangeLayAcc;
			CharChangeParams.BladeList = This->BladeList;

			uint32 CharCount;

			if (GfMenuObjMainMenu::CharChangeOpenSub(CharChangeLayAcc, CharChangeParams, CharCount))
			{
				bOpen = true;
				OpenMode = GfMainMenuCharChangeMode_Blade;
				OpenCount = CharCount;
			}

			break;
		}
		case GfMenuObjEvent_Close::EventType:
		{
			GfMainMenuCharChangeParams CharChangeParams;

			CharChangeParams.Mode = OpenMode;

			GfMenuObjMainMenu::CharChangeCloseSub(CharChangeLayAcc, CharChangeParams);

			bOpen = false;

			break;
		}
		case GfMenuObjEvent_BladeWeaponDisableCharChange::EventType:
		{
			DisableInput(CharChangeLayAcc);

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}
