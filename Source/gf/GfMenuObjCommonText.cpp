#include "GfMenuObjCommonText.h"

#include "GfBdat_FLD_ConditionList.h"
#include "GfBdat_FLD_ConditionPT.h"
#include "GfBdat_MNU_CmnWindow.h"
#include "GfBdat_MNU_Msg_ErrorInfo.h"
#include "GfBdat_MNU_MsgSelect.h"
#include "GfBdat_MNU_MsgSelectTitle.h"
#include "GfBdat_MSG_menu_cmnwindow.h"
#include "GfBdat_MSG_menu_error_info_ms.h"
#include "GfBdat_MSG_menu_ms.h"
#include "GfDataBlade.h"
#include "GfDataDriver.h"
#include "GfDataItem.h"
#include "GfDataMercenaries.h"
#include "GfGameCondition.h"
#include "GfGameManager.h"
#include "GfGameMercenaries.h"
#include "GfMenuAdapterManager.h"
#include "GfMenuBladeList.h"
#include "GfMenuCharDataAdapter.h"
#include "GfMenuDriverList.h"
#include "GfMenuIdList.h"
#include "GfMenuItemAdapter.h"
#include "GfMenuItemList.h"
#include "GfMenuMercenariesAdapter.h"
#include "GfMenuMissionAdapter.h"
#include "GfMenuObjNamedDialog.h"
#include "GfMenuObjUtil.h"
#include "GfMenuReference.h"
#include "GfMenuReferenceAdapter.h"
#include "GfMenuReferenceNumber.h"
#include "GfMenuZoneAdapter.h"
#include "UIO_mnu087_dialog.h"

#include "ui/InputManager.h"
#include "ui/ObjAcc.h"
#include "ui/ObjPluginFit.h"
#include "ui/ObjPluginSync.h"
#include "ui/SelectObjList.h"
#include "ui/Str.h"
#include "ui/Util.h"

void GfMenuObjCommonText::Open(GfMenuCallContext* InCallContext, const GfMenuCommonTextWindowParams& InParams)
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_CommonText));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	StartCallContext(InCallContext, GfMenuCallContextType_CommonText, MainLayAcc);

	GfMenuObjEvent_CommonTextOpen Event;

	Event.WindowType = InParams.WindowType;

	if (InParams.Title)
	{
		Event.Params.Dialog.TitleStrHandle = RegisterString(InParams.Title);
	}
	else
	{
		Event.Params.Dialog.TitleStrHandle = GfMenuStrHandle();
	}

	if (InParams.Text)
	{
		Event.Params.Dialog.TextStrHandle = RegisterString(InParams.Text);
	}
	else
	{
		Event.Params.Dialog.TextStrHandle = GfMenuStrHandle();
	}

	if (InParams.OkText)
	{
		Event.Params.Dialog.OkStrHandle = RegisterString(InParams.OkText);
	}
	else
	{
		Event.Params.Dialog.OkStrHandle = GfMenuStrHandle();
	}

	if (InParams.CancelText)
	{
		Event.Params.Dialog.CancelStrHandle = RegisterString(InParams.CancelText);
	}
	else
	{
		Event.Params.Dialog.CancelStrHandle = GfMenuStrHandle();
	}

	if (InParams.DialogType == GfMenuCommonTextDialogType_Ok)
	{
		Event.Params.Dialog.InitialSelect = 1;
	}
	else
	{
		Event.Params.Dialog.InitialSelect = InParams.InitialIndex;
	}

	Event.Params.Dialog.Type = InParams.DialogType;
	Event.Params.Dialog.bBottom = InParams.bBottom;

	SendEvent(MainLayAcc, Event);
}

void GfMenuObjCommonText::Open(GfMenuCallContext* InCallContext, uint32 InCommonWindowId, bool bInBottom)
{
	GfMenuCommonTextWindowParams Params;

	Params.WindowType = GfMenuCommonTextWindowType_Dialog;

	if (uint16 TitleTextId = MNU_CmnWindow_title(InCommonWindowId))
	{
		Params.Title = ui::Str(menu_cmnwindow, TitleTextId);
	}

	if (uint16 TextId = MNU_CmnWindow_text(InCommonWindowId))
	{
		Params.Text = ui::Str(menu_cmnwindow, TextId);
	}

	if (uint16 OkTextId = MNU_CmnWindow_select_ok_txt(InCommonWindowId))
	{
		Params.OkText = ui::Str(menu_cmnwindow, OkTextId);
	}

	if (uint16 CancelTextId = MNU_CmnWindow_select_cancel_txt(InCommonWindowId))
	{
		Params.CancelText = ui::Str(menu_cmnwindow, CancelTextId);
	}

	Params.DialogType = GfMenuCommonTextDialogType(MNU_CmnWindow_type(InCommonWindowId));
	Params.InitialIndex = MNU_CmnWindow_select(InCommonWindowId);
	Params.bBottom = bInBottom;

	Open(InCallContext, Params);
}

void GfMenuObjCommonText::OpenError(GfMenuCallContext* InCallContext, uint32 InErrorId, bool bInBottom)
{
	GfMenuCommonTextWindowParams Params;

	Params.WindowType = GfMenuCommonTextWindowType_Error;

	if (uint16 TextId = MNU_Msg_ErrorInfo_name(InErrorId))
	{
		Params.Text = ui::Str(menu_error_info_ms, TextId);
	}

	Params.bBottom = bInBottom;

	Open(InCallContext, Params);
}

void GfMenuObjCommonText::OpenSubMenu(GfMenuCallContext* InCallContext, GfMenuIdList* InList, const GfMenuCommonTextSelectParams& InParams)
{
	if (not InCallContext)
	{
		return;
	}

	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_CommonText));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SubMenuIdList->Clear();

	for (uint32 i = 0; i < InList->GetSize(); ++i)
	{
		SubMenuIdList->AddContents(InList->GetContents(i));
	}

	SubMenuIdList->SetIndex(InParams.InitialIndex);

	GfMenuObjEvent_CommonTextOpen Event;

	Event.WindowType = GfMenuCommonTextWindowType_Select;
	Event.Params.Select.Type = GfMenuCommonTextSelectType_SubMenu;
	Event.Params.Select.TitleId = InParams.TitleId;
	Event.Params.Select.bCanCancel = InParams.bCanCancel;
	Event.Params.Select.HeightOffset = InParams.HeightOffset;

	SendEvent(MainLayAcc, Event);
	StartCallContext(InCallContext, GfMenuCallContextType_CommonText, MainLayAcc);
}

void GfMenuObjCommonText::OpenSelectItem(GfMenuCallContext* InCallContext, GfMenuItemList* InList, GfMenuCommonTextSelectType InType)
{
	if (not InCallContext)
	{
		return;
	}

	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_CommonText));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	ItemList->Clear();

	for (uint32 i = 0; i < InList->GetSize(); ++i)
	{
		ItemList->AddContents(InList->GetContents(i));
	}

	ItemList->SetIndex(0);

	GfMenuObjEvent_CommonTextOpen Event;

	Event.WindowType = GfMenuCommonTextWindowType_Select;
	Event.Params.Select.Type = InType;
	Event.Params.Select.TitleId = GfMenuSelectTitleMsgId_SubMenu;
	Event.Params.Select.bCanCancel = true;
	Event.Params.Select.HeightOffset = 0;

	SendEvent(MainLayAcc, Event);
	StartCallContext(InCallContext, GfMenuCallContextType_CommonText, MainLayAcc);
}

void GfMenuObjCommonText::OpenKizunaTalk(GfMenuCallContext* InCallContext, const GfMenuCommonTextKizunaTalkParams& InParams)
{
	if (not InCallContext)
	{
		return;
	}

	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_CommonText));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	GfMenuObjEvent_CommonTextOpen Event;

	Event.WindowType = GfMenuCommonTextWindowType_Affinity;
	Event.Params.KizunaTalk.TitleStrHandle = RegisterString(ui::Str(InParams.TitleTextSheet, InParams.TitleTextId));
	Event.Params.KizunaTalk.ConditionId = InParams.ConditionId;

	SendEvent(MainLayAcc, Event);
	StartCallContext(InCallContext, GfMenuCallContextType_CommonText, MainLayAcc);
}

void GfMenuObjCommonText::OpenWithNamed(GfMenuCallContext* InCallContext, uint32 InCommonWindowId, uint32 InArrangeId)
{
	Open(InCallContext, InCommonWindowId, false);

	if (GfGameManager::IsEnableNamedRecord())
	{
		GfMenuObjNamedDialog::Open(InArrangeId);

		bOpenNamedDialog = true;
	}
}

