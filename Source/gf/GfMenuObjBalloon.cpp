#include "GfMenuObjBalloon.h"

#include "GfBdat_FLD_AddItem.h"
#include "GfBdat_ITM_CrystalList.h"
#include "GfDataBlade.h"
#include "GfDataDriver.h"
#include "GfDataHana.h"
#include "GfDataObjAcc.h"
#include "GfDataUtil.h"
#include "GfGameParty.h"
#include "GfGameUtil.h"
#include "GfItemUtil.h"
#include "GfMenuCallManager.h"
#include "GfMenuCharDataAdapter.h"
#include "GfMenuGameAdapter.h"
#include "GfMenuItemAdapter.h"
#include "GfMenuManager.h"
#include "GfMenuObjFade.h"
#include "GfMenuObjOperationInfo.h"
#include "GfMenuObjUtil.h"
#include "GfMenuPositionAdapter.h"
#include "GfMenuReference.h"
#include "GfMenuReferenceItem.h"
#include "GfObjAcc.h"
#include "GfReqCommand.h"
#include "GfReqManager.h"
#include "GfSmallComAddItem.h"
#include "GfSmallComAddMoney.h"
#include "UIO_mnu002_balloon.h"

#include "bdat/Sheet.h"

#include "ui/InputManager.h"
#include "ui/ObjAcc.h"
#include "ui/ObjPluginFit.h"
#include "ui/ObjPluginPosition.h"
#include "ui/ObjPluginSync.h"
#include "ui/SelectObjList.h"
#include "ui/Str.h"
#include "ui/TagParser.h"
#include "ui/Util.h"

#ifdef SWITCH2_EDITION
static constexpr uint16 NAME_BORDER_REDUCTION = 40;
#else
static constexpr uint16 NAME_BORDER_REDUCTION = 0;
#endif

void GfMenuObjBalloon::OpenEventTalk(GfMenuCallContext* InCallContext, const GfMenuBalloonEventTalkParams& InParams)
{
	if (InCallContext->GetState() != GfMenuCallContextState_Inactive)
	{
		return;
	}

	ui::ObjAcc BalloonRootLayAcc(GetAttachedObj(GfMenuCallContextType_BalloonEventTalk));
	ui::ObjAcc BalloonLayAcc(BalloonRootLayAcc.DuplicateChild(LAY_ev_talk));

	if (not BalloonLayAcc)
	{
		return;
	}

	if (GfMenuPositionAdapter* Adapter = GfMenuPositionAdapter::Create(BalloonLayAcc[LAY_ev_talk_main], InParams.TalkerObjHandle, &InParams.TalkerOffset))
	{
		Adapter->SetPositionOffsetMode(ui::ObjPositionOffsetMode_Bottom);
		Adapter->SetScreenOffset(mm::Vec2i16(32, -32));
		Adapter->SetPositionScreenAdjustSizeOffset(mm::Vec2i16(-64, -32));
		Adapter->SetPositionScreenAdjust(true);
		Adapter->SetPositionRenderWorld(false);
	}

	GfMenuPositionAdapter::CreateOffset(BalloonLayAcc[LAY_ev_talk_arrow], InParams.TalkerObjHandle, &InParams.TalkerOffset, mm::Vec2i16(96, 0));
	GfMenuObjUtil::CreateDockPlugin(BalloonLayAcc[LAY_ev_talk_arrow], BalloonLayAcc[LAY_ev_talk_main], ui::ObjDockMode_Bottom, ui::ObjDockOffsetMode_Center, mm::Vec2i16(0, -35));
	GfMenuObjUtil::CreateSyncPlugin(BalloonLayAcc[LAY_ev_talk_arrow_sh], BalloonLayAcc[LAY_ev_talk_arrow], ui::ObjSyncFlag_AllCenter);

	for (uint32 i = 0; i < GfMenuBalloonFeeling_COUNT; ++i)
	{
		GfMenuObjUtil::CreateFitPlugin(BalloonLayAcc[IMG_ev_talk_win$(i)], BalloonLayAcc[LAY_ev_talk_msg], ui::ObjFitFlag_Additive, mm::Vec2i16::Zero, mm::Vec2i16(450, 0));
	}

	GfMenuObjUtil::CreateDockPlugin(BalloonLayAcc[IMG_ev_talk_cursor], BalloonLayAcc[LAY_ev_talk_msg], ui::ObjDockMode_Bottom);
	GfMenuObjUtil::CreateFitPlugin(BalloonLayAcc[IMG_ev_talk_name_base], BalloonLayAcc[TXT_ev_talk_name], ui::ObjFitFlag_Additive | ui::ObjFitFlag_KeepHeight, mm::Vec2i16::Zero, mm::Vec2i16::Zero, mm::Vec2i16::Zero, NAME_BORDER_REDUCTION);
	GfMenuObjUtil::CreateDockPlugin(BalloonLayAcc[LAY_ev_talk_name], BalloonLayAcc[LAY_ev_talk_win], ui::ObjDockMode_LeftTop, ui::ObjDockOffsetMode_Center, BalloonLayAcc[LAY_ev_talk_name].GetSize(false));

	GfMenuStrHandle TextStrHandle;
	GfMenuStrHandle TalkerNameStrHandle;

	if (InParams.TalkerName)
	{
		TalkerNameStrHandle = RegisterString(InParams.TalkerName);

		if (GfGameParty::GetPartyIndex(InParams.TalkerObjHandle) == NO_INDEX)
		{
			BalloonLayAcc[IMG_ev_talk_name_base].SetColorMul("green");
		}
	}

	if (InParams.Text)
	{
		TextStrHandle = RegisterString(InParams.Text);
	}

	SendEvent(BalloonRootLayAcc, GfMenuObjEvent_BalloonOpen(TextStrHandle, TalkerNameStrHandle, BalloonLayAcc.GetDuplicateIndex()));
	StartCallContext(InCallContext, GfMenuCallContextType_BalloonEventTalk, BalloonLayAcc);
}

void GfMenuObjBalloon::NextEventTalk(GfMenuCallContext* InCallContext, const GfMenuBalloonEventTalkNextParams& InParams)
{
	if (not InCallContext->IsActive())
	{
		return;
	}

	if (not mm::OneOf(InCallContext->GetType(), GfMenuCallContextType_BalloonEventTalk, GfMenuCallContextType_BalloonEventTalkNext))
	{
		InCallContext->Abort();

		return;
	}

	ui::ObjHandle BalloonRootLayHandle = GetAttachedObj(GfMenuCallContextType_BalloonEventTalk);

	if (ui::ObjAcc BalloonLayAcc = ui::ObjAcc(InCallContext->GetObjHandle()))
	{
		InCallContext->CallNext(GfMenuCallContextType_BalloonEventTalkNext);

		GfMenuStrHandle TextStrHandle = RegisterString(ui::Str(InParams.TextSheet, InParams.TextId));

		SendEvent(BalloonRootLayHandle, GfMenuObjEvent_BalloonNext(TextStrHandle, BalloonLayAcc.GetDuplicateIndex()));
	}
}

