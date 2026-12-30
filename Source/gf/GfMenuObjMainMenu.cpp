#include "GfMenuObjMainMenu.h"

#include "GfBdat_MNU_MainOrder.h"
#include "GfBdat_MNU_Msg_OperationGuide.h"
#include "GfBdat_MNU_Msg_SubContents.h"
#include "GfBdat_MSG_menu_main_contents_ms.h"
#include "GfBdat_MSG_menu_ms.h"
#include "GfBdat_MSG_menu_operation_guide.h"
#include "GfBdat_MSG_menu_pc_ms.h"
#include "GfBdat_MSG_menu_sub_contents_ms.h"
#include "GfDataDriver.h"
#include "GfDataMenu.h"
#include "GfDataObjAcc.h"
#include "GfGameManager.h"
#include "GfMenuBladeList.h"
#include "GfMenuCharDataAdapter.h"
#include "GfMenuCommon.h"
#include "GfMenuDriverList.h"
#include "GfMenuFullscreen.h"
#include "GfMenuGameAdapter.h"
#include "GfMenuHanaUtil.h"
#include "GfMenuManager.h"
#include "GfMenuObjCommonText.h"
#include "GfMenuObjMainMenuBackground.h"
#include "GfMenuObjOperationInfo.h"
#include "GfMenuObjPopup.h"
#include "GfMenuObjUtil.h"
#include "GfMenuReference.h"
#include "GfMenuSoundManager.h"
#include "GfPlayComReturnTitle.h"
#include "GfPlayFactory.h"
#include "UIO_mnu075_main_menu.h"

#include "bdat/Sheet.h"

#include "ml/Device.h"

#include "ui/ObjAcc.h"
#include "ui/ObjPluginSync.h"
#include "ui/SelectObjList.h"
#include "ui/Str.h"

void GfMenuObjMainMenu::SetOpenCategory(GfMainMenuCategory InCategory)
{
	RegisterFSLayerParam(GfMenuFullscreen::GetScreenLayerId(GfMenuFullscreenType_Main), InCategory);
}

void GfMenuObjMainMenu::Return()
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_MainMenu));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc, GfMenuObjEvent_MainMenuReturn());
}

void GfMenuObjMainMenu::SetSubIndexText(uint16 InSubContentsId)
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_MainMenu));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc[LAY_index], GfMenuObjEvent_MainMenuIndexSetIndexText(InSubContentsId));
}

void GfMenuObjMainMenu::SetCloseKeyEnable(bool bInEnable)
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_MainMenu));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SetInputActionEnable(MainLayAcc[LAY_close], ui::InputActionType_Close, bInEnable);
}

void GfMenuObjMainMenu::SetCancelKeyEnable(bool bInEnable)
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_MainMenu));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc, GfMenuObjEvent_MainMenuSetCancelEnable(bInEnable));

	bCancelEnable = bInEnable;
}

void GfMenuObjMainMenu::SetSubLayer(uint16 InLayerId)
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_MainMenu));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc, GfMenuObjEvent_MainMenuSetSubLayer(InLayerId));
}

void GfMenuObjMainMenu::SetGuideText(uint16 InGuideId)
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_MainMenu));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc, GfMenuObjEvent_MainMenuSetGuideText(InGuideId));
}

void GfMenuObjMainMenu::SetDispGuide(bool bInEnable)
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_MainMenu));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc, GfMenuObjEvent_MainMenuSetDispGuide(bInEnable));
}

void GfMenuObjMainMenu::SetDispGold(bool bInEnable)
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_MainMenu));

	if (not MainLayAcc.IsTerm())
	{
		MainLayAcc[LAY_info_money].SetDisp(bInEnable);
		MainLayAcc[LAY_info_time].SetDisp(bInEnable);
		MainLayAcc[LAY_clear_mark].SetDisp(bInEnable);
	}
}

void GfMenuObjMainMenu::DispCloseButton()
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_MainMenu));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc[LAY_close], GfMenuObjEvent_MainMenuDispCloseButton());
}

void GfMenuObjMainMenu::OpenCharChange(ui::ObjHandle InInputObjHandle, GfMainMenuCharChangeMode InMode, bool bInRefresh)
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_MainMenu));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc[LAY_chr_change], GfMenuObjEvent_MainMenuCharChangeOpen(InMode, InInputObjHandle, bInRefresh));
}

void GfMenuObjMainMenu::CloseCharChange()
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_MainMenu));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc[LAY_chr_change], GfMenuObjEvent_Close());
}

void GfMenuObjMainMenu::DisableCharChange()
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_MainMenu));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc[LAY_chr_change], GfMenuObjEvent_MainMenuCharChangeDisable());
	DisableInput(MainLayAcc[LAY_chr_change]);
}