void GfMenuObjCommonText::OpenMissionStop(GfMenuCallContext* InCallContext, uint32 InCommonWindowId, uint32 InBladeId)
{
	if (not InCallContext)
	{
		return;
	}

	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_CommonText));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	uint16 TextId = MNU_CmnWindow_text(InCommonWindowId);

	if (not TextId)
	{
		InCallContext->Abort();

		return;
	}

	GfMenuObjEvent_CommonTextOpen Event;

	Event.WindowType = GfMenuCommonTextWindowType_Mercenary;
	Event.Params.Mercenary.BladeId = InBladeId;
	Event.Params.Mercenary.TextStrHandle = RegisterString(ui::Str(menu_cmnwindow, TextId));
	Event.Params.Mercenary.Type = (GfMenuCommonTextDialogType)MNU_CmnWindow_type(InCommonWindowId);
	Event.Params.Mercenary.InitialSelect = MNU_CmnWindow_select(InCommonWindowId);

	SendEvent(MainLayAcc, Event);
	StartCallContext(InCallContext, GfMenuCallContextType_CommonText, MainLayAcc);
}

void GfMenuObjCommonText::OpenItem(GfMenuCallContext* InCallContext, uint32 InCommonWindowId, uint32 InItemId)
{
	GfMenuCommonTextWindowParams Params;

	Params.WindowType = GfMenuCommonTextWindowType_Dialog;
	Params.Title = ui::Str(menu_cmnwindow, MNU_CmnWindow_title(InCommonWindowId));
	Params.Text = GfDataItem::GetName(InItemId);
	Params.DialogType = (GfMenuCommonTextDialogType)MNU_CmnWindow_type(InCommonWindowId);
	Params.InitialIndex = MNU_CmnWindow_select(InCommonWindowId);

	Open(InCallContext, Params);
}

void GfMenuObjCommonText::OpenGetItem(GfMenuCallContext* InCallContext, GfMenuItemList* InItemList)
{
	if (not InCallContext)
	{
		return;
	}

	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_CommonText));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	ItemList->Clear();

	for (uint32 i = 0; i < InItemList->GetSize(); ++i)
	{
		ItemList->AddContents(InItemList->GetContents(i));
	}

	GfMenuObjEvent_CommonTextOpen Event;

	Event.WindowType = GfMenuCommonTextWindowType_GetItem;

	SendEvent(MainLayAcc, Event, mm::Math::Rcp(ml::FRAME_RATE));
	StartCallContext(InCallContext, GfMenuCallContextType_CommonText, MainLayAcc);
}

void GfMenuObjCommonText::OpenDriverChange(GfMenuCallContext* InCallContext, uint32 InPrevDriverId, GfMenuDriverList* InDriverList)
{
	if (not InCallContext)
	{
		return;
	}

	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_CommonText));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	GfMenuReference::SetDriver(4, InPrevDriverId);

	DriverChangeList->Clear();

	for (uint32 i = 0; i < InDriverList->GetSize(); ++i)
	{
		DriverChangeList->AddContents(InDriverList->GetContents(i));
	}

	GfMenuObjEvent_CommonTextOpen Event;

	Event.WindowType = GfMenuCommonTextWindowType_DriverChange;

	SendEvent(MainLayAcc, Event);
	StartCallContext(InCallContext, GfMenuCallContextType_CommonText, MainLayAcc);
}

void GfMenuObjCommonText::OpenOwnerChange(GfMenuCallContext* InCallContext, uint32 InPrevDriverId, uint32 InNewDriverId)
{
	if (not InCallContext)
	{
		return;
	}

	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_CommonText));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	GfMenuReference::SetDriver(4, InPrevDriverId);
	GfMenuReference::SetDriver(5, InNewDriverId);

	GfMenuObjEvent_CommonTextOpen Event;

	Event.WindowType = GfMenuCommonTextWindowType_OwnerChange;

	SendEvent(MainLayAcc, Event);
	StartCallContext(InCallContext, GfMenuCallContextType_CommonText, MainLayAcc);
}

void GfMenuObjCommonText::OpenBuySell(GfMenuCallContext* InCallContext, const GfMenuCommonTextBuySellParams& InParams)
{
	if (not InCallContext)
	{
		return;
	}

	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_CommonText));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	GfMenuObjEvent_CommonTextOpen Event;

	Event.WindowType = GfMenuCommonTextWindowType_BuySell;
	Event.Params.BuySell.Min = InParams.Min;
	Event.Params.BuySell.Max = InParams.Max;
	Event.Params.BuySell.Price = InParams.Price;
	Event.Params.BuySell.bSell = InParams.bSell;

	SendEvent(MainLayAcc, Event);
	StartCallContext(InCallContext, GfMenuCallContextType_CommonText, MainLayAcc);
}

void GfMenuObjCommonText::Close()
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_CommonText));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc, GfMenuObjEvent_Close());
}

void GfMenuObjCommonText::SetupDialog(ui::ObjAcc InObjAcc)
{
#ifdef SWITCH2_EDITION
	GfMenuObjUtil::CreateFitPlugin(InObjAcc[IMG_dialog_win$01], InObjAcc[LAY_dialog_text], ui::ObjFitFlag_Additive | ui::ObjFitFlag_KeepWidth | ui::ObjFitFlag_LargeHeight, mm::Vec2i16(0, 4));
	GfMenuObjUtil::CreateFitPlugin(InObjAcc[IMG_dialog_win$02], InObjAcc[LAY_dialog_text], ui::ObjFitFlag_Additive | ui::ObjFitFlag_KeepWidth | ui::ObjFitFlag_LargeHeight, mm::Vec2i16(0, 4));
#else
	GfMenuObjUtil::CreateFitPlugin(InObjAcc[IMG_dialog_win$01], InObjAcc[LAY_dialog_text], ui::ObjFitFlag_Additive | ui::ObjFitFlag_KeepWidth);
	GfMenuObjUtil::CreateFitPlugin(InObjAcc[IMG_dialog_win$02], InObjAcc[LAY_dialog_text], ui::ObjFitFlag_Additive | ui::ObjFitFlag_KeepWidth);
#endif

	ui::ObjAcc CursorLayAcc = InObjAcc[LAY_dialog_cursor];

	GfMenuObjUtil::CreateSyncPlugin(CursorLayAcc.SearchSibling(LAY_dialog_cursor_base), CursorLayAcc, ui::ObjSyncFlag_AllCenter);
}

GfMenuObjCommonText::GfMenuObjCommonText(ui::ObjHandle InRootHandle)
	: GfMenuObj(InRootHandle)
{
	ItemList = GfMenuItemList::Create(MM_TAG_CALL());
	SubMenuIdList = GfMenuIdList::Create(MM_TAG_CALL());
	DriverChangeList = GfMenuDriverList::Create(MM_TAG_CALL());

	MercenaryMissionIdRef <<= GfMenuReferenceNumber::Create(MM_TAG_CALL());
	MercenaryZoneIdRef <<= GfMenuReferenceNumber::Create(MM_TAG_CALL());
	KizunaTalkBladeList <<= GfMenuBladeList::Create(MM_TAG_CALL());
	KizunaTalkDriverList <<= GfMenuDriverList::Create(MM_TAG_CALL());
	BuySellCountRef <<= GfMenuReferenceNumber::Create(MM_TAG_CALL());
	BuySellTotalPriceRef <<= GfMenuReferenceNumber::Create(MM_TAG_CALL());
}

GfMenuObjCommonText::~GfMenuObjCommonText()
{
	mm::Release(SubMenuIdList);
	mm::Release(ItemList);
	mm::Release(DriverChangeList);
}