void GfMenuObjBalloon::OpenEventSelect(GfMenuCallContext* InCallContext, const GfMenuBalloonEventSelectParams& InParams)
{
	if (InCallContext->GetState() != GfMenuCallContextState_Inactive)
	{
		return;
	}

	if (InParams.ItemTexts.IsEmpty())
	{
		InCallContext->Abort();

		return;
	}

	ui::ObjAcc BalloonRootLayAcc(GetAttachedObj(GfMenuCallContextType_BalloonEventSelect));
	ui::ObjAcc BalloonLayAcc(BalloonRootLayAcc.DuplicateChild(LAY_ev_select));

	if (not BalloonLayAcc)
	{
		return;
	}

	if (GfMenuPositionAdapter* Adapter = GfMenuPositionAdapter::Create(BalloonLayAcc[LAY_ev_select_main], InParams.TalkerObjHandle, &InParams.TalkerOffset))
	{
		Adapter->SetPositionOffsetMode(ui::ObjPositionOffsetMode_Bottom);
		Adapter->SetScreenOffset(mm::Vec2i16(32, 0));
		Adapter->SetPositionScreenAdjustSizeOffset(mm::Vec2i16(-64, -32));
		Adapter->SetPositionScreenAdjust(true);
		Adapter->SetPositionRenderWorld(false);
	}

	GfMenuPositionAdapter::CreateOffset(BalloonLayAcc[LAY_ev_select_arrow], InParams.TalkerObjHandle, &InParams.TalkerOffset, mm::Vec2i16(96, 0));

	GfMenuObjUtil::CreateDockPlugin(BalloonLayAcc[LAY_ev_select_arrow], BalloonLayAcc[LAY_ev_select_main], ui::ObjDockMode_Bottom, ui::ObjDockOffsetMode_Center, mm::Vec2i16(0, -34));
	GfMenuObjUtil::CreateSyncPlugin(BalloonLayAcc[LAY_ev_select_arrow_sh], BalloonLayAcc[LAY_ev_select_arrow], ui::ObjSyncFlag_AllCenter);
	GfMenuObjUtil::CreateFitPlugin(BalloonLayAcc[IMG_ev_select_win], BalloonLayAcc[LAY_ev_select_msg], ui::ObjFitFlag_Additive, mm::Vec2i16(16), mm::Vec2i16(350, 0));
	GfMenuObjUtil::CreateFitPlugin(BalloonLayAcc[IMG_ev_select_name_base], BalloonLayAcc[TXT_ev_select_name], ui::ObjFitFlag_Additive | ui::ObjFitFlag_KeepHeight, mm::Vec2i16::Zero, mm::Vec2i16::Zero, mm::Vec2i16::Zero, NAME_BORDER_REDUCTION);
	GfMenuObjUtil::CreateDockPlugin(BalloonLayAcc[LAY_ev_select_name], BalloonLayAcc[IMG_ev_select_win], ui::ObjDockMode_LeftTop, ui::ObjDockOffsetMode_Center, BalloonLayAcc[LAY_ev_select_name].GetSize(false));

	GfMenuStrHandle TextStrHandle;
	GfMenuStrHandle TalkerNameStrHandle;

	if (InParams.TalkerName)
	{
		TalkerNameStrHandle = RegisterString(InParams.TalkerName);
	}

	if (InParams.Text)
	{
		TextStrHandle = RegisterString(InParams.Text);
	}

	GfMenuStringLinker& StringLinker = GfMenuCallManager::Get().GetStringLinker();

	for (uint32 i = 0; i < InParams.ItemTexts.GetSize(); ++i)
	{
		StringLinker.AddSelectString(InParams.ItemTexts[i]);
	}

	SendEvent(BalloonRootLayAcc, GfMenuObjEvent_BalloonOpen(TextStrHandle, TalkerNameStrHandle, BalloonLayAcc.GetDuplicateIndex()));
	StartCallContext(InCallContext, GfMenuCallContextType_BalloonEventSelect, BalloonLayAcc);
}

void GfMenuObjBalloon::OpenEventSelectBox(GfMenuCallContext* InCallContext, const GfMenuBalloonEventSelectBoxParams& InParams)
{
	if (InCallContext->GetState() != GfMenuCallContextState_Inactive)
	{
		return;
	}

	if (InParams.ItemTexts.IsEmpty())
	{
		InCallContext->Abort();

		return;
	}

	ui::ObjAcc BalloonLayAcc(GetAttachedObj(GfMenuCallContextType_BalloonEventSelectBox));
	GfMenuStrHandle TextStrHandle = RegisterString(InParams.Text);

	GfMenuStringLinker& StringLinker = GfMenuCallManager::Get().GetStringLinker();

	for (uint32 i = 0; i < InParams.ItemTexts.GetSize(); ++i)
	{
		StringLinker.AddSelectString(InParams.ItemTexts[i]);
	}

	StartCallContext(InCallContext, GfMenuCallContextType_BalloonEventSelectBox, BalloonLayAcc);
	SendEvent(BalloonLayAcc, GfMenuObjEvent_BalloonOpenBox(TextStrHandle));

	BalloonLayAcc.SetSuspend(false);
}

void GfMenuObjBalloon::OpenEventSelectMoney(GfMenuCallContext* InCallContext, const GfMenuBalloonEventSelectMoneyExpParams& InParams)
{
	if (InCallContext->GetState() != GfMenuCallContextState_Inactive or InParams.Amounts.IsEmpty())
	{
		return;
	}

	ui::ObjAcc BalloonLayAcc(GetAttachedObj(GfMenuCallContextType_BalloonEventSelectMoneyExp));

	StartCallContext(InCallContext, GfMenuCallContextType_BalloonEventSelectMoneyExp, BalloonLayAcc);
	SendEvent(BalloonLayAcc, GfMenuObjEvent_BalloonOpenMoneyExp(mm::New<GfMenuBalloonEventSelectMoneyExpParams>(MM_TAG_ALLOC(GfMem_Program), InParams), true));

	BalloonLayAcc.SetSuspend(false);
}

void GfMenuObjBalloon::OpenEventSelectExp(GfMenuCallContext* InCallContext, const GfMenuBalloonEventSelectMoneyExpParams& InParams)
{
	if (InCallContext->GetState() != GfMenuCallContextState_Inactive)
	{
		return;
	}

	if (InParams.Amounts.IsEmpty())
	{
		InCallContext->Abort();

		return;
	}

	ui::ObjAcc BalloonLayAcc(GetAttachedObj(GfMenuCallContextType_BalloonEventSelectMoneyExp));

	StartCallContext(InCallContext, GfMenuCallContextType_BalloonEventSelectMoneyExp, BalloonLayAcc);
	SendEvent(BalloonLayAcc, GfMenuObjEvent_BalloonOpenMoneyExp(mm::New<GfMenuBalloonEventSelectMoneyExpParams>(MM_TAG_ALLOC(GfMem_Program), InParams), false));

	BalloonLayAcc.SetSuspend(false);
}

void GfMenuObjBalloon::OpenGetItem(GfMenuCallContext* InCallContext, uint32 InAddItemId)
{
	if (InCallContext->GetState() != GfMenuCallContextState_Inactive)
	{
		return;
	}

	if (not FLD_AddItem->IsValidRowId(InAddItemId))
	{
		InCallContext->Abort();

		return;
	}

	uint32 AddItemCount = 0;

	for (uint32 i = 0; i < 3; ++i)
	{
		uint32 ItemId = FLD_AddItem_ItemID(InAddItemId, i);

		if (not ItemId)
		{
			continue;
		}

		int32 ItemCount = FLD_AddItem_ItemNumber(InAddItemId, i);

		if (ItemCount < 0)
		{
			GfSmallComAddItem::Create(ItemId, ItemCount);
		}
		else if (GfItemUtil::GetType(ItemId) == GfItemType_CoreCrystal)
		{
			if (uint32 BladeId = ITM_CrystalList_BladeID(ItemId))
			{
				if (GfItemUtil::GetBoxItemCount(ItemId) != 0 or (BladeId != GfBladeId_Suzaku and GfDataBlade::IsAttachedParty(BladeId)))
				{
					continue;
				}
			}
		}

		AddItemCount++;
	}

	if (AddItemCount == 0)
	{
		InCallContext->Abort();

		return;
	}

	ui::ObjAcc BalloonLayAcc(GetAttachedObj(GfMenuCallContextType_BalloonEventSelectItem));

	SendEvent(BalloonLayAcc, GfMenuObjEvent_BalloonOpenItem(InAddItemId));
	StartCallContext(InCallContext, GfMenuCallContextType_BalloonEventSelectItem, BalloonLayAcc);

	BalloonLayAcc.SetSuspend(false);
}