bool GfMenuObjMainMenu::CharChangeOpenSub(ui::ObjAcc InCharChangeLayAcc, GfMainMenuCharChangeParams& InParams, uint32& OutCount)
{
	if (InParams.Mode == GfMainMenuCharChangeMode_BladeNoHana)
	{
		if (GfMenuHanaUtil::GetHanaCount() == 0)
		{
			InParams.Mode = GfMainMenuCharChangeMode_Blade;
		}
	}

	if (InParams.Mode == GfMainMenuCharChangeMode_Driver)
	{
		GfMenuDriverList* DriverList = GfMenuDriverList::Create(MM_TAG_CALL());
		GfMenuDriverListPartyParams DriverListParams;

		DriverListParams.PageRowSize = 5;
		DriverListParams.Type = GfMenuDriverListPartyType_All;

		DriverList->SetupFromParty(DriverListParams);

		if (InParams.bExcludeTemp)
		{
			for (uint32 i = 0; i < DriverList->GetSize(); ++i)
			{
				if (not GfMenuObjUtil::IsCustomizeEnableDriver(DriverList->GetId(i)))
				{
					DriverList->RemoveContents(i);

					--i;
				}
			}
		}

		OutCount = DriverList->GetSize();

		DriverList->Release();
	}
	else
	{
		GfMenuBladeList* BladeList = GfMenuBladeList::Create(MM_TAG_CALL());
		GfMenuBladeListDriverParams BladeListParams;

		BladeListParams.PageRowSize = 5;
		BladeListParams.Type = GfMenuBladeListDriverType_Party;
		BladeListParams.DriverId = InParams.DriverId;
		BladeListParams.bExcludeHana = InParams.Mode == GfMainMenuCharChangeMode_BladeNoHana;

		BladeList->SetupFromDriver(BladeListParams);

		OutCount = BladeList->GetSize();

		BladeList->Release();
	}

	if (not InParams.bPrevOpen or InParams.Mode != InParams.PrevMode or OutCount != InParams.PrevCount)
	{
		InParams.bRefresh = true;
	}

	if (not InParams.bRefresh)
	{
		if (InParams.InputListenerObjHandle)
		{
			EnableInput(InCharChangeLayAcc);
		}
		else
		{
			DisableInput(InCharChangeLayAcc);
		}

		return false;
	}

	ui::ObjHandle ChangeLayHandle;

	if (InParams.Mode == GfMainMenuCharChangeMode_Driver)
	{
		ui::ObjAcc DriverChangeLayAcc = InCharChangeLayAcc[LAY_chr_change_dr];
		GfMenuDriverListPartyParams DriverListParams;

		DriverListParams.PageRowSize = 5;
		DriverListParams.Type = GfMenuDriverListPartyType_All;

		InParams.DriverList->SetupFromParty(DriverListParams);

		if (InParams.bExcludeTemp)
		{
			for (uint32 i = 0; i < InParams.DriverList->GetSize(); ++i)
			{
				if (not GfMenuObjUtil::IsCustomizeEnableDriver(InParams.DriverList->GetId(i)))
				{
					InParams.DriverList->RemoveContents(i);

					--i;
				}
			}
		}

		if (InParams.DriverList->GetSize() == 1)
		{
			if (InParams.bPrevOpen)
			{
				CloseCharChange();
			}
		}

		DriverChangeLayAcc.SetDisp(true);

		uint32 DriverIndex = InParams.DriverList->FindId(GfMenuReference::GetDriver(0));

		if (DriverIndex != NO_INDEX)
		{
			InParams.DriverList->SetIndex(DriverIndex);
		}

		CharChangePlaceSub(InCharChangeLayAcc, InParams);
		CharChangeRefreshDriver(InCharChangeLayAcc, InParams.DriverList);

		ChangeLayHandle = DriverChangeLayAcc;
	}
	else
	{
		ui::ObjAcc BladeChangeLayAcc = InCharChangeLayAcc[LAY_chr_change_bl];
		GfMenuBladeListDriverParams BladeListParams;

		BladeListParams.PageRowSize = 5;
		BladeListParams.Type = GfMenuBladeListDriverType_Party;
		BladeListParams.DriverId = InParams.DriverId;
		BladeListParams.bExcludeHana = InParams.Mode == GfMainMenuCharChangeMode_BladeNoHana;

		InParams.BladeList->SetupFromDriver(BladeListParams);

		if (InParams.BladeList->GetSize() == 1)
		{
			if (InParams.bPrevOpen)
			{
				CloseCharChange();
			}
		}

		BladeChangeLayAcc.SetDisp(true);

		uint32 BladeIndex = InParams.BladeList->FindId(GfMenuReference::GetBlade(0));

		if (BladeIndex != NO_INDEX)
		{
			InParams.BladeList->SetIndex(BladeIndex);
		}

		CharChangePlaceSub(InCharChangeLayAcc, InParams);
		CharChangeRefreshBlade(InCharChangeLayAcc, InParams.BladeList);

		ChangeLayHandle = BladeChangeLayAcc;
	}

	if (not ChangeLayHandle)
	{
		return false;
	}

	InCharChangeLayAcc.SetDisp(true);

	StartControl(ChangeLayHandle, GfMenuControlBuilder()
		.Motion("cmn_fade_motion_lr", "fade_in_r")
		.StartDefault()
		.EndDefault()
		.EventObj(InCharChangeLayAcc)
		.EventParam(1));

	if (not InParams.bPrevOpen)
	{
		ui::ObjAcc InputLayAcc = InCharChangeLayAcc[LAY_chr_change_input];

		InputLayAcc.SetDisp(true);

		StartControl(InputLayAcc, GfMenuControlBuilder()
			.Motion("cmn_fade_motion_lr", "fade_in_r")
			.StartDefault()
			.EndDefault()
			.EventParam(1));
		StartControl(InCharChangeLayAcc[IMG_chr_change_base], GfMenuControlBuilder()
			.Duration(0.2f)
			.FadeIn());
	}

	if (InParams.bPrevOpen)
	{
		if ((InParams.Mode != InParams.PrevMode)
			and (InParams.Mode == GfMainMenuCharChangeMode_Driver or InParams.PrevMode == GfMainMenuCharChangeMode_Driver))
		{
			ui::ObjAcc ControlObjAcc;

			if (InParams.PrevMode == GfMainMenuCharChangeMode_Driver)
			{
				ControlObjAcc = InCharChangeLayAcc[LAY_chr_change_dr];
			}
			else
			{
				ControlObjAcc = InCharChangeLayAcc[LAY_chr_change_bl];
			}

			StartControl(ControlObjAcc, GfMenuControlBuilder()
				.Motion("cmn_fade_motion_lr", "fade_out_r")
				.StartDefault()
				.EndDefault()
				.EndHide()
				.EventParam(1));
		}
	}

	DisableInput(InCharChangeLayAcc);
	StartControl(InCharChangeLayAcc, GfMenuControlBuilder()
		.Duration(0.1f)
		.EventParam(3));

	return true;
}

void GfMenuObjMainMenu::CharChangePlaceSub(ui::ObjAcc InCharChangeLayAcc, GfMainMenuCharChangeParams& InParams)
{
	mm::Recti16 PlaceRect1 = InCharChangeLayAcc.GetLayoutRect("chr_icon_1");
	mm::Recti16 PlaceRect2 = InCharChangeLayAcc.GetLayoutRect("chr_icon_2");
	ui::NameList ObjNameList;
	uint32 ObjCount;

	if (InParams.Mode == GfMainMenuCharChangeMode_Driver)
	{
		ObjNameList = LAY_chr_change_dr$;
		ObjCount = InParams.DriverList->GetSize();
	}
	else
	{
		ObjNameList = LAY_chr_change_bl$;
		ObjCount = mm::Math::Min(InParams.BladeList->GetSize(), 5);
	}

	GfMenuObjUtil::PlaceObjectsHorzLeft(InCharChangeLayAcc, ObjNameList, ObjCount, mm::Recti16::GetCenter(PlaceRect1), PlaceRect2.Pos.X - PlaceRect1.Pos.X);
}

void GfMenuObjMainMenu::CharChangeCloseSub(ui::ObjAcc InCharChangeLayAcc, GfMainMenuCharChangeParams& InParams)
{
	ui::Name ChangeLayName;

	if (InParams.Mode == GfMainMenuCharChangeMode_Driver)
	{
		ChangeLayName = LAY_chr_change_dr;
	}
	else
	{
		ChangeLayName = LAY_chr_change_bl;
	}

	StartControl(InCharChangeLayAcc[ChangeLayName], GfMenuControlBuilder()
		.Motion("cmn_fade_motion_lr", "fade_out_r")
		.StartDefault()
		.EndDefault()
		.EndHide()
		.EventObj(InCharChangeLayAcc)
		.EventParam(2));
	StartControl(InCharChangeLayAcc[LAY_chr_change_input], GfMenuControlBuilder()
		.Motion("cmn_fade_motion_lr", "fade_out_r")
		.StartDefault()
		.EndDefault()
		.EndHide());
	StartControl(InCharChangeLayAcc[IMG_chr_change_base], GfMenuControlBuilder()
		.Duration(0.2f)
		.FadeOut());
	DisableInput(InCharChangeLayAcc);
}