void GfMenuObjCommonText::Initialize()
{
	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];

	CreateListener<MainListener>(this, MainLayAcc);
	AttachExternalCall(GfMenuCallContextType_CommonText, MainLayAcc);
	CreateListener<DialogListener>(this, RootAcc[LAY_dialog]);
	CreateListener<ErrorListener>(this, RootAcc[LAY_error]);
	CreateListener<MercenaryListener>(this, RootAcc[LAY_dialog_mer]);
	CreateListener<KizunaTalkListener>(this, RootAcc[LAY_dialog_kizuna]);

	GfMenuAdapterManager::BeginCategory(GfMenuAdapterCategory_Dialog);

	ui::ObjAcc GetItemLayAcc = RootAcc[LAY_get_item];
	uint32 GetItemCount = GetItemLayAcc.CountChildren(LAY_get_item$);

	for (uint32 i = 0; i < GetItemCount; ++i)
	{
		if (GfMenuItemAdapter* Adapter = GfMenuItemAdapter::CreateFromList(GetItemLayAcc[TXT_get_item_name$(i)], GfMenuItemAdapterMode_Text_Name, ItemList, i, false))
		{
			Adapter->SetLinkDispObjHandle(GetItemLayAcc[LAY_get_item$(i)]);
		}

		GfMenuItemAdapter::CreateFromList(GetItemLayAcc[TXT_get_item_num$(i)], GfMenuItemAdapterMode_Num_Count, ItemList, i, false);

		if (GfMenuItemAdapter* Adapter = GfMenuItemAdapter::CreateFromList(GetItemLayAcc[IMG_get_item_icon$(i)], GfMenuItemAdapterMode_Img_IconAll, ItemList, i, false))
		{
			Adapter->SetDispAlphaMode(true);
		}
	}

	ui::ListInfoParams ItemListParams;

	ItemListParams.PageRowSize = GetItemCount;

	ItemList->Initialize(GfMem_Program, ItemListParams);

	CreateListener<GetItemListener>(this, GetItemLayAcc);

	ui::ObjAcc SelectLayAcc = RootAcc[LAY_select];
	uint32 SelectCount = SelectLayAcc.CountChildren(LAY_sel_item$);

	ui::ListInfoParams SelectIdListParams;

	SelectIdListParams.PageRowSize = SelectCount;

	SubMenuIdList->Initialize(GfMem_Program, SelectIdListParams);

	for (uint32 i = 0; i < SelectCount; ++i)
	{
		GfMenuItemAdapter::CreateFromList(SelectLayAcc[TXT_sel_item_name$(i)], GfMenuItemAdapterMode_Text_Name, ItemList, i, false);
		GfMenuItemAdapter::CreateFromList(SelectLayAcc[TXT_sel_item_num$(i)], GfMenuItemAdapterMode_Num_Count, ItemList, i, false);
	}

	ui::ObjAcc ItemBackgroundImgAcc = SelectLayAcc[IMG_select_item_bg];
	ui::ObjAcc ItemLineDownImgAcc = SelectLayAcc[IMG_select_item_line_down];

	GfMenuObjUtil::CreateFitPlugin(ItemBackgroundImgAcc, SelectLayAcc[LAY_sel_item], ui::ObjFitFlag_KeepWidth, mm::Vec2i16(0, 28));

	ItemBackgroundImgAcc.SetIgnoreSize(true);

	GfMenuObjUtil::CreateDockPlugin(ItemLineDownImgAcc, SelectLayAcc[IMG_select_item_bg], ui::ObjDockMode_Bottom, ui::ObjDockOffsetMode_Center, mm::Vec2i16(0, -23));

	ItemLineDownImgAcc.SetIgnoreSize(true);

	CreateListener<SelectListener>(this, SelectLayAcc);

	ui::ObjAcc DriverChangeLayAcc = RootAcc[LAY_dr_change];

	DriverChangeObjList <<= ui::SelectObjList::Create(MM_TAG_CALL(), GfMem_Program);
	DriverChangeObjList->PickupObj(DriverChangeLayAcc, LAY_dr_change$);

	ui::ControlCursorSelectParams CursorParams;

	CursorParams.Type = ui::ControlCursorSelectType_Center;
	CursorParams.bDockAbsolute = true;

	DriverChangeCursor <<= ui::ControlCursorSelect::Create(MM_TAG_CALL(), DriverChangeLayAcc[IMG_dr_change_cursor], CursorParams, DriverChangeObjList);

	ui::ListInfoParams DriverChangeListParams;

	DriverChangeListParams.PageRowSize = DriverChangeObjList->GetSize();

	DriverChangeList->Initialize(GfMem_Program, DriverChangeListParams);

	for (uint32 i = 0; i < DriverChangeObjList->GetSize(); ++i)
	{
		if (GfMenuCharDataAdapter* Adapter = GfMenuCharDataAdapter::CreateFromDriverList(DriverChangeLayAcc[IMG_dr_change_face$(i)], GfMenuCharDataAdapterMode_Img_FaceIcon, DriverChangeList, i, false))
		{
			Adapter->SetLinkDispObjHandle(DriverChangeLayAcc[LAY_dr_change$(i)]);
		}
	}

	CreateListener<DriverChangeListener>(this, DriverChangeLayAcc);

	ui::ObjAcc OwnerChangeLayAcc = RootAcc[LAY_owner_change];

	GfMenuCharDataAdapter::CreateFromReferenceDriver(OwnerChangeLayAcc[IMG_owner_ch_before_face], GfMenuCharDataAdapterMode_Img_FaceIcon, 4, false);
	GfMenuCharDataAdapter::CreateFromReferenceDriver(OwnerChangeLayAcc[IMG_owner_ch_after_face], GfMenuCharDataAdapterMode_Img_FaceIcon, 5, false);

	CreateListener<OwnerChangeListener>(this, OwnerChangeLayAcc);

	GfMenuAdapterManager::EndCategory();

	CreateListener<NumSelectListener>(this, RootAcc[LAY_num_select]);

	GfMenuObj::Initialize();
}

static constexpr ui::Name WindowLayoutNames[] =
{
	LAY_dialog,
	LAY_error,
	LAY_dialog_mer,
	LAY_dialog_kizuna,
	LAY_get_item,
	LAY_select,
	LAY_dr_change,
	LAY_owner_change,
	LAY_num_select,
};