void GfMenuObjBalloon::OpenAutoTalk(GfMenuCallContext* InCallContext, const GfMenuBalloonAutoTalkParams& InParams)
{
	if (InCallContext->GetState() != GfMenuCallContextState_Inactive)
	{
		return;
	}

	ui::ObjAcc BalloonRootLayAcc(GetAttachedObj(GfMenuCallContextType_BalloonAutoTalk));
	ui::ObjAcc BalloonLayAcc(BalloonRootLayAcc.DuplicateChild(LAY_auto_talk));

	if (not BalloonLayAcc)
	{
		return;
	}

	GfMenuPositionAdapter* Adapter = GfMenuPositionAdapter::Create(BalloonLayAcc[LAY_auto_talk_main], InParams.TalkerObjHandle, &InParams.TalkerOffset);

	Adapter->SetPositionOffsetMode(ui::ObjPositionOffsetMode_Bottom);
	Adapter->SetScreenOffset(mm::Vec2i16(32, 0));

	GfMenuObjUtil::CreateFitPlugin(BalloonLayAcc[IMG_auto_talk_win], BalloonLayAcc[LAY_auto_talk_msg], ui::ObjFitFlag_Additive, mm::Vec2i16(16, 16), mm::Vec2i16(350, 0));
	GfMenuObjUtil::CreateDockPlugin(BalloonLayAcc[IMG_auto_talk_arrow], BalloonLayAcc[IMG_auto_talk_win], ui::ObjDockMode_Bottom, ui::ObjDockOffsetMode_Center, mm::Vec2i16(0, -32));

	GfMenuStrHandle TextStrHandle;

	if (InParams.TextSheet and InParams.TextId)
	{
		TextStrHandle = RegisterString(ui::Str(InParams.TextSheet, InParams.TextId));
	}

	SendEvent(BalloonRootLayAcc, GfMenuObjEvent_BalloonOpen(TextStrHandle, GfMenuStrHandle(), BalloonLayAcc.GetDuplicateIndex()));
	StartCallContext(InCallContext, GfMenuCallContextType_BalloonAutoTalk, BalloonLayAcc);
}

void GfMenuObjBalloon::Close(GfMenuCallContext* InCallContext, bool bInFadeOut)
{
	if (not InCallContext->IsActive() or InCallContext->IsTerm())
	{
		return;
	}

	ui::ObjHandle LayHandle;

	switch (InCallContext->GetType())
	{
		case GfMenuCallContextType_BalloonEventTalk:
		case GfMenuCallContextType_BalloonEventTalkNext:
			LayHandle = GetAttachedObj(GfMenuCallContextType_BalloonEventTalk);
			break;
		case GfMenuCallContextType_BalloonEventSelect:
			LayHandle = GetAttachedObj(GfMenuCallContextType_BalloonEventSelect);
			break;
		case GfMenuCallContextType_BalloonAutoTalk:
			LayHandle = GetAttachedObj(GfMenuCallContextType_BalloonAutoTalk);
			break;
		case GfMenuCallContextType_BalloonEventSelectBox:
			LayHandle = GetAttachedObj(GfMenuCallContextType_BalloonEventSelectBox);
			break;
		case GfMenuCallContextType_BalloonEventSelectMoneyExp:
			LayHandle = GetAttachedObj(GfMenuCallContextType_BalloonEventSelectMoneyExp);
			break;
		case GfMenuCallContextType_BalloonEventSelectItem:
			LayHandle = GetAttachedObj(GfMenuCallContextType_BalloonEventSelectItem);
			break;
	}

	if (ui::ObjAcc BalloonLayAcc = ui::ObjAcc(InCallContext->GetObjHandle()))
	{
		InCallContext->CallNext(GfMenuCallContextType_BalloonEventClose);

		SendEvent(LayHandle, GfMenuObjEvent_BalloonClose(bInFadeOut, BalloonLayAcc.GetDuplicateIndex()));
	}
}

void GfMenuObjBalloon::SetupEventTalk(ui::ObjAcc InBalloonLayAcc, GfMenuStrHandle InTextStrHandle, GfMenuStrHandle InTalkerNameStrHandle)
{
	GfMenuBalloonFeeling Feeling = GfMenuBalloonFeeling_Normal;

	if (InTextStrHandle)
	{
		Feeling = GetFeeling(GetString(InTextStrHandle));

		SetText(InBalloonLayAcc[TXT_ev_talk_msg], InTextStrHandle);
	}

	InBalloonLayAcc[LAY_ev_talk_msg].UpdateLayoutSize();

	if (InTalkerNameStrHandle)
	{
		SetText(InBalloonLayAcc[TXT_ev_talk_name], InTalkerNameStrHandle);
	}

	for (uint32 i = 0; i < GfMenuBalloonFeeling_COUNT; ++i)
	{
		InBalloonLayAcc[IMG_ev_talk_win$(i)].SetDisp(i == Feeling);
		InBalloonLayAcc[IMG_ev_talk_arrow$(i)].SetDisp(i == Feeling);
		InBalloonLayAcc[IMG_ev_talk_arrow_sh$(i)].SetDisp(i == Feeling);
	}

	InBalloonLayAcc[IMG_ev_talk_cursor].SetColorMul(mm::Col3::FromRGB(144, 150, 178));
}

void GfMenuObjBalloon::SetupEventSelect(ui::ObjAcc InBalloonLayAcc, GfMenuStrHandle InTitleStrHandle, GfMenuStrHandle InTalkerNameStrHandle)
{
	if (InTitleStrHandle)
	{
		SetText(InBalloonLayAcc[TXT_ev_select_msg_title], InTitleStrHandle);
	}

	if (InTalkerNameStrHandle)
	{
		SetText(InBalloonLayAcc[TXT_ev_select_name], InTalkerNameStrHandle);
	}

	GfMenuStringLinker& StringLinker = GfMenuCallManager::Get().GetStringLinker();

	for (uint32 i = 0; i < 2; ++i)
	{
		if (ui::ObjAcc SelectTxtAcc = InBalloonLayAcc[TXT_ev_select_msg$(i)])
		{
			bool bDisp = i < StringLinker.GetSelectStringCount();

			if (bDisp)
			{
				SelectTxtAcc.SetText(StringLinker.GetSelectString(i));
			}

			InBalloonLayAcc[LAY_ev_select_msg$(i)].SetDisp(bDisp);
		}
	}

	StringLinker.ClearSelectStrings();
}

GfMenuBalloonFeeling GfMenuObjBalloon::GetFeeling(const ui::Str& InText)
{
	const char* FeelingStr = ui::TagParser::Get().ParseTagProperty(InText.GetStr(), "ML:Feeling", "kind");

	if (FeelingStr)
	{
		if (mm::String::Equals(FeelingStr, "Normal"))
		{
			return GfMenuBalloonFeeling_Normal;
		}

		if (mm::String::Equals(FeelingStr, "Anger"))
		{
			return GfMenuBalloonFeeling_Anger;
		}

		if (mm::String::Equals(FeelingStr, "Think"))
		{
			return GfMenuBalloonFeeling_Think;
		}
	}

	return GfMenuBalloonFeeling_Normal;
}