void GfMenuObjMainMenu::CharChangeInputSub(ui::ObjAcc InCharChangeLayAcc, GfMainMenuCharChangeParams& InParams, int32 InIndex)
{
	if (InIndex == NO_INDEX)
	{
		return;
	}

	if (InParams.Mode == GfMainMenuCharChangeMode_Driver)
	{
		InParams.DriverList->SetIndex(InIndex);

		CharChangeRefreshDriver(InCharChangeLayAcc, InParams.DriverList);

		if (InParams.DriverList->GetSelectId() != GfMenuReference::GetDriver(0))
		{
			SendEvent(InParams.InputListenerObjHandle, GfMenuObjEvent_CharChange(InParams.DriverList->GetSelectId(), InIndex));
		}
	}
	else
	{
		InParams.BladeList->SetIndex(InIndex);

		CharChangeRefreshBlade(InCharChangeLayAcc, InParams.BladeList);

		if (InParams.BladeList->GetSelectId() != GfMenuReference::GetBlade(0))
		{
			SendEvent(InParams.InputListenerObjHandle, GfMenuObjEvent_CharChange(InParams.BladeList->GetSelectId(), InIndex));
		}
	}
}

void GfMenuObjMainMenu::CharChangeInitDriver(ui::ObjAcc InRootAcc, GfMenuDriverList* InDriverList)
{
	ui::ObjAcc ChangeLayAcc = InRootAcc[LAY_chr_change];
	uint32 SlotCount = ChangeLayAcc.CountChildren(LAY_chr_change_dr$);
	GfDriverIdList PartyDriverIds;

	GfDataDriver::GetListPartyForm(PartyDriverIds);

	for (uint32 i = 0; i < SlotCount; ++i)
	{
		if (GfMenuCharDataAdapter* Adapter = GfMenuCharDataAdapter::CreateFromDriverList(ChangeLayAcc[IMG_chr_change_dr_icon$(i)], GfMenuCharDataAdapterMode_Img_FaceIcon, InDriverList, i, false))
		{
			Adapter->SetLinkDispObjHandle(ChangeLayAcc[LAY_chr_change_dr$(i)]);
		}

		ui::ObjAcc ChangeNumImgAcc = ChangeLayAcc[IMG_chr_change_no$(i)];

		if (i < PartyDriverIds.GetSize())
		{
			ChangeNumImgAcc.SetImageIndex(i);
			ChangeNumImgAcc.SetDisp(true);
		}
		else
		{
			ChangeNumImgAcc.SetDisp(false);
		}
	}
}

void GfMenuObjMainMenu::CharChangeInitBlade(ui::ObjAcc InRootAcc, GfMenuBladeList* InBladeList)
{
	ui::ObjAcc ChangeLayAcc = InRootAcc[LAY_chr_change];
	uint32 SlotCount = ChangeLayAcc.CountChildren(LAY_chr_change_bl$);

	for (uint32 i = 0; i < SlotCount; ++i)
	{
		if (GfMenuCharDataAdapter* Adapter = GfMenuCharDataAdapter::CreateFromBladeList(ChangeLayAcc[IMG_chr_change_bl_icon$(i)], GfMenuCharDataAdapterMode_Img_FaceIcon, InBladeList, i, false))
		{
			Adapter->SetLinkDispObjHandle(ChangeLayAcc[LAY_chr_change_bl$(i)]);
		}
	}
}

void GfMenuObjMainMenu::CharChangeRefreshDriver(ui::ObjAcc InCharChangeLayAcc, GfMenuDriverList* InDriverList)
{
	ui::ObjAcc DriverChangeLayAcc = InCharChangeLayAcc[LAY_chr_change_dr];
	GfDriverIdList PartyDriverIds;

	GfDataDriver::GetListPartyForm(PartyDriverIds);

	for (uint32 i = 0; i < InDriverList->GetSize(); ++i)
	{
		ui::ObjAcc ChangeCursorImgAcc = DriverChangeLayAcc[IMG_chr_change_dr_cursor$(i)];
		ui::ObjAcc ChangeNumImgAcc = DriverChangeLayAcc[IMG_chr_change_no$(i)];

		if (i < PartyDriverIds.GetSize())
		{
			ChangeNumImgAcc.SetImageIndex(i);
			ChangeNumImgAcc.SetDisp(true);
		}
		else
		{
			ChangeNumImgAcc.SetDisp(false);
		}

		if (i == InDriverList->GetIndex())
		{
			ChangeCursorImgAcc.SetDisp(true);
			ChangeCursorImgAcc.StartAnimation("loop");
		}
		else
		{
			ChangeCursorImgAcc.StopAnimation();
			ChangeCursorImgAcc.SetDisp(false);
		}
	}
}

void GfMenuObjMainMenu::CharChangeRefreshBlade(ui::ObjAcc InCharChangeLayAcc, GfMenuBladeList* InBladeList)
{
	ui::ObjAcc BladeChangeLayAcc = InCharChangeLayAcc[LAY_chr_change_bl];

	for (uint32 i = 0; i < InBladeList->GetPageSize(); ++i)
	{
		ui::ObjAcc ChangeCursorImgAcc = BladeChangeLayAcc[IMG_chr_change_bl_cursor$(i)];

		if (i == InBladeList->GetIndex(true))
		{
			ChangeCursorImgAcc.SetDisp(true);
			ChangeCursorImgAcc.StartAnimation("loop");
		}
		else
		{
			ChangeCursorImgAcc.StopAnimation();
			ChangeCursorImgAcc.SetDisp(false);
		}
	}

	ui::ObjAcc ChangeIconLeftImgAcc = InCharChangeLayAcc[IMG_chr_change_bl_icon_l];

	ChangeIconLeftImgAcc.SetDisp(false);

	uint32 FirstIndexInPage = InBladeList->GetIndexInPage(0);

	if (FirstIndexInPage > 0)
	{
		GfDataObjAcc BladeDataAcc(GfObjType_Blade, InBladeList->GetId(FirstIndexInPage - 1));

		if (uint32 FaceIconId = BladeDataAcc.GetFaceIconId())
		{
			ChangeIconLeftImgAcc.SetImageIndex(GfDataMenu::GetIconImageIndex(FaceIconId));
			ChangeIconLeftImgAcc.SetDisp(true);
		}
	}

	ui::ObjAcc ChangeIconRightImgAcc = InCharChangeLayAcc[IMG_chr_change_bl_icon_r];

	ChangeIconRightImgAcc.SetDisp(false);

	uint32 PageItemCount = InBladeList->GetPageSize();

	if (PageItemCount > 0)
	{
		uint32 LastIndexInPage = InBladeList->GetIndexInPage(PageItemCount - 1);

		if (LastIndexInPage < InBladeList->GetSize() - 1)
		{
			GfDataObjAcc BladeDataAcc(GfObjType_Blade, InBladeList->GetId(LastIndexInPage + 1));

			if (uint32 FaceIconId = BladeDataAcc.GetFaceIconId())
			{
				ChangeIconRightImgAcc.SetImageIndex(GfDataMenu::GetIconImageIndex(FaceIconId));
				ChangeIconRightImgAcc.SetDisp(true);
			}
		}
	}
}