void GfMenuObjCommonText::MainListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc MainLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			This->WindowType = GfMenuCommonTextWindowType_INVALID;

			break;
		}
		case GfMenuObjEvent_CommonTextOpen::EventType:
		{
			const GfMenuObjEvent_CommonTextOpen& Event = InEvent.As<GfMenuObjEvent_CommonTextOpen>();

			GfMenuAdapterManager::SetActiveCategory(GfMenuAdapterCategory_Dialog, true);

			This->WindowType = Event.WindowType;

			if (This->WindowType != GfMenuCommonTextWindowType_INVALID)
			{
				if (ui::ObjAcc DialogLayAcc = MainLayAcc[WindowLayoutNames[Event.WindowType]])
				{
					SendEvent(DialogLayAcc, InEvent, Event.WindowType == GfMenuCommonTextWindowType_Select ? mm::Math::Rcp(ml::FRAME_RATE / 2) : 0.0f);

					DialogLayAcc.SetSuspend(false);

					This->PrevPriorityMin = ui::InputManager::Get().SetPriorityMin(ui::Util::GetGroupPriority(ui::GroupType_Dialog));

					GfMenuObjUtil::PlaySe(GfMenuSeId_Dialog);
				}
			}
			else
			{
				TermCallContext(MainLayAcc);
			}

			break;
		}
		case GfMenuObjEvent_Close::EventType:
		{
			if (This->WindowType != GfMenuCommonTextWindowType_INVALID)
			{
				if (ui::ObjAcc DialogLayAcc = MainLayAcc[WindowLayoutNames[This->WindowType]])
				{
					SendEvent(DialogLayAcc, InEvent);

					ui::InputManager::Get().SetPriorityMin(This->PrevPriorityMin);

					TermCallContext(MainLayAcc);

					This->WindowType = GfMenuCommonTextWindowType_INVALID;

					GfMenuAdapterManager::SetActiveCategory(GfMenuAdapterCategory_Dialog, false);

					if (bOpenNamedDialog)
					{
						GfMenuObjNamedDialog::Close();

						bOpenNamedDialog = false;
					}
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

static constexpr ui::Name OkCursorObjNames[] =
{
	LAY_dialog_ok_only_text,
};

static constexpr ui::Name OkCancelCursorObjNames[] =
{
	LAY_dialog_ok_text,
	LAY_dialog_cancel_text,
};

static constexpr ui::Name OkCancelLongCursorObjNames[] =
{
	LAY_dialog_ok_text_long$01,
	LAY_dialog_ok_text_long$02,
	LAY_dialog_cancel_text_long,
};

void GfMenuObjCommonText::DialogListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc DialogLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			Type = GfMenuCommonTextDialogType_Ok;
			bOpen = false;

			SetupDialog(DialogLayAcc);

			GfMenuCursorControlParams CursorParams;

			CursorParams.CursorParams.Type = ui::ControlCursorSelectType_Center;
			CursorParams.CursorParams.bDockAbsolute = false;
			CursorParams.ParentHandle = DialogLayAcc.GetParentHandle();
			CursorParams.CursorHandle = DialogLayAcc[LAY_dialog_cursor];
			CursorParams.ObjNames = OkCancelCursorObjNames;
			CursorParams.ObjNameCount = mm::CountOf(OkCancelCursorObjNames);

			This->DialogCursor <<= GfMenuObjUtil::CreateCursor(CursorParams);

			DialogLayAcc.SetDisp(false);

			DisableInput(DialogLayAcc);

			DialogLayAcc.SetSuspend(true);

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (Event.Param == 1)
			{
				EnableInput(DialogLayAcc);
			}
			else if (Event.Param == 2)
			{
				if (not bOpen)
				{
					DialogLayAcc.SetSuspend(true);
				}
			}

			break;
		}
		case ui::ObjEvent_InputSelect::EventType:
		{
			const ui::ObjEvent_InputSelect& Event = InEvent.As<ui::ObjEvent_InputSelect>();

			This->DialogCursor->InputChange(Event.Index);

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
				ui::ObjAcc MainLayAcc = This->RootAcc[LAY_main];

				if (Type == GfMenuCommonTextDialogType_OkCancelLong)
				{
					AddResultCallContext(MainLayAcc, Event.SelectIndex == 2, 0);

					if (Event.SelectIndex != 2)
					{
						AddResultCallContext(MainLayAcc, Event.SelectIndex == 1, 1);
					}
				}
				else
				{
					AddResultCallContext(MainLayAcc, Event.SelectIndex != 0);
				}

				Close();
			}
			else if (Event.Action == ui::InputActionType_Cancel)
			{
				if (Type != GfMenuCommonTextDialogType_Ok)
				{
					AddResultCallContext(This->RootAcc[LAY_main], 1);

					This->DialogCursor->Open(1);

					Close();
				}
			}

			GfMenuObjUtil::PlaySeAction(Event.Action);

			break;
		}
		case GfMenuObjEvent_CommonTextOpen::EventType:
		{
			const GfMenuObjEvent_CommonTextOpen& Event = InEvent.As<GfMenuObjEvent_CommonTextOpen>();

			GfMenuStrHandle TitleStrHandle = Event.Params.Dialog.TitleStrHandle;
			GfMenuStrHandle TextStrHandle = Event.Params.Dialog.TextStrHandle;
			GfMenuStrHandle OkStrHandle = Event.Params.Dialog.OkStrHandle;
			GfMenuStrHandle CancelStrHandle = Event.Params.Dialog.CancelStrHandle;
			bool bBottom = Event.Params.Dialog.bBottom;

			Type = Event.Params.Dialog.Type;

			DialogLayAcc[LAY_dialog_ok_only].SetDisp(Type == GfMenuCommonTextDialogType_Ok);
			DialogLayAcc[LAY_dialog_select].SetDisp(Type == GfMenuCommonTextDialogType_OkCancel);
			DialogLayAcc[LAY_dialog_select_long].SetDisp(Type == GfMenuCommonTextDialogType_OkCancelLong);
			DialogLayAcc[IMG_dialog_cursor_r].SetDisp(Type != GfMenuCommonTextDialogType_OkCancelLong);
			DialogLayAcc[IMG_dialog_cursor_r_long].SetDisp(Type == GfMenuCommonTextDialogType_OkCancelLong);
			DialogLayAcc[LAY_dialog_cursor].UpdateLayoutSize();

			const ui::Name* SelectObjNames = nullptr;
			uint32 SelectCount = 0;
			uint32 SelectIndex = Event.Params.Dialog.InitialSelect;

			if (Type == GfMenuCommonTextDialogType_Ok)
			{
				SelectObjNames = OkCursorObjNames;
				SelectCount = mm::CountOf(OkCursorObjNames);
				SelectIndex = 2;
			}
			else if (Type == GfMenuCommonTextDialogType_OkCancel)
			{
				SelectObjNames = OkCancelCursorObjNames;
				SelectCount = mm::CountOf(OkCancelCursorObjNames);
			}
			else if (Type == GfMenuCommonTextDialogType_OkCancelLong)
			{
				SelectObjNames = OkCancelLongCursorObjNames;
				SelectCount = mm::CountOf(OkCancelLongCursorObjNames);
			}

			GfMenuObjUtil::ChangeCursorTarget(This->DialogCursor, This->RootAcc, SelectObjNames, SelectCount);

			This->DialogCursor->Open(SelectIndex);

			if (Type == GfMenuCommonTextDialogType_Ok)
			{
				DialogLayAcc[LAY_dialog_title].SetDisp(TitleStrHandle != GfMenuStrHandle());
				SetText(DialogLayAcc[TXT_dialog_title], TitleStrHandle);
				SetText(DialogLayAcc[TXT_dialog_text], TextStrHandle);
				SetText(DialogLayAcc[TXT_dialog_ok_only], OkStrHandle);
			}
			else if (Type == GfMenuCommonTextDialogType_OkCancel)
			{
				DialogLayAcc[LAY_dialog_title].SetDisp(TitleStrHandle != GfMenuStrHandle());
				SetText(DialogLayAcc[TXT_dialog_title], TitleStrHandle);
				SetText(DialogLayAcc[TXT_dialog_text], TextStrHandle);
				SetText(DialogLayAcc[TXT_dialog_ok], OkStrHandle);
				SetText(DialogLayAcc[TXT_dialog_select_cancel], CancelStrHandle);
			}
			else if (Type == GfMenuCommonTextDialogType_OkCancelLong)
			{
				DialogLayAcc[LAY_dialog_title].SetDisp(false);
				SetText(DialogLayAcc[TXT_dialog_ok_long$02], TitleStrHandle);
				SetText(DialogLayAcc[TXT_dialog_text], TextStrHandle);
				SetText(DialogLayAcc[TXT_dialog_ok_long$01], OkStrHandle);
				SetText(DialogLayAcc[TXT_dialog_select_cancel_long], CancelStrHandle);
			}

			DialogLayAcc[IMG_dialog_win$01].SetDisp(true);
			DialogLayAcc[IMG_dialog_win$02].SetDisp(false);

			ResetInputSelect(DialogLayAcc);
			SetupInputSelect(DialogLayAcc, SelectIndex, SelectCount);
			DisableInput(DialogLayAcc);

			DialogLayAcc.SetDisp(false);

			mm::Recti16 Rect;

			DialogLayAcc.GetLayoutRect(bBottom ? "dialog_bottom" : "dialog_top", Rect);
			DialogLayAcc.SetPositionCenter(mm::Recti16::GetCenter(Rect));

			ui::ObjAcc TitleTxtAcc = DialogLayAcc[TXT_dialog_title];

			mm::Vec2i16 TitlePos = TitleTxtAcc.GetPositionCenter();

			TitlePos.X = Rect.Size.X / 2;
			TitleTxtAcc.SetPositionCenter(TitlePos);

			SendEvent(DialogLayAcc, GfMenuObjEvent_CommonTextOpenDialog(bBottom), mm::Math::Rcp(30.0f));

			bOpen = true;

			break;
		}
		case GfMenuObjEvent_Close::EventType:
		{
			SetCommonFadeOut(DialogLayAcc, GfMenuCommonFadeType_Alpha, 2);
			DisableInput(DialogLayAcc);

			bOpen = false;

			break;
		}
		case GfMenuObjEvent_CommonTextOpenDialog::EventType:
		{
			const GfMenuObjEvent_CommonTextOpenDialog& Event = InEvent.As<GfMenuObjEvent_CommonTextOpenDialog>();

			SetCommonFadeIn(DialogLayAcc, GfMenuCommonFadeType_Alpha, 1);

			DialogLayAcc.SetDisp(true);

			mm::Recti16 Rect;

			DialogLayAcc.GetLayoutRect(Event.bBottom ? "dialog_bottom" : "dialog_top", Rect);
			DialogLayAcc.SetPositionCenter(mm::Recti16::GetCenter(Rect));

			ui::ObjAcc TitleTxtAcc = DialogLayAcc[TXT_dialog_title];

			mm::Vec2i16 TitlePos = TitleTxtAcc.GetPositionCenter();

			TitlePos.X = Rect.Size.X / 2;
			TitleTxtAcc.SetPositionCenter(TitlePos);

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}

void GfMenuObjCommonText::ErrorListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc ErrorLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			ErrorLayAcc.SetSuspend(true);

			bOpen = false;

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (Event.Param == 2)
			{
				if (not bOpen)
				{
					ErrorLayAcc.SetSuspend(true);
				}
			}

			break;
		}
		case ui::ObjEvent_InputAction::EventType:
		{
			AddResultCallContext(This->RootAcc[LAY_main], 0, 0);
			Close();

			break;
		}
		case GfMenuObjEvent_CommonTextOpen::EventType:
		{
			const GfMenuObjEvent_CommonTextOpen& Event = InEvent.As<GfMenuObjEvent_CommonTextOpen>();

			GfMenuStrHandle TextStrHandle = Event.Params.Dialog.TextStrHandle;
			bool bBottom = Event.Params.Dialog.bBottom;

			SetText(ErrorLayAcc[TXT_error], TextStrHandle);
			SetCommonFadeIn(ErrorLayAcc, GfMenuCommonFadeType_Alpha, 1);
			EnableInput(ErrorLayAcc);

			mm::Recti16 Rect;

			ErrorLayAcc.GetLayoutRect(bBottom ? "error_dialog_bottom" : "error_dialog_top", Rect);
			ErrorLayAcc.SetPositionCenter(mm::Recti16::GetCenter(Rect));

			bOpen = true;

			break;
		}
		case GfMenuObjEvent_Close::EventType:
		{
			SetCommonFadeOut(ErrorLayAcc, GfMenuCommonFadeType_Alpha, 2);
			DisableInput(ErrorLayAcc);

			bOpen = false;

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}