GfMenuObjBalloon::GfMenuObjBalloon(ui::ObjHandle InRootHandle)
	: GfMenuObj(InRootHandle)
	, Sequence(this)
{
}

GfMenuObjBalloon::~GfMenuObjBalloon()
{
}

void GfMenuObjBalloon::Initialize()
{
	ui::ObjHandle EventTalkRootLayHandle = RootAcc[LAY_ev_talk_root];

	if (ui::Util::IsValidObj(EventTalkRootLayHandle))
	{
		CreateListener<EventTalkListener>(this, EventTalkRootLayHandle);

		AttachExternalCall(GfMenuCallContextType_BalloonEventTalk, EventTalkRootLayHandle);
	}

	ui::ObjHandle AutoTalkRootLayHandle = RootAcc[LAY_auto_talk_root];

	if (ui::Util::IsValidObj(AutoTalkRootLayHandle))
	{
		CreateListener<AutoTalkListener>(this, AutoTalkRootLayHandle);

		AttachExternalCall(GfMenuCallContextType_BalloonAutoTalk, AutoTalkRootLayHandle);
	}

	if (ui::ObjAcc EventSelectRootLayAcc = RootAcc[LAY_ev_select_root])
	{
		CreateListener<EventSelectListener>(this, EventSelectRootLayAcc);
		AttachExternalCall(GfMenuCallContextType_BalloonEventSelect, EventSelectRootLayAcc);
	}

	if (ui::ObjAcc SelectLayAcc = RootAcc[LAY_select])
	{
		AttachExternalCall(GfMenuCallContextType_BalloonEventSelectBox, SelectLayAcc);

		BoxObjList <<= ui::SelectObjList::Create(MM_TAG_CALL(), GfMem_Program);
		BoxObjList->PickupObj(SelectLayAcc, LAY_sel_item$);

		GfMenuObjUtil::CreateFitPlugin(SelectLayAcc[IMG_select_item_bg], SelectLayAcc[LAY_sel_item], ui::ObjFitFlag_KeepWidth, mm::Vec2i16(0, 28));
		GfMenuObjUtil::CreateDockPlugin(SelectLayAcc[IMG_select_item_line_down], SelectLayAcc[IMG_select_item_bg], ui::ObjDockMode_Bottom, ui::ObjDockOffsetMode_Center, mm::Vec2i16(0, -23));

		CreateListener<SelectBoxListener>(this, SelectLayAcc);
	}

	if (ui::ObjAcc SelectMoneyLayAcc = RootAcc[LAY_select_money])
	{
		AttachExternalCall(GfMenuCallContextType_BalloonEventSelectMoneyExp, SelectMoneyLayAcc);

		MoneyExpObjList <<= ui::SelectObjList::Create(MM_TAG_CALL(), GfMem_Program);
		MoneyExpObjList->PickupObj(SelectMoneyLayAcc, LAY_sel_money_item$);

		GfMenuObjUtil::CreateFitPlugin(SelectMoneyLayAcc[IMG_select_money_win], SelectMoneyLayAcc[LAY_select_money_list], ui::ObjFitFlag_KeepWidth, mm::Vec2i16(0, 28));
		GfMenuObjUtil::CreateDockPlugin(SelectMoneyLayAcc[IMG_select_menu_line_down], SelectMoneyLayAcc[IMG_select_money_win], ui::ObjDockMode_Bottom, ui::ObjDockOffsetMode_Center, mm::Vec2i16(0, -23));
		GfMenuGameAdapter::Create(SelectMoneyLayAcc[TXT_select_money_info_num], GfMenuGameAdapterMode_Num_Money, true);
		GfMenuCharDataAdapter::CreateFromReferenceDriver(SelectMoneyLayAcc[TXT_select_money_exp_num], GfMenuCharDataAdapterMode_Num_DriverExpBonus, 0, true);

		CreateListener<SelectMoneyExpListener>(this, SelectMoneyLayAcc);
	}

	ui::ObjAcc GetItemLayAcc = RootAcc[LAY_get_item];

	AttachExternalCall(GfMenuCallContextType_BalloonEventSelectItem, GetItemLayAcc);
	CreateListener<GetItemListener>(this, GetItemLayAcc);

	for (uint32 i = 0; i < 3; ++i)
	{
		GetItemRef[i] <<= GfMenuReferenceItem::Create(MM_TAG_CALL());

		GfMenuItemAdapter::CreateFromReference(GetItemLayAcc[TXT_get_item_name$(i)], GfMenuItemAdapterMode_Text_Name, GetItemRef[i], false);
		GfMenuItemAdapter::CreateFromReference(GetItemLayAcc[IMG_get_item_icon$(i)], GfMenuItemAdapterMode_Img_IconAll, GetItemRef[i], false);
		GfMenuItemAdapter::CreateFromReference(GetItemLayAcc[TXT_get_item_num$(i)], GfMenuItemAdapterMode_Num_Count, GetItemRef[i], false);
	}

	GfMenuObjUtil::CreateFitPlugin(GetItemLayAcc[IMG_get_item_win], GetItemLayAcc[LAY_get_item_win], ui::ObjFitFlag_KeepWidth, mm::Vec2i16(0, 48));

	RootAcc.SetTerm();

	RootAcc[LAY_ev_talk_main].SetScaleAnchor(ui::ObjScaleAnchor_Position);
	RootAcc[LAY_ev_talk_arrow].SetScaleAnchor(ui::ObjScaleAnchor_Position);
	RootAcc[LAY_ev_talk_arrow_sh].SetScaleAnchor(ui::ObjScaleAnchor_Position);
	RootAcc[LAY_auto_talk_main].SetScaleAnchor(ui::ObjScaleAnchor_Position);
	RootAcc[LAY_ev_select_main].SetScaleAnchor(ui::ObjScaleAnchor_Position);
	RootAcc[LAY_ev_select_arrow].SetScaleAnchor(ui::ObjScaleAnchor_Position);
	RootAcc[LAY_ev_select_arrow_sh].SetScaleAnchor(ui::ObjScaleAnchor_Position);

	GfMenuObj::Initialize();
}

void GfMenuObjBalloon::Update()
{
	Sequence.Update();
}

bool GfMenuObjBalloon::CanGetReward() const
{
	if (RewardAddItemId)
	{
		for (uint32 i = 0; i < 3; ++i)
		{
			uint32 ItemId = FLD_AddItem_ItemID(RewardAddItemId, i);
			uint32 ItemCount = FLD_AddItem_ItemNumber(RewardAddItemId, i);

			if (ItemCount > GfItemUtil::GetBoxItemFree(ItemId))
			{
				return false;
			}
		}
	}

	if (RewardCrystal != 0)
	{
		if (GfDataHana::GetCrystal() + RewardCrystal > GF_ETHER_CRYSTAL_MAX)
		{
			return false;
		}
	}

	return true;
}

bool GfMenuObjBalloon::SeqSave()
{
	SaveReqHandle = GfReqCommand::ReqSaveForLastGame();

	GfMenuObjFade::DispSaving(true, 0);

	return true;
}

bool GfMenuObjBalloon::SeqSaveWait()
{
	if (GfReqManager::IsValid(SaveReqHandle))
	{
		return false;
	}

	GfMenuObjFade::DispSaving(false, 0);

	SaveReqHandle = GfReqHandle();

	AddResultCallContext(RootAcc[LAY_select], 2);

	return true;
}