void GfMenuObjMainMenu::ExecMapJump()
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_MainMenu));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc, GfMenuObjEvent_MainMenuMapJump());
}

void GfMenuObjMainMenu::SetupMainMenu(ui::ObjAcc InMainLayAcc, const mm::InlineVector<uint32, 8>& InItemIds)
{
	for (uint32 i = 0; i < InItemIds.GetSize(); ++i)
	{
		if (ui::ObjAcc ItemTxtAcc = InMainLayAcc[TXT_contents_item$(i)])
		{
			ItemTxtAcc.SetText(GetContentsText(InItemIds[i]));

			if (InItemIds.GetSize() == InItemIds.GetCapacity())
			{
				InMainLayAcc.SetLayout(InMainLayAcc[IMG_contents_item_bg$(i)], mm::Str32::Format("mnu075_menu_anim_pres%02d", i + 1));
				InMainLayAcc.SetLayout(InMainLayAcc[TXT_contents_item$(i)], mm::Str32::Format("text_pres%02d", i + 1));
				InMainLayAcc[LAY_contents_item$(i)].SetDisp(true);
			}

			ItemTxtAcc.SetColor("txt_main_title");
		}
	}

	GfMenuGameAdapter::Create(InMainLayAcc[TXT_info_time], GfMenuGameAdapterMode_Time_PlayTime, true);
	GfMenuGameAdapter::Create(InMainLayAcc[TXT_info_money], GfMenuGameAdapterMode_Num_Money, true);

	InMainLayAcc[IMG_contents_bg].StartAnimation("loop");
}

ui::ControlHandle GfMenuObjMainMenu::MoveMainMenu(ui::ObjAcc InRootAcc, GfMainMenuMoveType InType, ui::ObjHandle InEventObjHandle)
{
	ui::ObjAcc MoveLayAcc = InRootAcc[LAY_move];
	mm::Recti16 GuideLineRect = MoveLayAcc.GetLayoutRect("move_guide_line");
	GfMenuControlBuilder ControlBuilder;

	ControlBuilder.Duration(0.35f);
	ControlBuilder.Curve(ui::CurveType_Sin90);

	switch (InType)
	{
		case GfMainMenuMoveType_Expand:
		{
			MoveLayAcc.SetPosition(mm::Vec2i16::Zero);
			ControlBuilder.PosAddTop(GuideLineRect.Pos.Y);
			ControlBuilder.EventParam(3);

			break;
		}
		case GfMainMenuMoveType_Collapse:
		{
			MoveLayAcc.SetPosition(mm::Vec2i16(0, -GuideLineRect.Pos.Y));
			ControlBuilder.PosAddBottom(GuideLineRect.Pos.Y);
			ControlBuilder.EventParam(4);

			break;
		}
		case GfMainMenuMoveType_SetCollapsed:
		{
			MoveLayAcc.SetPosition(mm::Vec2i16::Zero);
			ControlBuilder.EventParam(5);

			break;
		}
		case GfMainMenuMoveType_SetExpanded:
		{
			MoveLayAcc.SetPosition(mm::Vec2i16(0, -GuideLineRect.Pos.Y));
			ControlBuilder.EventParam(6);

			break;
		}
	}

	ControlBuilder.EventObj(InEventObjHandle);

	return StartControl(MoveLayAcc, ControlBuilder);
}

ui::Str GfMenuObjMainMenu::GetContentsText(uint32 InItemId)
{
	if (InItemId == GfMainMenuItemId_QuitGame)
	{
		return ui::Str(menu_pc_ms, GfMenuPcMsgId_MainMenuQuitGame);
	}

	uint32 MenuConditionId = MNU_MainOrder_useCond(InItemId);

	if (GfMenuObjUtil::CheckMenuCondition(MenuConditionId))
	{
		return ui::Str(menu_main_contents_ms, MNU_MainOrder_title(InItemId));
	}
	else
	{
		return ui::Str(menu_ms, GF_MENU_UNKNOWN_NAME_TEXT_ID);
	}
}

bool GfMenuObjMainMenu::IsOpenDirect()
{
	return bOpenDirect;
}

bool GfMenuObjMainMenu::IsOpenCharMenu()
{
	return OpenMenuLayerId == GfMenuLayerId_CharSelect;
}

GfMenuObjMainMenu::GfMenuObjMainMenu(ui::ObjHandle InRootHandle)
	: GfMenuObj(InRootHandle)
	, Sequence(this)
{
	CharChangeDriverList <<= GfMenuDriverList::Create(MM_TAG_CALL());
	CharChangeBladeList <<= GfMenuBladeList::Create(MM_TAG_CALL());

	OpenMenuLayerId = 0;
}

GfMenuObjMainMenu::~GfMenuObjMainMenu()
{
	OpenMenuLayerId = 0;
}

void GfMenuObjMainMenu::Initialize()
{
	ItemIds.Clear();

	for (uint32 IterItemId : MNU_MainOrder)
	{
		if (IterItemId == GfMainMenuItemId_Notifications)
		{
			continue;
		}

		ItemIds.Add(IterItemId);
	}

	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];

	CreateListener<MainListener>(this, MainLayAcc);
	AttachExternalCall(GfMenuCallContextType_MainMenu, MainLayAcc);
	CreateListener<ContentsListener>(this, RootAcc[LAY_contents]);
	CreateListener<IndexListener>(this, RootAcc[LAY_index]);
	CreateListener<CloseListener>(this, RootAcc[LAY_close]);
	CreateListener<CharChangeListener>(this, RootAcc[LAY_chr_change]);

	BackgroundMoveCallContext <<= GfMenuCallContext::Create(MM_TAG_CALL());

	RootAcc[IMG_clear_mark].SetDisp(GfGameManager::IsClearGame());

	bOpenDirect = false;

	GfMenuObj::Initialize();
}