void GfMenuObjCommonText::MercenaryListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc MercenaryLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			GfMenuAdapterManager::BeginCategory(GfMenuAdapterCategory_Dialog);

			GfMenuZoneAdapter::CreateFromReference(MercenaryLayAcc[IMG_dialog_mer_info_flag], GfMenuZoneAdapterMode_Img_Icon, This->MercenaryZoneIdRef, false);
			GfMenuCharDataAdapter::CreateFromReferenceBlade(MercenaryLayAcc[IMG_dialog_mer_info_bl_face], GfMenuCharDataAdapterMode_Img_FaceIcon, 4, false);
			GfMenuMercenariesAdapter::CreateFromReferenceBlade(MercenaryLayAcc[TXT_dialog_mer_info_unit_name], GfMenuMercenariesAdapterMode_Text_TeamName, 4, false);
			GfMenuMissionAdapter::CreateFromReference(MercenaryLayAcc[TXT_dialog_mer_info_mis_name], GfMenuMissionAdapterMode_Text_Name, This->MercenaryMissionIdRef, false);
			GfMenuMissionAdapter::CreateFromReference(MercenaryLayAcc[TXT_dialog_mer_info_time], GfMenuMissionAdapterMode_Time_Remaining, This->MercenaryMissionIdRef, true);

			GfMenuObjUtil::CreateSyncPlugin(MercenaryLayAcc[TXT_dialog_mer_info_time_inf], MercenaryLayAcc[TXT_dialog_mer_info_time], ui::ObjSyncFlag_DispRev);

			GfMenuAdapterManager::EndCategory();

#ifdef SWITCH2_EDITION
			GfMenuObjUtil::CreateFitPlugin(MercenaryLayAcc[IMG_dialog_mer_win], MercenaryLayAcc[LAY_dialog_mer_main], ui::ObjFitFlag_Additive | ui::ObjFitFlag_KeepWidth | ui::ObjFitFlag_LargeHeight, mm::Vec2i16(0, 40));
#else
			GfMenuObjUtil::CreateFitPlugin(MercenaryLayAcc[IMG_dialog_mer_win], MercenaryLayAcc[LAY_dialog_mer_main], ui::ObjFitFlag_Additive | ui::ObjFitFlag_KeepWidth);
#endif

			This->MercenaryObjList <<= ui::SelectObjList::Create(MM_TAG_CALL(), GfMem_Program);

			ui::ControlCursorSelectParams CursorParams;

			CursorParams.Type = ui::ControlCursorSelectType_Center;

			This->MercenaryCursor <<= ui::ControlCursorSelect::Create(MM_TAG_CALL(), MercenaryLayAcc[LAY_dialog_mer_cursor], CursorParams, This->MercenaryObjList);

			GfMenuObjUtil::CreateSyncPlugin(MercenaryLayAcc[LAY_dialog_mer_cursor_base], MercenaryLayAcc[LAY_dialog_mer_cursor], ui::ObjSyncFlag_PositionCenter);

			MercenaryLayAcc.SetDisp(false);
			MercenaryLayAcc.SetSuspend(true);

			bOpen = false;

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (Event.Param == 1)
			{
				EnableInput(MercenaryLayAcc);
			}
			else if (Event.Param == 2)
			{
				if (not bOpen)
				{
					GfGameMercenaries::StopMissionTime(false);

					MercenaryLayAcc.SetSuspend(true);
				}
			}

			break;
		}
		case ui::ObjEvent_InputSelect::EventType:
		{
			const ui::ObjEvent_InputSelect& Event = InEvent.As<ui::ObjEvent_InputSelect>();

			if (Event.Index != NO_INDEX)
			{
				This->MercenaryObjList->SetIndex(Event.Index);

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
				AddResultCallContext(This->RootAcc[LAY_main], Event.SelectIndex != 0);
				Close();
			}
			else if (Event.Action == ui::InputActionType_Cancel)
			{
				AddResultCallContext(This->RootAcc[LAY_main], 1);
				Close();
			}

			GfMenuObjUtil::PlaySeAction(Event.Action);

			break;
		}
		case GfMenuObjEvent_CommonTextOpen::EventType:
		{
			const GfMenuObjEvent_CommonTextOpen& Event = InEvent.As<GfMenuObjEvent_CommonTextOpen>();

			SetText(MercenaryLayAcc[TXT_dialog_mer_main_text], Event.Params.Mercenary.TextStrHandle);

			GfGameMercenaries::StopMissionTime(true);

			uint32 TeamId = 0;
			uint32 TeamLeader = 0;
			uint32 MissionId = 0;
			uint32 ZoneId = 0;

			if (Event.Params.Mercenary.BladeId)
			{
				TeamId = GfDataMercenaries::GetTeamIdByBlade(Event.Params.Mercenary.BladeId);
				TeamLeader = GfDataMercenaries::GetTeamLeader(TeamId);
				MissionId = GfDataMercenaries::GetTeamMission(TeamId);
				ZoneId = GfDataMercenaries::GetMissionZoneId(MissionId);
			}

			if (TeamId and MissionId and ZoneId)
			{
				This->MercenaryMissionIdRef->SetValue(MissionId);
				This->MercenaryZoneIdRef->SetValue(ZoneId);

				GfMenuReference::SetBlade(4, TeamLeader);

				bool bReward = GfDataMercenaries::IsTeamStateReward(TeamId);

				This->MercenaryObjList->Clear();

				if (Event.Params.Mercenary.Type != GfMenuCommonTextDialogType_Ok)
				{
					MercenaryLayAcc[LAY_dialog_mer_ok_only].SetDisp(false);
					MercenaryLayAcc[LAY_dialog_mer_select].SetDisp(true);

					This->MercenaryObjList->AddContents(MercenaryLayAcc[TXT_dialog_mer_ok]);
					This->MercenaryObjList->AddContents(MercenaryLayAcc[TXT_dialog_mer_cancel]);
					This->MercenaryObjList->SetIndex(Event.Params.Mercenary.InitialSelect);
				}
				else
				{
					MercenaryLayAcc[LAY_dialog_mer_ok_only].SetDisp(true);
					MercenaryLayAcc[LAY_dialog_mer_select].SetDisp(false);

					This->MercenaryObjList->AddContents(MercenaryLayAcc[TXT_dialog_mer_ok_only]);
					This->MercenaryObjList->SetIndex(0);
				}

				ui::ObjAcc UnitNameTxtAcc = MercenaryLayAcc[TXT_dialog_mer_info_unit_name];
				ui::ObjAcc MissionNameTxtAcc = MercenaryLayAcc[TXT_dialog_mer_info_mis_name];
				ui::ObjAcc TimeTxtAcc = MercenaryLayAcc[TXT_dialog_mer_info_time];

				if (bReward)
				{
					UnitNameTxtAcc.SetColor("txt_disable");
					UnitNameTxtAcc.SetAlpha(0.5f);

					MissionNameTxtAcc.SetColor("txt_disable");
					MissionNameTxtAcc.SetAlpha(0.5f);

					TimeTxtAcc.SetColor("txt_disable");

					MercenaryLayAcc[IMG_dialog_mer_info_base].SetColorAdd("black");
					MercenaryLayAcc[TXT_dialog_mer_info_time_inf].SetAlpha(0.0f);
				}
				else
				{
					UnitNameTxtAcc.LoadDefaultColor();
					UnitNameTxtAcc.SetAlpha(1.0f);

					MissionNameTxtAcc.LoadDefaultColor();
					MissionNameTxtAcc.SetAlpha(1.0f);

					TimeTxtAcc.LoadDefaultColor();

					MercenaryLayAcc[IMG_dialog_mer_info_base].LoadDefaultColor();
					MercenaryLayAcc[TXT_dialog_mer_info_time_inf].SetAlpha(1.0f);
				}

				MercenaryLayAcc[TXT_dialog_mer_come_back].SetDisp(bReward);

				This->MercenaryCursor->SetDisp(true);

				ResetInputSelect(MercenaryLayAcc);
				SetupInputSelect(MercenaryLayAcc, This->MercenaryObjList);
			}
			else
			{
				TermCallContext(This->RootAcc[LAY_main]);
			}

			SendEvent(MercenaryLayAcc, GfMenuObjEvent_CommonTextOpenDialog(false), ml::FrameToTime(1.0f));

			bOpen = true;

			break;
		}
		case GfMenuObjEvent_CommonTextOpenDialog::EventType:
		{
			mm::Recti16 Rect;

			MercenaryLayAcc.GetLayoutRect("dialog_top", Rect);
			MercenaryLayAcc.SetPositionCenter(mm::Recti16::GetCenter(Rect));

			SetCommonFadeIn(MercenaryLayAcc, GfMenuCommonFadeType_Alpha, 1);

			break;
		}
		case GfMenuObjEvent_Close::EventType:
		{
			SetCommonFadeOut(MercenaryLayAcc, GfMenuCommonFadeType_Alpha, 2);

			This->MercenaryCursor->SetDisp(false);

			DisableInput(MercenaryLayAcc);

			bOpen = false;

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}