void GfMenuObjBalloon::EventTalkListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc BalloonRootLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			LastObjHandle = ui::ObjHandle();

			DisableInput(BalloonRootLayAcc);

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (Event.Param == 1)
			{
				if (ui::ObjAcc BalloonLayAcc = ui::ObjAcc(LastObjHandle))
				{
					ReleaseTimer(BalloonRootLayAcc);
					RegisterTimer(BalloonRootLayAcc, BalloonLayAcc.GetDuplicateIndex(), 0.5f, true);
					EnableInput(BalloonRootLayAcc);
				}
			}

			break;
		}
		case ui::ObjEvent_InputAction::EventType:
		{
			const ui::ObjEvent_InputAction& Event = InEvent.As<ui::ObjEvent_InputAction>();

			if (Event.Action == ui::InputActionType_Confirm)
			{
				if (ui::ObjAcc BalloonLayAcc = ui::ObjAcc(LastObjHandle))
				{
					AddResultCallContext(BalloonLayAcc, 1);
					ReleaseTimer(BalloonRootLayAcc);

					BalloonLayAcc[IMG_ev_talk_cursor].SetDisp(true);

					DisableInput(BalloonRootLayAcc);
				}
			}

			break;
		}
		case ui::ObjEvent_Timer::EventType:
		{
			const ui::ObjEvent_Timer& Event = InEvent.As<ui::ObjEvent_Timer>();

			if (ui::ObjAcc BalloonLayAcc = ui::ObjAcc(LastObjHandle))
			{
				BalloonLayAcc[IMG_ev_talk_cursor].SetDisp(mm::Math::Odd(Event.RepeatCount));

				if (ui::InputHandle InputHandle = ui::InputManager::Get().SearchInputHandle(BalloonRootLayAcc))
				{
					if (not ui::InputManager::Get().IsEnableInput(InputHandle))
					{
						InputFrameCounter++;

						if (InputFrameCounter > 4)
						{
							AddResultCallContext(BalloonLayAcc, 1);
						}
						else if (InputFrameCounter > 3)
						{
							EnableInput(BalloonRootLayAcc);
						}
					}
				}
			}

			break;
		}
		case GfMenuObjEvent_BalloonOpen::EventType:
		{
			const GfMenuObjEvent_BalloonOpen& Event = InEvent.As<GfMenuObjEvent_BalloonOpen>();

			if (ui::ObjAcc BalloonLayAcc = ui::ObjAcc(BalloonRootLayAcc.SearchDuplicatedChild(LAY_ev_talk, Event.DuplicateIndex)))
			{
				SetupEventTalk(BalloonLayAcc, Event.TextStrHandle, Event.TalkerNameStrHandle);
				StartControl(BalloonLayAcc, GfMenuControlBuilder()
					.Motion("cmn_fade_emotion", "fade_in")
					.EventObj(BalloonRootLayAcc)
					.EventParam(1));
				DisableInput(BalloonRootLayAcc);

				GfMenuObjUtil::PlaySe(GfMenuSeId_ZoomIn);

				LastObjHandle = BalloonLayAcc.GetHandle();
			}

			break;
		}
		case GfMenuObjEvent_BalloonClose::EventType:
		{
			const GfMenuObjEvent_BalloonClose& Event = InEvent.As<GfMenuObjEvent_BalloonClose>();

			if (ui::ObjAcc BalloonLayAcc = ui::ObjAcc(BalloonRootLayAcc.SearchDuplicatedChild(LAY_ev_talk, Event.DuplicateIndex)))
			{
				if (Event.bFadeOut)
				{
					StartControl(BalloonLayAcc, GfMenuControlBuilder()
						.Motion("cmn_fade_emotion", "fade_out")
						.EndTerm());
				}
				else
				{
					BalloonLayAcc.SetDisp(false);
				}

				if (BalloonLayAcc.GetHandle() == LastObjHandle)
				{
					DisableInput(BalloonRootLayAcc);

					LastObjHandle = ui::ObjHandle();
				}

				TermCallContext(BalloonLayAcc);

				GfMenuObjUtil::PlaySe(GfMenuSeId_ZoomOut);

				if (not Event.bFadeOut)
				{
					BalloonLayAcc.SetTerm();
				}

				ReleaseTimer(BalloonRootLayAcc);
			}

			break;
		}
		case GfMenuObjEvent_BalloonNext::EventType:
		{
			const GfMenuObjEvent_BalloonNext& Event = InEvent.As<GfMenuObjEvent_BalloonNext>();

			if (ui::ObjAcc BalloonLayAcc = ui::ObjAcc(BalloonRootLayAcc.SearchDuplicatedChild(LAY_ev_talk, Event.DuplicateIndex)))
			{
				GfMenuObjBalloon::SetupEventTalk(BalloonLayAcc, Event.TextStrHandle, GfMenuStrHandle());

				ReleaseTimer(BalloonRootLayAcc);
				RegisterTimer(BalloonRootLayAcc, BalloonLayAcc.GetDuplicateIndex(), 0.5f, true);
				EnableInput(BalloonRootLayAcc);

				InputFrameCounter = 0;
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

void GfMenuObjBalloon::AutoTalkListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc BalloonRootLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			break;
		}
		case GfMenuObjEvent_BalloonOpen::EventType:
		{
			const GfMenuObjEvent_BalloonOpen& Event = InEvent.As<GfMenuObjEvent_BalloonOpen>();

			if (ui::ObjAcc BalloonLayAcc = ui::ObjAcc(BalloonRootLayAcc.SearchDuplicatedChild(LAY_auto_talk, Event.DuplicateIndex)))
			{
				SetText(BalloonLayAcc[TXT_auto_talk_msg], Event.TextStrHandle);
				StartControl(BalloonLayAcc, GfMenuControlBuilder()
					.Motion("cmn_fade_emotion", "fade_in"));
			}

			break;
		}
		case GfMenuObjEvent_BalloonClose::EventType:
		{
			const GfMenuObjEvent_BalloonClose& Event = InEvent.As<GfMenuObjEvent_BalloonClose>();

			if (ui::ObjAcc BalloonLayAcc = ui::ObjAcc(BalloonRootLayAcc.SearchDuplicatedChild(LAY_auto_talk, Event.DuplicateIndex)))
			{
				StartControl(BalloonLayAcc, GfMenuControlBuilder()
					.Motion("cmn_fade_emotion", "fade_out")
					.EndTerm());

				TermCallContext(BalloonLayAcc);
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

void GfMenuObjBalloon::EventSelectListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc BalloonRootLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			LastObjHandle = ui::ObjHandle();

			DisableInput(BalloonRootLayAcc);

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (Event.Param == 1)
			{
				if (ui::ObjAcc BalloonLayAcc = ui::ObjAcc(LastObjHandle))
				{
					EnableInput(BalloonRootLayAcc);

					GfMenuObjOperationInfo::Open(BalloonRootLayAcc);
					GfMenuObjOperationInfo::SetGuideDisp(false);
					GfMenuObjOperationInfo::SetActionEnable(BalloonRootLayAcc, ui::InputActionType_Confirm, false);
				}
			}

			break;
		}
		case ui::ObjEvent_InputSelect::EventType:
		{
			const ui::ObjEvent_InputSelect& Event = InEvent.As<ui::ObjEvent_InputSelect>();
			ui::ObjAcc BalloonLayAcc(LastObjHandle);

			if (Event.Index != NO_INDEX)
			{
				This->EventObjList->SetIndex(Event.Index);

				if (Event.PrevIndex != NO_INDEX)
				{
					BalloonLayAcc[TXT_ev_select_msg$(Event.PrevIndex)].LoadDefaultColor();
				}

				BalloonLayAcc[TXT_ev_select_msg$(Event.Index)].SetColor("txt_normal");
				BalloonLayAcc[LAY_ev_select_cursor].SetDisp(true);

				GfMenuObjOperationInfo::SetActionEnable(BalloonRootLayAcc, ui::InputActionType_Confirm, true);
			}
			else
			{
				BalloonLayAcc[LAY_ev_select_cursor].SetDisp(false);
			}

			break;
		}
		case ui::ObjEvent_InputAction::EventType:
		{
			const ui::ObjEvent_InputAction& Event = InEvent.As<ui::ObjEvent_InputAction>();

			if (Event.Action == ui::InputActionType_Confirm)
			{
				if (Event.SelectIndex != NO_INDEX)
				{
					if (ui::ObjAcc BalloonLayAcc = ui::ObjAcc(LastObjHandle))
					{
						AddResultCallContext(BalloonLayAcc, 2, Event.SelectIndex);
						DisableInput(BalloonRootLayAcc);

						GfMenuObjOperationInfo::Close();
						GfMenuObjUtil::PlaySeConfirm();
					}
				}
			}

			break;
		}
		case GfMenuObjEvent_BalloonOpen::EventType:
		{
			const GfMenuObjEvent_BalloonOpen& Event = InEvent.As<GfMenuObjEvent_BalloonOpen>();

			if (ui::ObjAcc BalloonLayAcc = ui::ObjAcc(BalloonRootLayAcc.SearchDuplicatedChild(LAY_ev_select, Event.DuplicateIndex)))
			{
				SetupEventSelect(BalloonLayAcc, Event.TextStrHandle, Event.TalkerNameStrHandle);
				StartControl(BalloonLayAcc, GfMenuControlBuilder()
					.Motion("cmn_fade_emotion", "fade_in")
					.EventObj(BalloonRootLayAcc)
					.EventParam(1));
				DisableInput(BalloonRootLayAcc);

				mm::SafeRelease(This->EventSelectCursor);
				mm::SafeRelease(This->EventObjList);

				This->EventObjList <<= ui::SelectObjList::Create(MM_TAG_CALL(), GfMem_Program);
				This->EventObjList->PickupObj(BalloonLayAcc, LAY_ev_select_msg$);

				ui::ControlCursorSelectParams CursorParams;

				CursorParams.Type = ui::ControlCursorSelectType_Center;
				CursorParams.bDockAbsolute = false;

				This->EventSelectCursor <<= ui::ControlCursorSelect::Create(MM_TAG_CALL(), BalloonLayAcc[LAY_ev_select_cursor], CursorParams, This->EventObjList);

				SetupInputSelect(BalloonRootLayAcc, NO_INDEX, This->EventObjList->GetSize());

				LastObjHandle = BalloonLayAcc.GetHandle();
			}

			break;
		}
		case GfMenuObjEvent_BalloonClose::EventType:
		{
			const GfMenuObjEvent_BalloonClose& Event = InEvent.As<GfMenuObjEvent_BalloonClose>();

			if (ui::ObjAcc BalloonLayAcc = ui::ObjAcc(BalloonRootLayAcc.SearchDuplicatedChild(LAY_ev_select, Event.DuplicateIndex)))
			{
				StartControl(BalloonLayAcc, GfMenuControlBuilder()
					.Motion("cmn_fade_emotion", "fade_out")
					.EndTerm());

				if (BalloonLayAcc.GetHandle() == LastObjHandle)
				{
					DisableInput(BalloonRootLayAcc);

					LastObjHandle = ui::ObjHandle();
				}

				TermCallContext(BalloonLayAcc);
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

void GfMenuObjBalloon::SelectBoxListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc BalloonLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			DisableInput(BalloonLayAcc);

			BalloonLayAcc.SetDisp(false);
			BalloonLayAcc.SetSuspend(true);

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (Event.Param == 1)
			{
				EnableInput(BalloonLayAcc);

				GfMenuObjOperationInfo::Open(BalloonLayAcc);
				GfMenuObjOperationInfo::SetGuideDisp(false);
				GfMenuObjOperationInfo::SetActionEnable(BalloonLayAcc, ui::InputActionType_Confirm, false);
			}
			else if (Event.Param == 2)
			{
				BalloonLayAcc.SetSuspend(true);
			}

			break;
		}
		case ui::ObjEvent_InputConfirm::EventType:
		{
			const ui::ObjEvent_InputConfirm& Event = InEvent.As<ui::ObjEvent_InputConfirm>();

			if (Event.SelectIndex != NO_INDEX)
			{
				uint32 LastCommonWindowId = GfMenuManager::GetLastCommonWindowId();
				bool bSave = false;

				if (LastCommonWindowId == GfMenuCommonWindowId_SaveBeforeFinalBattle)
				{
					if (mm::Math::IsWithin(GfDataUtil::GetScenario(), GF_SCENARIO(10, 0), GF_SCENARIO(10, 47)))
					{
						if (Event.SelectIndex == 0)
						{
							bSave = true;
						}
					}
				}

				if (bSave)
				{
					This->Sequence.Clear();
					This->Sequence.Call(&GfMenuObjBalloon::SeqSave);
					This->Sequence.Call(&GfMenuObjBalloon::SeqSaveWait);

					DisableInput(BalloonLayAcc);
				}
				else
				{
					AddResultCallContext(BalloonLayAcc, 2, Event.SelectIndex);
				}

				GfMenuManager::ResetLastCommonWindowId();
				GfMenuObjUtil::PlaySeConfirm();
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
					ui::ObjAcc PrevItemTxtAcc(This->BoxObjList->GetObj(Event.PrevIndex), TXT_sel_item$(Event.PrevIndex));

					PrevItemTxtAcc.LoadDefaultColor();
				}

				This->BoxObjList->SetIndex(Event.Index);

				ui::ObjAcc ItemTxtAcc(This->BoxObjList->GetObj(Event.Index), TXT_sel_item$(Event.Index));

				ItemTxtAcc.SetColor("txt_normal");

				GfMenuObjUtil::DockPos(BalloonLayAcc[IMG_select_cursor_l], ItemTxtAcc, ui::DockMode_Left, true);
				GfMenuObjUtil::AddPos(BalloonLayAcc[IMG_select_cursor_l], -10, 0);
				GfMenuObjUtil::DockPos(BalloonLayAcc[IMG_select_cursor_r], ItemTxtAcc, ui::DockMode_Right, true);
				GfMenuObjUtil::AddPos(BalloonLayAcc[IMG_select_cursor_r], 10, 0);

				BalloonLayAcc[LAY_select_cursor].SetDisp(true);

				GfMenuObjUtil::PlaySeCursor();
				GfMenuObjOperationInfo::SetActionEnable(BalloonLayAcc, ui::InputActionType_Confirm, true);
			}
			else
			{
				BalloonLayAcc[LAY_select_cursor].SetDisp(false);
			}

			break;
		}
		case GfMenuObjEvent_BalloonClose::EventType:
		{
			BalloonLayAcc.SetDisp(true);

			StartControl(BalloonLayAcc, GfMenuControlBuilder()
				.Duration(0.25f)
				.FadeOut()
				.EventParam(2));
			DisableInput(BalloonLayAcc);

			GfMenuObjOperationInfo::Close();

			TermCallContext(BalloonLayAcc);

			break;
		}
		case GfMenuObjEvent_BalloonOpenBox::EventType:
		{
			const GfMenuObjEvent_BalloonOpenBox& Event = InEvent.As<GfMenuObjEvent_BalloonOpenBox>();

			BalloonLayAcc.SetDisp(true);
			BalloonLayAcc.SetAlpha(0.5f);

			StartControl(BalloonLayAcc, GfMenuControlBuilder()
				.Duration(0.25f)
				.FadeIn()
				.EventParam(1));
			SetText(BalloonLayAcc[TXT_sel_title], Event.TextStrHandle);

			GfMenuStringLinker& StringLinker = GfMenuCallManager::Get().GetStringLinker();
			uint32 ItemCount = StringLinker.GetSelectStringCount();

			for (uint32 i = 0; i < 3; ++i)
			{
				if (ui::ObjAcc ItemTxtAcc = ui::ObjAcc(This->BoxObjList->GetObj(i), TXT_sel_item$(i)))
				{
					if (i < ItemCount)
					{
						ItemTxtAcc.SetText(StringLinker.GetSelectString(i));
						ItemTxtAcc.LoadDefaultColor();
					}

					ui::ObjAcc ItemLayAcc(This->BoxObjList->GetObj(i));

					ItemLayAcc.SetDisp(i < ItemCount);

					if (i > 0)
					{
						BalloonLayAcc[IMG_sel_item_accent$(i - 1)].SetDisp(i < ItemCount);
					}
				}
			}

			SetupInputSelect(BalloonLayAcc, NO_INDEX, ItemCount);

			StringLinker.ClearSelectStrings();

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}

void GfMenuObjBalloon::SelectMoneyExpListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc BalloonLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			DisableInput(BalloonLayAcc);

			CancelIndex = 0;

			BalloonLayAcc.SetDisp(false);
			BalloonLayAcc.SetSuspend(true);

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (Event.Param == 1)
			{
				EnableInput(BalloonLayAcc);

				GfMenuObjOperationInfo::Open(BalloonLayAcc);
				GfMenuObjOperationInfo::SetGuideDisp(false);
				GfMenuObjOperationInfo::SetActionEnable(BalloonLayAcc, ui::InputActionType_Confirm, false);
			}
			else if (Event.Param == 2)
			{
				TermCallContext(BalloonLayAcc);

				BalloonLayAcc.SetSuspend(true);
			}

			break;
		}
		case ui::ObjEvent_InputSelect::EventType:
		{
			const ui::ObjEvent_InputSelect& Event = InEvent.As<ui::ObjEvent_InputSelect>();

			if (Event.Index != NO_INDEX)
			{
				uint32 AvailableAmount;
				bool bCanGetReward;

				if (bMoney)
				{
					AvailableAmount = GfDataUtil::GetMoney();
					bCanGetReward = true;
				}
				else
				{
					GfDataObjAcc DriverDataAcc(GfObjType_Driver, GfMenuReference::GetDriver(0));

					AvailableAmount = GfDataDriver::GetExp(DriverDataAcc.GetId());
					bCanGetReward = This->CanGetReward();
				}

				if (Event.PrevIndex != NO_INDEX)
				{
					if (Event.PrevIndex == MoneyExpAmounts.GetSize()
						or (Event.PrevIndex < (int32)MoneyExpAmounts.GetSize() and AvailableAmount >= MoneyExpAmounts[Event.PrevIndex] and bCanGetReward))
					{
						ui::ObjAcc PrevItemTxtAcc(This->MoneyExpObjList->GetObj(Event.PrevIndex), TXT_sel_money_item$(Event.PrevIndex));

						PrevItemTxtAcc.LoadDefaultColor();
					}
				}

				This->MoneyExpObjList->SetIndex(Event.Index);

				ui::ObjAcc ItemTxtAcc(This->MoneyExpObjList->GetObj(Event.Index), TXT_sel_money_item$(Event.Index));

				if (Event.Index == MoneyExpAmounts.GetSize()
					or (Event.Index < (int32)MoneyExpAmounts.GetSize() and AvailableAmount >= MoneyExpAmounts[Event.Index] and bCanGetReward))
				{
					ItemTxtAcc.SetColor("txt_normal");
				}

				GfMenuObjUtil::DockPos(BalloonLayAcc[IMG_select_money_cursor_l], ItemTxtAcc, ui::DockMode_Left, true);
				GfMenuObjUtil::AddPos(BalloonLayAcc[IMG_select_money_cursor_l], -10, 0);
				GfMenuObjUtil::DockPos(BalloonLayAcc[IMG_select_money_cursor_r], ItemTxtAcc, ui::DockMode_Right, true);
				GfMenuObjUtil::AddPos(BalloonLayAcc[IMG_select_money_cursor_r], 10, 0);

				BalloonLayAcc[LAY_select_money_cursor].SetDisp(true);

				GfMenuObjUtil::PlaySeCursor();
				GfMenuObjOperationInfo::SetActionEnable(BalloonLayAcc, ui::InputActionType_Confirm, true);
			}
			else
			{
				BalloonLayAcc[LAY_select_money_cursor].SetDisp(false);
			}

			break;
		}
		case ui::ObjEvent_InputAction::EventType:
		{
			const ui::ObjEvent_InputAction& Event = InEvent.As<ui::ObjEvent_InputAction>();
			bool bClose = false;

			if (Event.Action == ui::InputActionType_Confirm)
			{
				if (Event.SelectIndex == NO_INDEX)
				{
					break;
				}

				if (Event.SelectIndex == CancelIndex)
				{
					GfMenuObjUtil::PlaySeConfirm();

					bClose = true;
				}
				else
				{
					if (Event.SelectIndex < (int32)MoneyExpAmounts.GetSize())
					{
						uint32 Amount = MoneyExpAmounts[Event.SelectIndex];

						if (bMoney)
						{
							if (Amount > GfDataUtil::GetMoney())
							{
								GfMenuObjUtil::PlaySeError();

								break;
							}

							AddResultCallContext(BalloonLayAcc, 3, Amount);

							GfSmallComAddMoney::Create(mm::Math::Neg(Amount));
							GfMenuObjUtil::PlaySeConfirm();

							bClose = true;
						}
						else
						{
							GfDataObjAcc DriverDataAcc(GfObjType_Driver, GfMenuReference::GetDriver(0));
							uint32 Exp = GfDataDriver::GetExp(DriverDataAcc.GetId());

							if (Amount > Exp)
							{
								break;
							}

							if (not This->CanGetReward())
							{
								GfMenuManager::OpenCommonWindow(GfMenuCommonWindowId_RewardNoInventorySpace);

								break;
							}

							AddResultCallContext(BalloonLayAcc, 4, Event.SelectIndex + 1);

							GfGameUtil::DecExpInn(DriverDataAcc.GetId(), Amount);

							if (This->RewardCrystal != 0)
							{
								GfGameUtil::AddCrystal(This->RewardCrystal);
							}

							GfMenuObjUtil::PlaySeConfirm();

							bClose = true;
						}
					}
				}
			}
			else if (Event.Action == ui::InputActionType_Cancel)
			{
				bClose = true;
			}

			if (bClose)
			{
				BalloonLayAcc.SetDisp(true);

				StartControl(BalloonLayAcc, GfMenuControlBuilder()
					.FadeOut()
					.Duration(0.25f)
					.EventParam(2));
				DisableInput(BalloonLayAcc);

				GfMenuObjOperationInfo::Close();
			}

			break;
		}
		case GfMenuObjEvent_BalloonOpenMoneyExp::EventType:
		{
			const GfMenuObjEvent_BalloonOpenMoneyExp& Event = InEvent.As<GfMenuObjEvent_BalloonOpenMoneyExp>();
			GfMenuBalloonEventSelectMoneyExpParams* Params = Event.Params;

			bMoney = Event.bMoney;

			if (not bMoney)
			{
				GfObjAcc DriverObjAcc(GfGameParty::GetHandleDriver(0));

				GfMenuReference::SetDriver(0, DriverObjAcc.GetId());

				This->RewardCrystal = Params->Crystal;
				This->RewardAddItemId = Params->AddItemId;
			}

			BalloonLayAcc[LAY_select_money_info].SetDisp(bMoney);
			BalloonLayAcc[LAY_select_money_exp].SetDisp(not bMoney);

			if (Params->TextSheet and Params->TextId)
			{
				BalloonLayAcc[TXT_sel_money_title].SetText(ui::Str(Params->TextSheet, Params->TextId));
				BalloonLayAcc[TXT_sel_money_title].SetDisp(true);
			}
			else
			{
				BalloonLayAcc[TXT_sel_money_title].SetDisp(false);
			}

			uint32 ItemCount = Params->Amounts.GetSize();

			for (uint32 i = 0; i < This->MoneyExpObjList->GetSize(); ++i)
			{
				ui::ObjAcc ItemTxtAcc(BalloonLayAcc[TXT_sel_money_item$(i)]);

				if (i < ItemCount)
				{
					uint32 Amount = Params->Amounts[i];

					if (Amount != 0)
					{
						bool bEnable;

						if (bMoney)
						{
							bEnable = Amount <= GfDataUtil::GetMoney();
						}
						else
						{
							GfDataObjAcc DriverDataAcc(GfObjType_Driver, GfMenuReference::GetDriver(0));

							bEnable = Amount <= GfDataDriver::GetExp(DriverDataAcc.GetId()) and This->CanGetReward();
						}

						if (bEnable)
						{
							ItemTxtAcc.LoadDefaultColor();
						}
						else
						{
							ItemTxtAcc.SetColorAdd("txt_disable_add");
							ItemTxtAcc.SetColorMul("mer_cond_ng2");
						}
					}

					if (i < Params->SelectTextIds.GetSize())
					{
						ItemTxtAcc.SetText(ui::Str(Params->TextSheet, Params->SelectTextIds[i]));
					}
					else
					{
						ItemTxtAcc.SetText(ui::Str(mm::Str32::Format("%dG", Amount), true));
					}
				}

				BalloonLayAcc[LAY_sel_money_item$(i)].SetDisp(i < ItemCount);

				if (i > 0)
				{
					BalloonLayAcc[IMG_sel_money_item_accent$(i - 1)].SetDisp(i < ItemCount);
				}
			}

			ui::ObjAcc CancelItemTxtAcc(BalloonLayAcc[TXT_sel_money_item$(ItemCount)]);

			BalloonLayAcc[LAY_sel_money_item$(ItemCount)].SetDisp(true);

			if (Params->CancelTextId)
			{
				CancelItemTxtAcc.SetText(ui::Str(Params->TextSheet, Params->CancelTextId));
			}
			else
			{
				CancelItemTxtAcc.SetText(ui::Str("cancel", false));
			}

			CancelItemTxtAcc.LoadDefaultColor();

			BalloonLayAcc[IMG_sel_money_item_accent$(ItemCount - 1)].SetDisp(true);

			CancelIndex = ItemCount;
			MoneyExpAmounts = Params->Amounts;

			SetupInputSelect(BalloonLayAcc, NO_INDEX, ItemCount + 1);

			BalloonLayAcc.SetDisp(true);
			BalloonLayAcc.SetAlpha(0.5f);

			StartControl(BalloonLayAcc, GfMenuControlBuilder()
				.Duration(0.25f)
				.FadeIn()
				.EventParam(1));

			mm::Delete(GfMem_Program, Params);

			break;
		}
		case GfMenuObjEvent_BalloonClose::EventType:
		{
			BalloonLayAcc.SetDisp(true);

			StartControl(BalloonLayAcc, GfMenuControlBuilder()
				.Duration(0.25f)
				.FadeOut()
				.EventParam(2));
			DisableInput(BalloonLayAcc);

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}

void GfMenuObjBalloon::GetItemListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc BalloonLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			DisableInput(BalloonLayAcc);

			BalloonLayAcc.SetDisp(false);
			BalloonLayAcc.SetSuspend(true);

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (Event.Param == 1)
			{
				EnableInput(BalloonLayAcc);
			}
			else if (Event.Param == 2)
			{
				TermCallContext(BalloonLayAcc);

				BalloonLayAcc.SetSuspend(true);
			}

			break;
		}
		case ui::ObjEvent_InputAction::EventType:
		{
			const ui::ObjEvent_InputAction& Event = InEvent.As<ui::ObjEvent_InputAction>();

			if (Event.Action == ui::InputActionType_Confirm)
			{
				for (uint32 i = 0; i < 3; ++i)
				{
					const GfMenuItemInfo& ItemInfo = This->GetItemRef[i]->GetItemInfo();

					if (ItemInfo.Id)
					{
						GfSmallComAddItem::Create(ItemInfo.Id, ItemInfo.Count);
					}
				}

				BalloonLayAcc.SetDisp(true);

				StartControl(BalloonLayAcc, GfMenuControlBuilder()
					.FadeOut()
					.Duration(0.25f)
					.EventParam(2));
				DisableInput(BalloonLayAcc);
				ReleaseTimer(BalloonLayAcc);

				GfMenuObjUtil::PlaySeConfirm();
			}

			break;
		}
		case GfMenuObjEvent_BalloonOpenItem::EventType:
		{
			const GfMenuObjEvent_BalloonOpenItem& Event = InEvent.As<GfMenuObjEvent_BalloonOpenItem>();
			bool bEnd = false;

			for (uint32 i = 0; i < 3; ++i)
			{
				GfMenuItemInfo ItemInfo;

				if (not bEnd)
				{
					uint32 ItemId = FLD_AddItem_ItemID(Event.AddItemId, i);
					uint32 ItemCount = FLD_AddItem_ItemNumber(Event.AddItemId, i);

					if (not ItemId or ItemCount == 0)
					{
						bEnd = true;
					}
					else
					{
						ItemInfo.Type = GfItemUtil::GetType(ItemId);
						ItemInfo.Id = ItemId;
						ItemInfo.Count = ItemCount;
					}
				}

				This->GetItemRef[i]->SetItemInfo(ItemInfo);

				BalloonLayAcc[LAY_get_item$(i)].SetDisp(not bEnd);
			}

			BalloonLayAcc.SetDisp(true);
			BalloonLayAcc.SetAlpha(0.5f);

			StartControl(BalloonLayAcc, GfMenuControlBuilder()
				.FadeIn()
				.Duration(0.25f)
				.EventParam(1));

			GfMenuObjUtil::DockPos(BalloonLayAcc[IMG_get_item_cursor_l], BalloonLayAcc[TXT_get_item_btn_ok], ui::DockMode_Left, true);
			GfMenuObjUtil::AddPos(BalloonLayAcc[IMG_get_item_cursor_l], -10, 0);
			GfMenuObjUtil::DockPos(BalloonLayAcc[IMG_get_item_cursor_r], BalloonLayAcc[TXT_get_item_btn_ok], ui::DockMode_Right, true);
			GfMenuObjUtil::AddPos(BalloonLayAcc[IMG_get_item_cursor_r], 10, 0);

			break;
		}
		case GfMenuObjEvent_BalloonClose::EventType:
		{
			BalloonLayAcc.SetDisp(true);

			StartControl(BalloonLayAcc, GfMenuControlBuilder()
				.Duration(0.25f)
				.FadeOut()
				.EventParam(2));
			DisableInput(BalloonLayAcc);

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}