void GfMenuObjMainMenu::Finalize()
{
	GfMenuSoundManager::FadeInFieldBgm(1.0f);

	GfMenuObj::Finalize();
}

void GfMenuObjMainMenu::Update()
{
	if (SubmenuLayerId != GfMenuLayerId_PartyFormation)
	{
		OpenMenuLayerId = SubmenuLayerId;
	}

	Sequence.Update();
}

bool GfMenuObjMainMenu::IInputSelectChecker_IsEnableSelect(ui::ObjHandle InObjHandle, int32 InIndex)
{
	uint32 MenuConditionId = MNU_MainOrder_useCond(ItemIds[InIndex]);

	return GfMenuObjUtil::CheckMenuCondition(MenuConditionId);
}

bool GfMenuObjMainMenu::SeqTerminate()
{
	if (bMapJump)
	{
		bMapJump = false;
	}
	else
	{
		GfMenuObjPopup::ContinuePickup(20);
	}

	RootAcc[LAY_main].SetTerm();

	return true;
}

bool GfMenuObjMainMenu::SeqConfirmQuit(uint32& InOutState)
{
	if (InOutState == 0)
	{
		GfMenuCommonTextWindowParams Params;

		Params.DialogType = GfMenuCommonTextDialogType_OkCancelLong;
		Params.Text = ui::Str(menu_pc_ms, GfMenuPcMsgId_MainMenuQuitGameConfirm);
		Params.OkText = ui::Str(menu_pc_ms, GfMenuPcMsgId_MainMenuQuitGameSelectTitle);
		Params.Title = ui::Str(menu_pc_ms, GfMenuPcMsgId_MainMenuQuitGameSelectQuit);
		Params.CancelText = ui::Str(menu_pc_ms, GfMenuPcMsgId_MainMenuQuitGameSelectCancel);
		Params.InitialIndex = 2;

		GfMenuManager::OpenCommonWindow(Params);

		InOutState++;

		return false;
	}

	if (GfMenuManager::IsOpenCommonWindow())
	{
		return false;
	}

	switch (GfMenuManager::GetCommonWindowResult())
	{
		case 0:
		{
			GfMenuSoundManager::FadeInFieldBgm(1.0f);

			CloseFSLayer(RootAcc, true, true);

			GfPlayFactory::CreateReturnTitle(GfReturnTitleParams());

			break;
		}
		case 2:
		{
			ml::Device::Get().Close();

			break;
		}
	}

	return true;
}