void GfMenuObjCommonText::KizunaTalkListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc KizunaTalkLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			GfMenuAdapterManager::BeginCategory(GfMenuAdapterCategory_Dialog);

			uint32 BladeCount = KizunaTalkLayAcc.CountChildren(LAY_dialog_kizuna_bl$);
			ui::ListInfoParams BladeListParams;

			BladeListParams.PageRowSize = BladeCount;

			This->KizunaTalkBladeList->Initialize(GfMem_Program, BladeListParams);

			for (uint32 i = 0; i < BladeCount; ++i)
			{
				GfMenuCharDataAdapter::CreateFromBladeList(KizunaTalkLayAcc[IMG_dialog_kizuna_bl_face$(i)], GfMenuCharDataAdapterMode_Img_FaceIcon, This->KizunaTalkBladeList, i, false);
			}

			uint32 DriverCount = KizunaTalkLayAcc.CountChildren(LAY_dialog_kizuna_dr$);
			ui::ListInfoParams DriverListParams;

			DriverListParams.PageRowSize = DriverCount;

			This->KizunaTalkDriverList->Initialize(GfMem_Program, DriverListParams);

			for (uint32 i = 0; i < DriverCount; ++i)
			{
				GfMenuCharDataAdapter::CreateFromDriverList(KizunaTalkLayAcc[IMG_dialog_kizuna_dr_face$(i)], GfMenuCharDataAdapterMode_Img_FaceIcon, This->KizunaTalkDriverList, i, false);
			}

			GfMenuAdapterManager::EndCategory();

			This->KizunaTalkObjList <<= ui::SelectObjList::Create(MM_TAG_CALL(), GfMem_Program);

			GfMenuObjUtil::CreateFitPlugin(KizunaTalkLayAcc[IMG_dialog_kizuna_win], KizunaTalkLayAcc[LAY_dialog_kizuna_main], ui::ObjFitFlag_Additive | ui::ObjFitFlag_KeepWidth);

			KizunaTalkLayAcc.SetSuspend(true);

			bOpen = false;

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (Event.Param == 1)
			{
				EnableInput(KizunaTalkLayAcc);
			}
			else if (Event.Param == 2)
			{
				if (not bOpen)
				{
					KizunaTalkLayAcc.SetSuspend(true);
				}
			}

			break;
		}
		case ui::ObjEvent_InputAction::EventType:
		{
			const ui::ObjEvent_InputAction& Event = InEvent.As<ui::ObjEvent_InputAction>();

			AddResultCallContext(This->RootAcc[LAY_main], 0);
			DisableInput(KizunaTalkLayAcc);
			Close();

			GfMenuObjUtil::PlaySeAction(Event.Action);

			break;
		}
		case GfMenuObjEvent_CommonTextOpen::EventType:
		{
			const GfMenuObjEvent_CommonTextOpen& Event = InEvent.As<GfMenuObjEvent_CommonTextOpen>();

			SetText(KizunaTalkLayAcc[TXT_dialog_kizuna_title], Event.Params.KizunaTalk.TitleStrHandle);

			This->KizunaTalkDriverList->Clear();
			This->KizunaTalkBladeList->Clear();
			This->KizunaTalkObjList->Clear();

			uint32 ConditionId = Event.Params.KizunaTalk.ConditionId;

			for (uint32 i = 0; i < FLD_ConditionList_ConditionType_COUNT; ++i)
			{
				if (FLD_ConditionList_ConditionType(ConditionId, i) != GfCondType_Party)
				{
					continue;
				}

				uint32 PartyConditionId = FLD_ConditionList_Condition(ConditionId, i);

				if (not PartyConditionId)
				{
					continue;
				}

				uint32 Category = FLD_ConditionPT_Category(PartyConditionId);

				if (Category == 0)
				{
					for (uint32 j = 0; j < FLD_ConditionPT_PCID_COUNT; ++j)
					{
						if (uint32 CharId = FLD_ConditionPT_PCID(PartyConditionId, j))
						{
							if (GfDataDriver::IsValidId(CharId))
							{
								GfMenuDriverInfo DriverInfo;

								DriverInfo.Id = CharId;

								This->KizunaTalkDriverList->AddContents(DriverInfo);

								ui::ObjAcc CharLayAcc = KizunaTalkLayAcc[LAY_dialog_kizuna_dr$(This->KizunaTalkDriverList->GetSize() - 1)];

								This->KizunaTalkObjList->AddContents(CharLayAcc);

								CharLayAcc.SetDisp(true);
							}
							else if (GfDataBlade::IsValidId(CharId))
							{
								GfMenuBladeInfo BladeInfo;

								BladeInfo.Id = CharId;

								This->KizunaTalkBladeList->AddContents(BladeInfo);

								ui::ObjAcc CharLayAcc = KizunaTalkLayAcc[LAY_dialog_kizuna_bl$(This->KizunaTalkBladeList->GetSize() - 1)];

								This->KizunaTalkObjList->AddContents(CharLayAcc);

								CharLayAcc.SetDisp(true);
							}
						}
					}
				}
				else if (Category == 6)
				{
					if (uint32 BladeId = FLD_ConditionPT_PCID(PartyConditionId, 0))
					{
						if (uint32 DriverId = GfDataBlade::GetCreatorDriverId(BladeId))
						{
							GfMenuDriverInfo DriverInfo;

							DriverInfo.Id = DriverId;

							This->KizunaTalkDriverList->AddContents(DriverInfo);

							ui::ObjAcc CharLayAcc = KizunaTalkLayAcc[LAY_dialog_kizuna_dr$(This->KizunaTalkDriverList->GetSize() - 1)];

							This->KizunaTalkObjList->AddContents(CharLayAcc);

							CharLayAcc.SetDisp(true);
						}
					}
				}
			}

			for (uint32 i = This->KizunaTalkDriverList->GetSize(); i < This->KizunaTalkDriverList->GetPageRowSize(); ++i)
			{
				KizunaTalkLayAcc[LAY_dialog_kizuna_dr$(i)].SetDisp(false);
			}

			for (uint32 i = This->KizunaTalkBladeList->GetSize(); i < This->KizunaTalkBladeList->GetPageRowSize(); ++i)
			{
				KizunaTalkLayAcc[LAY_dialog_kizuna_bl$(i)].SetDisp(false);
			}

			mm::Recti16 PlaceRect1 = KizunaTalkLayAcc.GetLayoutRect("kizuna_blade");
			mm::Recti16 PlaceRect2 = KizunaTalkLayAcc.GetLayoutRect("kizuna_blade_next");

			GfMenuObjUtil::PlaceObjectsHorz(This->KizunaTalkObjList, mm::Recti16::GetCenter(PlaceRect1), PlaceRect2.Pos.X - PlaceRect1.Pos.X);

			KizunaTalkLayAcc[LAY_dialog_kizuna_cursor].SetPositionCenter(KizunaTalkLayAcc[LAY_dialog_kizuna_ok_only].GetPositionCenter());

			SetCommonFadeIn(KizunaTalkLayAcc, GfMenuCommonFadeType_Alpha, 1);

			bOpen = true;

			break;
		}
		case GfMenuObjEvent_Close::EventType:
		{
			SetCommonFadeOut(KizunaTalkLayAcc, GfMenuCommonFadeType_Alpha, 2);

			bOpen = false;

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}

void GfMenuObjCommonText::GetItemListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc GetItemLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			GetItemLayAcc.SetDisp(false);
			GetItemLayAcc.SetSuspend(true);

			DisableInput(GetItemLayAcc);

			bOpen = false;

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (Event.Param == 1)
			{
				EnableInput(GetItemLayAcc);
			}
			else if (Event.Param == 2)
			{
				GetItemLayAcc.SetDisp(false);
				GetItemLayAcc.SetAlpha(1.0f);

				if (not bOpen)
				{
					GetItemLayAcc.SetSuspend(true);
				}
			}

			break;
		}
		case ui::ObjEvent_InputAction::EventType:
		{
			const ui::ObjEvent_InputAction& Event = InEvent.As<ui::ObjEvent_InputAction>();

			if (Event.Action == ui::InputActionType_Confirm)
			{
				Close();
			}
			else if (Event.Action == ui::InputActionType_Cancel)
			{
				Close();
			}

			GfMenuObjUtil::PlaySeAction(Event.Action);

			break;
		}
		case GfMenuObjEvent_CommonTextOpen::EventType:
		{
			StartControl(GetItemLayAcc, GfMenuControlBuilder()
				.Duration(0.25f)
				.FadeIn()
				.Delay(mm::Math::Rcp(ml::FRAME_RATE))
				.EventParam(1));

			GetItemLayAcc.SetAlpha(0.0f);

			GfMenuObjUtil::DockPos(GetItemLayAcc[IMG_get_item_cursor_l], GetItemLayAcc[LAY_get_item_ok_only], ui::DockMode_Left, true);
			GfMenuObjUtil::AddPos(GetItemLayAcc[IMG_get_item_cursor_l], -10, 0);
			GfMenuObjUtil::DockPos(GetItemLayAcc[IMG_get_item_cursor_r], GetItemLayAcc[LAY_get_item_ok_only], ui::DockMode_Right, true);
			GfMenuObjUtil::AddPos(GetItemLayAcc[IMG_get_item_cursor_r], 10, 0);

			mm::Recti16 PlaceRect1 = GetItemLayAcc.GetLayoutRect("item_3");
			mm::Recti16 PlaceRect2 = GetItemLayAcc.GetLayoutRect("item_4");

			GfMenuObjUtil::PlaceObjectsVert(GetItemLayAcc, LAY_get_item$, ItemList->GetSize(), mm::Recti16::GetCenter(PlaceRect1), PlaceRect2.Pos.Y - PlaceRect1.Pos.Y);

			bOpen = true;

			break;
		}
		case GfMenuObjEvent_Close::EventType:
		{
			DisableInput(GetItemLayAcc);
			StartControl(GetItemLayAcc, GfMenuControlBuilder()
				.Duration(0.25f)
				.FadeOut()
				.EventParam(2));

			bOpen = false;

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}

void GfMenuObjCommonText::SelectListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc SelectLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			DisableInput(SelectLayAcc);

			SelectLayAcc.SetDisp(false);
			SelectLayAcc.SetSuspend(true);

			bSubMenu = true;
			bOpen = false;
			BaseWindowHeight = SelectLayAcc[LAY_select_win].GetPosition().Y;

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (Event.Param == 1)
			{
				ResetInputSelect(SelectLayAcc);

				if (bSubMenu)
				{
					SetupInputSelect(SelectLayAcc, SubMenuIdList);
				}
				else
				{
					SetupInputSelect(SelectLayAcc, ItemList);
				}

				EnableInput(SelectLayAcc);

				SelectLayAcc[LAY_select_cursor].SetDisp(true);
			}
			else if (Event.Param == 2)
			{
				if (not bOpen)
				{
					SelectLayAcc.SetSuspend(true);
				}
			}

			break;
		}
		case ui::ObjEvent_InputSelect::EventType:
		{
			const ui::ObjEvent_InputSelect& Event = InEvent.As<ui::ObjEvent_InputSelect>();

			if (Event.Index == NO_INDEX)
			{
				SelectLayAcc[LAY_select_cursor].SetDisp(false);
			}
			else
			{
				if (Event.PrevIndex != NO_INDEX)
				{
					ui::ObjAcc PrevItemNameTxtAcc = SelectLayAcc[bSubMenu ? TXT_sel_item$(Event.PrevIndex) : TXT_sel_item_name$(Event.PrevIndex)];

					PrevItemNameTxtAcc.LoadDefaultColor();

					if (not bSubMenu)
					{
						if (ItemList->GetContents(Event.PrevIndex).UserData)
						{
							PrevItemNameTxtAcc.SetColor("txt_disable");
						}
					}
				}

				ui::ObjAcc ItemNameTxtAcc = SelectLayAcc[bSubMenu ? TXT_sel_item$(Event.Index) : TXT_sel_item_name$(Event.Index)];

				ItemNameTxtAcc.SetColor("txt_normal");

				if (not bSubMenu)
				{
					if (ItemList->GetContents(Event.Index).UserData)
					{
						ItemNameTxtAcc.SetColor("txt_disable");
					}
				}

				ui::ObjAcc DockItemLayAcc = SelectLayAcc[bSubMenu ? LAY_sel_item_text$(Event.Index) : LAY_sel_item_item$(Event.Index)];
				ui::ObjAcc CursorLeftImgAcc = SelectLayAcc[IMG_select_cursor_l];
				ui::ObjAcc CursorRightImgAcc = SelectLayAcc[IMG_select_cursor_r];

				GfMenuObjUtil::DockPos(CursorLeftImgAcc, DockItemLayAcc, ui::DockMode_Left, true);
				GfMenuObjUtil::AddPos(CursorLeftImgAcc, -10, 0);
				GfMenuObjUtil::DockPos(CursorRightImgAcc, DockItemLayAcc, ui::DockMode_Right, true);
				GfMenuObjUtil::AddPos(CursorRightImgAcc, 10, 0);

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
				bool bDisabled = false;

				if (not bSubMenu)
				{
					if (ItemList->GetSelectContents().UserData)
					{
						bDisabled = true;
					}
				}

				if (bDisabled)
				{
					GfMenuObjUtil::PlaySeCancel();
				}
				else
				{
					AddResultCallContext(SelectLayAcc.GetParentHandle(), Event.SelectIndex);

					SelectLayAcc[LAY_select_cursor].SetDisp(false);

					Close();

					GfMenuObjUtil::PlaySeConfirm();
				}
			}
			else if (Event.Action == ui::InputActionType_Cancel)
			{
				SelectLayAcc[LAY_select_cursor].SetDisp(false);

				Close();

				GfMenuObjUtil::PlaySeCancel();
			}
			else
			{
				GfMenuObjUtil::PlaySeAction(Event.Action);
			}

			break;
		}
		case GfMenuObjEvent_CommonTextOpen::EventType:
		{
			const GfMenuObjEvent_CommonTextOpen& Event = InEvent.As<GfMenuObjEvent_CommonTextOpen>();

			bSubMenu = Event.Params.Select.Type == GfMenuCommonTextSelectType_SubMenu;

			uint32 TitleId = Event.Params.Select.TitleId;
			bool bCanCancel = Event.Params.Select.bCanCancel;
			uint16 HeightOffset = Event.Params.Select.HeightOffset;

			SelectLayAcc.SetAlpha(1.0f);

			StartControl(SelectLayAcc, GfMenuControlBuilder()
				.Duration(0.25f)
				.FadeIn()
				.EventParam(1));
			SetInputActionEnable(SelectLayAcc, ui::InputActionType_Cancel, bCanCancel);

			if (bSubMenu)
			{
				SelectLayAcc[TXT_sel_title].SetText(ui::Str(menu_ms, MNU_MsgSelectTitle_name(TitleId)));

				for (uint32 i = 0; i < SubMenuIdList->GetPageRowSize(); ++i)
				{
					if (ui::ObjAcc ItemTxtAcc = SelectLayAcc[TXT_sel_item$(i)])
					{
						bool bDisp = i < SubMenuIdList->GetSize();

						if (bDisp)
						{
							uint32 TextId = SubMenuIdList->GetId(i);

							ItemTxtAcc.SetText(ui::Str(menu_ms, MNU_MsgSelect_name(TextId)));
							ItemTxtAcc.LoadDefaultColor();

							SelectLayAcc[LAY_sel_item_item$(i)].SetDisp(false);
							SelectLayAcc[LAY_sel_item_text$(i)].SetDisp(true);
						}

						SelectLayAcc[LAY_sel_item$(i)].SetDisp(bDisp);

						if (i > 0)
						{
							SelectLayAcc[IMG_sel_item_accent$(i - 1)].SetDisp(bDisp);
						}
					}
				}
			}
			else
			{
				for (uint32 i = 0; i < ItemList->GetPageRowSize(); ++i)
				{
					if (ui::ObjAcc ItemTxtAcc = SelectLayAcc[TXT_sel_item_name$(i)])
					{
						bool bDisp = i < ItemList->GetSize();

						if (bDisp)
						{
							GfMenuItemInfo ItemInfo = ItemList->GetContents(i);

							ItemTxtAcc.LoadDefaultColor();

							if (ItemInfo.UserData)
							{
								ItemTxtAcc.SetColor("txt_disable");
							}

							SelectLayAcc[LAY_sel_item_item$(i)].SetDisp(true);
							SelectLayAcc[LAY_sel_item_text$(i)].SetDisp(false);

							GfMenuObjUtil::DockPos(SelectLayAcc[LAY_sel_item_item$(i)], SelectLayAcc[IMG_sel_item_dummy$(i)], ui::DockMode_Center, false);
						}

						SelectLayAcc[LAY_sel_item$(i)].SetDisp(bDisp);

						if (i > 0)
						{
							SelectLayAcc[IMG_sel_item_accent$(i - 1)].SetDisp(bDisp);
						}
					}
				}
			}

			SelectLayAcc[TXT_sel_title].SetDisp(bSubMenu);

			uint32 TitleItemCount = SelectLayAcc.CountChildren(TXT_sel_title_item$);

			for (uint32 i = 0; i < TitleItemCount; ++i)
			{
				SelectLayAcc[TXT_sel_title_item$(i)].SetDisp((i + 1) == Event.Params.Select.Type);
			}

			ui::ObjAcc ItemLayAcc = SelectLayAcc[LAY_sel_item];
			ui::ObjAcc WindowLayAcc = SelectLayAcc[LAY_select_win];

			ItemLayAcc.UpdateLayoutSize();
			WindowLayAcc.UpdateLayoutSize();

			mm::Vec2i16 WindowPos = WindowLayAcc.GetPosition();

			WindowPos.Y = BaseWindowHeight + HeightOffset;

			WindowLayAcc.SetPosition(WindowPos);
			SelectLayAcc.SetSuspend(false);

			bOpen = true;

			break;
		}
		case GfMenuObjEvent_Close::EventType:
		{
			StartControl(SelectLayAcc, GfMenuControlBuilder()
				.Duration(0.25f)
				.FadeOut()
				.EventParam(2));
			DisableInput(SelectLayAcc);

			bOpen = false;

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}