void GfMenuObjMainMenu::MainListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc MainLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			SetupMainMenu(MainLayAcc, This->ItemIds);

			This->RootAcc.SetDisp(true);

			bGuideDisp = true;

			GfMenuSoundManager::FadeFieldBgm(1.0f, 0.5f);
			GfMenuObjPopup::PausePickup();

			break;
		}
		case ui::ObjEvent_Terminate::EventType:
		{
			This->Sequence.Clear();
			This->Sequence.Wait(FS_FADE_DURATION + 1);
			This->Sequence.Call(&GfMenuObjMainMenu::SeqTerminate);

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (Event.Param == 2)
			{
				SendEvent(MainLayAcc, GfMenuObjEvent_MainMenuClose());
			}
			else if (Event.Param == 4)
			{
				StartControl(MainLayAcc, GfMenuControlBuilder()
					.Duration(0.1f)
					.EventObj(MainLayAcc)
					.EventParam(7));
			}
			else if (Event.Param == 7)
			{
				EnableInput(This->RootAcc[LAY_contents]);

				SendEvent(MainLayAcc, GfMenuObjEvent_MainMenuDispCursor(true));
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
			SetCommonFadeOut(MainLayAcc, GfMenuCommonFadeType_Alpha, 2);

			break;
		}
		case GfMenuObjEvent_MainMenuDispCursor::EventType:
		{
			const GfMenuObjEvent_MainMenuDispCursor& Event = InEvent.As<GfMenuObjEvent_MainMenuDispCursor>();

			MainLayAcc[LAY_contents_input].SetAlpha(Event.bEnable ? 1.0f : 0.5f);

			if (Event.bEnable)
			{
				MainLayAcc[LAY_contents_bg_sep].SetAlpha(1.0f);
			}
			else
			{
				StartControl(MainLayAcc[LAY_contents_bg_sep], GfMenuControlBuilder()
					.Duration(0.33f)
					.Alpha(0.5f));
			}

			if (This->Cursor)
			{
				This->Cursor->SetDisp(Event.bEnable);

				uint32 SelectIndex = This->Cursor->GetSelectObjList()->GetIndex();

				if (Event.bEnable)
				{
					MainLayAcc[TXT_contents_item$(SelectIndex)].SetColor("txt_title_sel");
				}
				else
				{
					MainLayAcc[TXT_contents_item$(SelectIndex)].SetColor("txt_sys_disable");
				}

				ui::ObjAcc SelectItemBackgroundImgAcc = MainLayAcc[IMG_contents_item_bg$(SelectIndex)];

				if (Event.bEnable)
				{
					SelectItemBackgroundImgAcc.StartAnimation("loop");
					SelectItemBackgroundImgAcc.SetColorMul("white");
					SelectItemBackgroundImgAcc.SetColorAdd("black");
				}
				else
				{
					SelectItemBackgroundImgAcc.StartAnimation("idol");
					SelectItemBackgroundImgAcc.SetColorMul("black");
					SelectItemBackgroundImgAcc.SetColorAdd("sys_disable");
				}

				for (uint32 i = 0; i < This->ItemIds.GetCapacity(); ++i)
				{
					if (i != SelectIndex)
					{
						MainLayAcc[TXT_contents_item$(i)].SetDisp(Event.bEnable);
					}
				}
			}

			break;
		}
		case GfMenuObjEvent_MainMenuReturn::EventType:
		{
			MoveMainMenu(This->RootAcc, GfMainMenuMoveType_Collapse, MainLayAcc);

			GfMenuObjOperationInfo::Open(This->RootAcc[LAY_close], This->RootAcc[LAY_contents]);

			SetDispGold(true);

			GfMenuObjOperationInfo::SetGuideText(GfMenuOperationGuideId(MNU_MainOrder_guide(This->ItemIds[This->SelectIndex])), GfMenuOperationInfoGuideType_MainMenu);

			This->SubmenuLayerId = 0;

			SetCloseKeyEnable(true);

			break;
		}
		case GfMenuObjEvent_MainMenuSetCancelEnable::EventType:
		{
			const GfMenuObjEvent_MainMenuSetCancelEnable& Event = InEvent.As<GfMenuObjEvent_MainMenuSetCancelEnable>();

			SetInputActionEnable(This->RootAcc[LAY_close], ui::InputActionType_Cancel, Event.bEnable);

			break;
		}
		case GfMenuObjEvent_MainMenuClose::EventType:
		{
			if (not GfMenuManager::IsSwitchingFullscreen())
			{
				CloseFSLayer(This->RootAcc, true, true);

				GfMenuObjUtil::PlaySe(GfMenuSeId_CloseMenu);
			}

			break;
		}
		case GfMenuObjEvent_MainMenuSetSubLayer::EventType:
		{
			const GfMenuObjEvent_MainMenuSetSubLayer& Event = InEvent.As<GfMenuObjEvent_MainMenuSetSubLayer>();

			if (not This->bOpenCategory)
			{
				This->SubmenuLayerId = Event.SubLayerId;
			}

			break;
		}
		case GfMenuObjEvent_MainMenuSetGuideText::EventType:
		{
			const GfMenuObjEvent_MainMenuSetGuideText& Event = InEvent.As<GfMenuObjEvent_MainMenuSetGuideText>();

			ui::Str TextStr;

			if (Event.GuideId == MNU_MainOrder_guide(GfMainMenuItemId_QuitGame))
			{
				TextStr.InitializeBdat(menu_pc_ms, GfMenuPcMsgId_MainMenuQuitGameGuide);
			}
			else if (Event.GuideId)
			{
				TextStr.InitializeBdat(menu_operation_guide, MNU_Msg_OperationGuide_name(Event.GuideId));
			}
			else
			{
				TextStr.InitializeReference(" ");
			}

			ui::ObjAcc GuideTxtAcc = MainLayAcc[TXT_guide];

			GuideTxtAcc.SetText(TextStr);

			StartControl(GuideTxtAcc, GfMenuControlBuilder()
				.Duration(0.2f)
				.Motion("cmn_fade_motion_lr", "fade_in_l")
				.StartDefault()
				.EndDefault());

			break;
		}
		case GfMenuObjEvent_MainMenuSetDispGuide::EventType:
		{
			const GfMenuObjEvent_MainMenuSetDispGuide& Event = InEvent.As<GfMenuObjEvent_MainMenuSetDispGuide>();

			if (bGuideDisp != Event.bEnable)
			{
				if (Event.bEnable)
				{
					SetCommonFadeIn(MainLayAcc, GfMenuCommonFadeType_Alpha);
				}
				else
				{
					SetCommonFadeOut(MainLayAcc, GfMenuCommonFadeType_Alpha);
				}

				bGuideDisp = Event.bEnable;
			}

			break;
		}
		case GfMenuObjEvent_MainMenuMapJump::EventType:
		{
			This->bMapJump = true;

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}

void GfMenuObjMainMenu::ContentsListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc ContentsLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			This->bAnySelect = false;

			GfMenuCursorControlParams CursorParams;

			CursorParams.CursorParams.Type = ui::ControlCursorSelectType_Center;
			CursorParams.CursorParams.bDockAbsolute = false;
			CursorParams.ParentHandle = ContentsLayAcc.GetParentHandle();
			CursorParams.CursorHandle = ContentsLayAcc[IMG_contents_cursor_base];
			CursorParams.ObjNameList = LAY_contents_item$;

			This->Cursor <<= GfMenuObjUtil::CreateCursor(CursorParams);
			This->Cursor->Open(0);

			GfMenuObjUtil::CreateSyncPlugin(ContentsLayAcc[IMG_contents_cursor], CursorParams.CursorHandle, ui::ObjSyncFlag_PositionCenter | ui::ObjSyncFlag_Alpha | ui::ObjSyncFlag_Disp);

			This->bOpenCategory = false;

			GfMainMenuCategory OpenCategory = GfMainMenuCategory_Characters;

			if (PopFSLayerParam(This->LayerId, OpenCategory))
			{
				This->bOpenCategory = true;
			}

			SendEvent(This->RootAcc[LAY_close], GfMenuObjEvent_Open());

			if (This->bOpenCategory)
			{
				SetCloseKeyEnable(false);
			}

			SetupInputSelect(ContentsLayAcc, OpenCategory, This->ItemIds.GetSize());
			EnableInput(ContentsLayAcc);
			SendEvent(This->RootAcc[LAY_index], GfMenuObjEvent_MainMenuIndexSetItem(OpenCategory));
			StartCallContext(This->BackgroundMoveCallContext, GfMenuCallContextType_MainMenu, ContentsLayAcc);
			SetCallContextEventHandler(This->BackgroundMoveCallContext, ContentsLayAcc);
			RegisterFSLayerObj(GfMenuFullscreen::GetScreenLayerId(GfMenuFullscreenType_Main), ContentsLayAcc);
			SetInputSelectChecker(ContentsLayAcc, This);

			This->SelectIndex = NO_INDEX;
			This->PrevSelectIndex = NO_INDEX;
			This->SubmenuLayerId = 0;

			GfMenuObjOperationInfo::SetGuideText(GfMenuOperationGuideId(MNU_MainOrder_guide(This->ItemIds[OpenCategory])), GfMenuOperationInfoGuideType_MainMenu);

			if (This->bOpenCategory)
			{
				GfMenuObjOperationInfo::Open();

				SetInputActionEnable(This->RootAcc[LAY_close], ui::InputActionType_Cancel, false);
				MoveMainMenu(This->RootAcc, GfMainMenuMoveType_SetExpanded);
				SetDispGold(false);

				uint32 MenuConditionId = MNU_MainOrder_useCond(This->ItemIds[OpenCategory]);

				if (GfMenuObjUtil::CheckMenuCondition(MenuConditionId))
				{
					This->SubmenuLayerId = MNU_MainOrder_layer(This->ItemIds[OpenCategory]);

					ChangeFSLayer(This->RootAcc, 1, This->SubmenuLayerId, false);
					SendEvent(This->RootAcc[LAY_main], GfMenuObjEvent_MainMenuDispCursor(false));
					DisableInput(ContentsLayAcc);

					GfMenuObjOperationInfo::Remove(ContentsLayAcc);

					bOpenDirect = true;
				}
			}
			else
			{
				GfMenuObjOperationInfo::Open(This->RootAcc[LAY_close], ContentsLayAcc);

				MoveMainMenu(This->RootAcc, GfMainMenuMoveType_SetCollapsed);
			}

			break;
		}
		case ui::ObjEvent_Terminate::EventType:
		{
			TermCallContext(ContentsLayAcc);
			SetInputSelectChecker(ContentsLayAcc, nullptr);

			ContentsLayAcc.SetTerm();

			break;
		}
		case ui::ObjEvent_InputSelect::EventType:
		{
			const ui::ObjEvent_InputSelect& Event = InEvent.As<ui::ObjEvent_InputSelect>();

			This->Cursor->InputChange(Event.Index);

			ui::ObjAcc CursorImgAcc = ContentsLayAcc[IMG_contents_cursor];

			CursorImgAcc.SetDisp(true);
			CursorImgAcc.StartAnimation("loop");

			SendEvent(This->RootAcc[LAY_index], GfMenuObjEvent_MainMenuIndexSetItem(Event.Index));

			if (This->bAnySelect)
			{
				GfMainMenuBackgroundMoveParams MoveParams;

				MoveParams.Index = Event.Index;
				MoveParams.Count = This->ItemIds.GetSize();

				if (const GfMenuParams* MenuParams = GfMenuObjUtil::GetMenuParams())
				{
					MoveParams.Time = MenuParams->BackgroundMoveTime;
				}

				GfMenuObjMainMenuBackground::Move(ContentsLayAcc, MoveParams);

				ui::Name FlashImgName;

				if (Event.Index <= Event.PrevIndex)
				{
					if (Event.Index != 0 or Event.PrevIndex != This->ItemIds.GetSize() - 1)
					{
						FlashImgName = IMG_contents_input_l;
					}
					else
					{
						FlashImgName = IMG_contents_input_r;
					}
				}
				else
				{
					if (Event.PrevIndex != 0 or Event.Index != This->ItemIds.GetSize() - 1)
					{
						FlashImgName = IMG_contents_input_r;
					}
					else
					{
						FlashImgName = IMG_contents_input_l;
					}
				}

				ui::ObjAcc FlashImgAcc = ContentsLayAcc[FlashImgName];

				FlashImgAcc.SetColorAdd("black");

				StartControl(FlashImgAcc, GfMenuControlBuilder()
					.Duration(0.2f)
					.Curve(ui::CurveType_Triangle)
					.Brightness(1.0f));
			}

			if (Event.PrevIndex != NO_INDEX)
			{
				ContentsLayAcc[TXT_contents_item$(Event.PrevIndex)].SetColor("txt_main_title");

				GfMenuObjUtil::PlaySe(GfMenuSeId_Tab);
			}

			ContentsLayAcc[TXT_contents_item$(Event.Index)].SetColor("txt_main_select");

			if (Event.PrevIndex != NO_INDEX)
			{
				ui::ObjAcc PrevItemBgImgAcc = ContentsLayAcc[IMG_contents_item_bg$(Event.PrevIndex)];

				PrevItemBgImgAcc.SetDisp(true);
				PrevItemBgImgAcc.StartAnimation("idol");
			}

			ui::ObjAcc CurItemBgImgAcc = ContentsLayAcc[IMG_contents_item_bg$(Event.Index)];

			CurItemBgImgAcc.SetDisp(true);
			CurItemBgImgAcc.StartAnimation("loop");

			This->SelectIndex = Event.Index;
			This->PrevSelectIndex = Event.PrevIndex;
			This->SubmenuLayerId = 0;

			GfMenuObjOperationInfo::SetGuideText(GfMenuOperationGuideId(MNU_MainOrder_guide(This->ItemIds[Event.Index])), GfMenuOperationInfoGuideType_MainMenu);

			This->bAnySelect = true;

			break;
		}
		case ui::ObjEvent_InputAction::EventType:
		{
			const ui::ObjEvent_InputAction& Event = InEvent.As<ui::ObjEvent_InputAction>();

			if (Event.Action == ui::InputActionType_Confirm)
			{
				if (This->SelectIndex < (int32)This->ItemIds.GetSize())
				{
					uint32 ItemId = This->ItemIds[This->SelectIndex];

					if (ItemId == GfMainMenuItemId_SkipTravel and GfGameManager::IsBattleChallengeInstalled() and GfMenuObjUtil::IsInBattleChallengeMap())
					{
						GfMenuManager::OpenCommonWindow(GfMenuCommonWindowId_CannotUseFeatureInBattleChallenge);

						break;
					}

					if (ItemId == GfMainMenuItemId_QuitGame)
					{
						This->Sequence.Clear();
						This->Sequence.Call(&GfMenuObjMainMenu::SeqConfirmQuit);

						GfMenuObjUtil::PlaySeConfirm();

						break;
					}

					uint32 MenuConditionId = MNU_MainOrder_useCond(ItemId);

					if (GfMenuObjUtil::CheckMenuCondition(MenuConditionId))
					{
						This->SubmenuLayerId = MNU_MainOrder_layer(ItemId);

						ChangeFSLayer(This->RootAcc, 1, This->SubmenuLayerId, false);
						MoveMainMenu(This->RootAcc, GfMainMenuMoveType_Expand);
						SendEvent(This->RootAcc[LAY_main], GfMenuObjEvent_MainMenuDispCursor(false));
						DisableInput(ContentsLayAcc);
						SetCancelKeyEnable(false);

						GfMenuObjOperationInfo::Remove(ContentsLayAcc);
						GfMenuObjUtil::PlaySeConfirm();
					}
				}

				SetDispGold(false);
			}
			else if (Event.Action == ui::InputActionType_Action2)
			{
				SendEvent(ContentsLayAcc.SearchSibling(LAY_chr_change), GfMenuObjEvent_Open());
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

void GfMenuObjMainMenu::IndexListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc IndexLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			IndexLayAcc[LAY_title].SetDisp(false);
			IndexLayAcc[IMG_index_icon].SetImageIndex(0);
			IndexLayAcc.SetDisp(true);

			break;
		}
		case GfMenuObjEvent_MainMenuIndexSetItem::EventType:
		{
			const GfMenuObjEvent_MainMenuIndexSetItem& Event = InEvent.As<GfMenuObjEvent_MainMenuIndexSetItem>();

			uint32 ItemId = This->ItemIds[Event.Index];

			SendEvent(IndexLayAcc, GfMenuObjEvent_MainMenuIndexSetIndexText(MNU_MainOrder_subTitle(ItemId)));

			if (ItemId == GfMainMenuItemId_QuitGame)
			{
				ItemId = GfMainMenuItemId_System;
			}

			IndexLayAcc[IMG_index_icon].SetImageIndex(MNU_MainOrder_titleIcon(ItemId));

			break;
		}
		case GfMenuObjEvent_MainMenuIndexSetIndexText::EventType:
		{
			const GfMenuObjEvent_MainMenuIndexSetIndexText& Event = InEvent.As<GfMenuObjEvent_MainMenuIndexSetIndexText>();
			ui::ObjAcc TitleLayAcc = IndexLayAcc[LAY_title];

			if (Event.SubContentsId)
			{
				ui::Str TextStr;

				if (Event.SubContentsId == MNU_MainOrder_subTitle(GfMainMenuItemId_QuitGame))
				{
					TextStr.InitializeBdat(menu_pc_ms, GfMenuPcMsgId_MainMenuQuitGame);
				}
				else
				{
					TextStr.InitializeBdat(menu_sub_contents_ms, MNU_Msg_SubContents_name(Event.SubContentsId));
				}

				IndexLayAcc[TXT_index].SetText(TextStr);
				IndexLayAcc[TXT_index_shadow].SetText(TextStr);

				StartControl(TitleLayAcc, GfMenuControlBuilder()
					.Duration(0.3f)
					.Curve(ui::CurveType_Sin90)
					.FadeIn());

				TitleLayAcc.SetDisp(true);
			}
			else
			{
				TitleLayAcc.SetDisp(false);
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

void GfMenuObjMainMenu::CloseListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc CloseLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			DisableInput(CloseLayAcc);

			bCancelEnable = false;

			break;
		}
		case ui::ObjEvent_InputAction::EventType:
		{
			const ui::ObjEvent_InputAction& Event = InEvent.As<ui::ObjEvent_InputAction>();

			if (Event.Action == ui::InputActionType_Cancel)
			{
				if (bCancelEnable and not GfMenuManager::IsSwitchingFullscreen())
				{
					if (This->SubmenuLayerId)
					{
						ReturnFSLayer(CloseLayAcc, 1);
						Return();

						GfMenuObjUtil::PlaySeCancel();
					}
					else
					{
						SendEvent(This->RootAcc[LAY_main], GfMenuObjEvent_MainMenuClose());
						DisableInput(CloseLayAcc);
					}
				}
			}
			else if (Event.Action == ui::InputActionType_Close)
			{
				if (not GfMenuManager::IsSwitchingFullscreen())
				{
					SendEvent(This->RootAcc[LAY_main], GfMenuObjEvent_MainMenuClose());
					DisableInput(CloseLayAcc);
				}
			}

			break;
		}
		case GfMenuObjEvent_Open::EventType:
		{
			EnableInput(CloseLayAcc);

			bCancelEnable = true;

			break;
		}
		case GfMenuObjEvent_MainMenuDispCloseButton::EventType:
		{
			GfMenuObjOperationInfo::Open(CloseLayAcc);

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}

void GfMenuObjMainMenu::CharChangeListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc CharChangeLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			CharChangeInitDriver(This->RootAcc, This->CharChangeDriverList);
			CharChangeInitBlade(This->RootAcc, This->CharChangeBladeList);

			CharChangeLayAcc.SetDisp(false);

			DisableInput(CharChangeLayAcc);

			bOpen = false;
			OpenMode = GfMainMenuCharChangeMode(-1);
			OpenCount = 0;

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (Event.Param == 1)
			{
				if (OpenMode == GfMainMenuCharChangeMode_Driver)
				{
					ResetInputSelect(CharChangeLayAcc);
					SetupInputSelect(CharChangeLayAcc, This->CharChangeDriverList);
				}
				else
				{
					ResetInputSelect(CharChangeLayAcc);
					SetupInputSelect(CharChangeLayAcc, This->CharChangeBladeList);
				}

				if (This->CharChangeInputListenerObjHandle)
				{
					EnableInput(CharChangeLayAcc);
				}
				else
				{
					DisableInput(CharChangeLayAcc);
				}
			}
			else if (Event.Param == 2)
			{
				TermCallContext(CharChangeLayAcc);

				CharChangeLayAcc.SetDisp(false);
			}
			else if (Event.Param == 3)
			{
				SendEvent(CharChangeLayAcc, GfMenuObjEvent_MainMenuCharChangePlace());
			}

			break;
		}
		case ui::ObjEvent_InputSelect::EventType:
		{
			const ui::ObjEvent_InputSelect& Event = InEvent.As<ui::ObjEvent_InputSelect>();

			GfMainMenuCharChangeParams CharChangeParams;

			CharChangeParams.Mode = OpenMode;
			CharChangeParams.InputListenerObjHandle = This->CharChangeInputListenerObjHandle;
			CharChangeParams.DriverList = This->CharChangeDriverList;
			CharChangeParams.BladeList = This->CharChangeBladeList;

			CharChangeInputSub(CharChangeLayAcc, CharChangeParams, Event.Index);

			if (Event.PrevIndex != NO_INDEX and Event.Index != Event.PrevIndex)
			{
				GfMenuObjUtil::PlaySeTab();
			}

			break;
		}
		case GfMenuObjEvent_MainMenuCharChangeOpen::EventType:
		{
			const GfMenuObjEvent_MainMenuCharChangeOpen& Event = InEvent.As<GfMenuObjEvent_MainMenuCharChangeOpen>();

			This->CharChangeInputListenerObjHandle = Event.InputListenerObjHandle;

			GfMainMenuCharChangeParams CharChangeParams;

			CharChangeParams.Mode = Event.Mode;

			if (Event.Mode == GfMainMenuCharChangeMode_DriverIncludeGuest)
			{
				CharChangeParams.Mode = GfMainMenuCharChangeMode_Driver;
				CharChangeParams.bExcludeTemp = false;
			}

			CharChangeParams.bRefresh = Event.bRefresh;
			CharChangeParams.PrevMode = OpenMode;
			CharChangeParams.PrevCount = OpenCount;
			CharChangeParams.bPrevOpen = bOpen;
			CharChangeParams.InputListenerObjHandle = This->CharChangeInputListenerObjHandle;
			CharChangeParams.DriverList = This->CharChangeDriverList;
			CharChangeParams.BladeList = This->CharChangeBladeList;
			CharChangeParams.DriverId = GfMenuReference::GetDriver(0);

			uint32 Count = 0;

			if (CharChangeOpenSub(CharChangeLayAcc, CharChangeParams, Count))
			{
				OpenMode = CharChangeParams.Mode;
				OpenCount = Count;
				bOpen = true;
			}

			break;
		}
		case GfMenuObjEvent_Close::EventType:
		{
			GfMainMenuCharChangeParams CharChangeParams;

			CharChangeParams.Mode = OpenMode;

			CharChangeCloseSub(CharChangeLayAcc, CharChangeParams);

			bOpen = false;

			break;
		}
		case GfMenuObjEvent_MainMenuCharChangeDisable::EventType:
		{
			This->CharChangeInputListenerObjHandle = ui::ObjHandle();

			break;
		}
		case GfMenuObjEvent_MainMenuCharChangePlace::EventType:
		{
			GfMainMenuCharChangeParams CharChangeParams;

			CharChangeParams.Mode = OpenMode;
			CharChangeParams.DriverList = This->CharChangeDriverList;
			CharChangeParams.BladeList = This->CharChangeBladeList;

			CharChangePlaceSub(CharChangeLayAcc, CharChangeParams);

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}