void GfMenuObjCommonText::DriverChangeListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc DriverChangeLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			DriverChangeLayAcc.SetDisp(false);
			DriverChangeLayAcc.SetSuspend(true);

			DisableInput(DriverChangeLayAcc);

			bOpen = false;

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (Event.Param == 1)
			{
				EnableInput(DriverChangeLayAcc);

				This->DriverChangeCursor->SetDisp(true);
			}
			else if (Event.Param == 2)
			{
				if (not bOpen)
				{
					DriverChangeLayAcc.SetSuspend(true);
				}
			}

			break;
		}
		case ui::ObjEvent_InputSelect::EventType:
		{
			const ui::ObjEvent_InputSelect& Event = InEvent.As<ui::ObjEvent_InputSelect>();

			DriverChangeList->SetIndex(Event.Index);

			This->DriverChangeObjList->SetIndex(Event.Index);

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
				AddResultCallContext(DriverChangeLayAcc.GetParentHandle(), Event.SelectIndex);

				GfMenuObjUtil::PlaySe(GfMenuSeId_GetItem);

				Close();

				This->DriverChangeCursor->SetDisp(false);
			}
			else if (Event.Action == ui::InputActionType_Cancel)
			{
				GfMenuObjUtil::PlaySeCancel();

				Close();

				This->DriverChangeCursor->SetDisp(false);
			}

			break;
		}
		case GfMenuObjEvent_CommonTextOpen::EventType:
		{
			DriverChangeLayAcc.SetAlpha(1.0f);

			StartControl(DriverChangeLayAcc, GfMenuControlBuilder()
				.Duration(0.25f)
				.FadeIn()
				.EventParam(1));

			mm::Recti16 PlaceRect1 = DriverChangeLayAcc.GetLayoutRect("dr_select");
			mm::Recti16 PlaceRect2 = DriverChangeLayAcc.GetLayoutRect("dr_select_next");

			GfMenuObjUtil::PlaceObjectsHorz(DriverChangeLayAcc, LAY_dr_change$, DriverChangeList->GetSize(), mm::Recti16::GetCenter(PlaceRect1), PlaceRect2.Pos.X - PlaceRect1.Pos.X);

			This->DriverChangeCursor->SetDisp(false);

			ResetInputSelect(DriverChangeLayAcc);
			SetupInputSelect(DriverChangeLayAcc, DriverChangeList);

			bOpen = true;

			break;
		}
		case GfMenuObjEvent_Close::EventType:
		{
			DisableInput(DriverChangeLayAcc);
			StartControl(DriverChangeLayAcc, GfMenuControlBuilder()
				.Duration(0.25f)
				.FadeOut()
				.EventParam(2));

			bOpen = false;

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}

void GfMenuObjCommonText::OwnerChangeListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc OwnerChangeLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			OwnerChangeLayAcc.SetDisp(false);
			OwnerChangeLayAcc.SetSuspend(true);

			DisableInput(OwnerChangeLayAcc);

			bOpen = false;

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (Event.Param == 1)
			{
				EnableInput(OwnerChangeLayAcc);
			}
			else if (Event.Param == 2)
			{
				OwnerChangeLayAcc.SetDisp(false);
				OwnerChangeLayAcc.SetAlpha(1.0f);

				if (not bOpen)
				{
					OwnerChangeLayAcc.SetSuspend(true);
				}
			}

			break;
		}
		case ui::ObjEvent_InputAction::EventType:
		{
			const ui::ObjEvent_InputAction& Event = InEvent.As<ui::ObjEvent_InputAction>();

			if (Event.Action == ui::InputActionType_Confirm)
			{
				Close();
			}
			else if (Event.Action == ui::InputActionType_Cancel)
			{
				Close();
			}

			GfMenuObjUtil::PlaySeAction(Event.Action);

			break;
		}
		case GfMenuObjEvent_CommonTextOpen::EventType:
		{
			StartControl(OwnerChangeLayAcc, GfMenuControlBuilder()
				.Duration(0.25f)
				.FadeIn()
				.EventParam(1));

			OwnerChangeLayAcc[TXT_owner_change_caption].SetDisp(true);
			OwnerChangeLayAcc[TXT_owner_change_caption_rex].SetDisp(false);
			OwnerChangeLayAcc[TXT_owner_change_caption_rex2].SetDisp(false);

			GfMenuObjUtil::DockPos(OwnerChangeLayAcc[IMG_owner_ch_cursor_l], OwnerChangeLayAcc[LAY_owner_ch_ok_only], ui::DockMode_Left, true);
			GfMenuObjUtil::AddPos(OwnerChangeLayAcc[IMG_owner_ch_cursor_l], -10, 0);
			GfMenuObjUtil::DockPos(OwnerChangeLayAcc[IMG_owner_ch_cursor_r], OwnerChangeLayAcc[LAY_owner_ch_ok_only], ui::DockMode_Right, true);
			GfMenuObjUtil::AddPos(OwnerChangeLayAcc[IMG_owner_ch_cursor_r], 10, 0);

			bOpen = true;

			break;
		}
		case GfMenuObjEvent_Close::EventType:
		{
			DisableInput(OwnerChangeLayAcc);
			StartControl(OwnerChangeLayAcc, GfMenuControlBuilder()
				.Duration(0.25f)
				.FadeOut()
				.EventParam(2));

			bOpen = false;

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}

void GfMenuObjCommonText::NumSelectListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc NumSelectLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			GfMenuAdapterManager::BeginCategory(GfMenuAdapterCategory_Dialog);
			GfMenuReferenceAdapter::Create(NumSelectLayAcc[TXT_num_select_value], This->BuySellCountRef, true);
			GfMenuReferenceAdapter::Create(NumSelectLayAcc[TXT_num_select_total_price], This->BuySellTotalPriceRef, true);
			GfMenuAdapterManager::EndCategory();

			DisableInput(NumSelectLayAcc);

			NumSelectLayAcc.SetDisp(false);
			NumSelectLayAcc.SetSuspend(true);

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (Event.Param == 1)
			{
				EnableInput(NumSelectLayAcc);
			}
			else if (Event.Param == 2)
			{
				if (not bOpen)
				{
					NumSelectLayAcc.SetSuspend(true);
				}
			}

			break;
		}
		case ui::ObjEvent_InputSelect::EventType:
		{
			const ui::ObjEvent_InputSelect& Event = InEvent.As<ui::ObjEvent_InputSelect>();
			uint32 Count = This->BuySellCountRef->GetMin() + Event.Index;

			This->BuySellCountRef->SetValue(Count);
			This->BuySellTotalPriceRef->SetValue(Count * This->BuySellPrice);

			if (Event.PrevIndex != NO_INDEX and Event.Index != Event.PrevIndex)
			{
				GfMenuObjUtil::PlaySe(GfMenuSeId_ChangeAmount);
			}

			break;
		}
		case ui::ObjEvent_InputAction::EventType:
		{
			const ui::ObjEvent_InputAction& Event = InEvent.As<ui::ObjEvent_InputAction>();

			if (Event.Action == ui::InputActionType_Confirm)
			{
				if (uint32 Value = This->BuySellCountRef->GetValue())
				{
					AddResultCallContext(This->RootAcc[LAY_main], 0, Value);
					SendEvent(This->RootAcc[LAY_main], GfMenuObjEvent_Close());

					GfMenuObjUtil::PlaySeConfirm();
				}
			}
			else if (Event.Action == ui::InputActionType_Cancel)
			{
				AddResultCallContext(This->RootAcc[LAY_main], 1);
				SendEvent(This->RootAcc[LAY_main], GfMenuObjEvent_Close());

				GfMenuObjUtil::PlaySeCancel();
			}
			else
			{
				GfMenuObjUtil::PlaySeAction(Event.Action);
			}

			break;
		}
		case GfMenuObjEvent_CommonTextOpen::EventType:
		{
			const GfMenuObjEvent_CommonTextOpen& Event = InEvent.As<GfMenuObjEvent_CommonTextOpen>();

			NumSelectLayAcc[TXT_num_select_index$01].SetDisp(not Event.Params.BuySell.bSell);
			NumSelectLayAcc[TXT_num_select_index$02].SetDisp(Event.Params.BuySell.bSell);

			This->BuySellCountRef->SetValue(Event.Params.BuySell.Min);
			This->BuySellCountRef->SetMin(Event.Params.BuySell.Min);
			This->BuySellCountRef->SetMax(Event.Params.BuySell.Max);

			This->BuySellTotalPriceRef->SetValue(0);
			This->BuySellTotalPriceRef->SetMin(0);
			This->BuySellTotalPriceRef->SetMax(GF_GOLD_MAX);

			This->BuySellPrice = Event.Params.BuySell.Price;

			ResetInputSelect(NumSelectLayAcc);
			SetupInputSelect(NumSelectLayAcc, 0, Event.Params.BuySell.Max - Event.Params.BuySell.Min + 1);
			SetCommonFadeIn(NumSelectLayAcc, GfMenuCommonFadeType_Alpha, 1);

			bOpen = true;

			break;
		}
		case GfMenuObjEvent_Close::EventType:
		{
			DisableInput(NumSelectLayAcc);
			SetCommonFadeOut(NumSelectLayAcc, GfMenuCommonFadeType_Alpha, 2);

			bOpen = false;

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}
