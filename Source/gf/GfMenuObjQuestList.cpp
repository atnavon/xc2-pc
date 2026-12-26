#include "GfMenuObjQuestList.h"

#include "GfBdat_MNU_MsgQListTab.h"
#include "GfBdat_MSG_menu_ms.h"
#include "GfBdat_MSG_menu_quest_cate_ms.h"
#include "GfItemUtil.h"
#include "GfMenuAdapterManager.h"
#include "GfMenuCommon.h"
#include "GfMenuFlags.h"
#include "GfMenuItemAdapter.h"
#include "GfMenuItemList.h"
#include "GfMenuObjCommonText.h"
#include "GfMenuObjMainMenu.h"
#include "GfMenuObjOperationInfo.h"
#include "GfMenuObjQuestReward.h"
#include "GfMenuObjUtil.h"
#include "GfMenuQuestAdapter.h"
#include "GfMenuQuestList.h"
#include "GfMenuReferenceAdapter.h"
#include "GfMenuReferenceNumber.h"
#include "GfMenuReferenceQuest.h"
#include "GfQuestManager.h"
#include "GfQuestTaskUtil.h"
#include "GfQuestUtil.h"
#include "UIO_mnu020_quest_list.h"

#include "ui/SelectObjList.h"

void GfMenuObjQuestList::SetOpenQuest(GfQuestHandle InQuestHandle)
{
	RegisterFSLayerParam(GfMenuLayerId_QuestList, InQuestHandle);
}

GfMenuObjQuestList::GfMenuObjQuestList(ui::ObjHandle InRootHandle)
	: GfMenuObj(InRootHandle)
	, Sequence(this)
{
	ActivateCallContext <<= GfMenuCallContext::Create(MM_TAG_CALL());
	RewardCallContext <<= GfMenuCallContext::Create(MM_TAG_CALL());
}

GfMenuObjQuestList::~GfMenuObjQuestList()
{
}

void GfMenuObjQuestList::Initialize()
{
	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];

	ListQuestList <<= GfMenuQuestList::Create(MM_TAG_CALL());
	ThumbQuestList <<= GfMenuQuestList::Create(MM_TAG_CALL());

	if (PopFSLayerParam(LayerId, OpenQuestHandle))
	{
		OpenQuestHandle = GfQuestUtil::GetParent(OpenQuestHandle);
	}

	DisplayMode = (GfMenuQuestListDisplayMode)GfMenuFlags::Get(GfMenuFlag4_QuestListDisplayMode);
	CategoryMode = (GfMenuQuestListCategoryMode)GfMenuFlags::Get(GfMenuFlag4_QuestListCategoryMode);
	StateMode = (GfMenuQuestListStateMode)GfMenuFlags::Get(GfMenuFlag4_QuestListStateMode);

	CreateListener<MainListener>(this, MainLayAcc);

	DisableInput(MainLayAcc[LAY_list]);
	DisableInput(MainLayAcc[LAY_thumb]);
	DisableInput(MainLayAcc[LAY_tab]);
	DisableInput(MainLayAcc[LAY_tab_select]);
	DisableInput(MainLayAcc[LAY_tab_open]);
	DisableInput(MainLayAcc[LAY_detail]);
	DisableInput(MainLayAcc[LAY_detail_task]);

	GfMenuObj::Initialize();
}

void GfMenuObjQuestList::Finalize()
{
	GfMenuFlags::Set(GfMenuFlag4_QuestListDisplayMode, DisplayMode);
	GfMenuFlags::Set(GfMenuFlag4_QuestListCategoryMode, CategoryMode);
	GfMenuFlags::Set(GfMenuFlag4_QuestListStateMode, StateMode);

	GfMenuObj::Finalize();
}

void GfMenuObjQuestList::Update()
{
	Sequence.Update();
}

void GfMenuObjQuestList::InitializeSub(ui::ObjAcc InMainLayAcc)
{
	GfMenuAdapterManager::BeginAddAfterUpdate();

	ui::ObjAcc ListLayAcc = InMainLayAcc[LAY_list];

	ListObjList <<= ui::SelectObjList::Create(MM_TAG_CALL(), GfMem_Program);
	ListObjList->PickupObj(ListLayAcc, LAY_list_item$);

	for (uint32 i = 0; i < ListObjList->GetSize(); ++i)
	{
		ui::ObjAcc ItemLayAcc(ListObjList->GetContents(i));

		if (GfMenuQuestAdapter* Adapter = GfMenuQuestAdapter::CreateFromList(ListLayAcc[TXT_list_item_title$(i)], GfMenuQuestAdapterMode_Text_Title, ListQuestList, i, false))
		{
			Adapter->SetLinkDispObjHandle(ItemLayAcc);
		}

		GfMenuQuestAdapter::CreateFromList(ListLayAcc[IMG_list_item_clear$(i)], GfMenuQuestAdapterMode_Disp_Clear, ListQuestList, i, false);
		GfMenuQuestAdapter::CreateFromList(ListLayAcc[IMG_list_item_active$(i)], GfMenuQuestAdapterMode_Disp_Active, ListQuestList, i, true);

		GfMenuObjUtil::CreateFollowDispPlugin(ListLayAcc[LAY_list_base$(i)], ItemLayAcc);
	}

	ui::ControlCursorSelectParams ListCursorParams;

	ListCursorParams.bDockAbsolute = true;

	ListCursor <<= ui::ControlCursorSelect::Create(MM_TAG_CALL(), ListLayAcc[IMG_list_cursor], ListCursorParams, ListObjList);

	GfMenuObjUtil::CreateScrollbarPlugin(ListLayAcc[IMG_list_scroll_bar], ListQuestList, IMG_list_scroll_base, true);

	CreateListener<ListListener>(this, ListLayAcc);

	if (DisplayMode == GfMenuQuestListDisplayMode_List)
	{
		SendEvent(ListLayAcc, GfMenuObjEvent_QuestListUpdate());
		SendEvent(ListLayAcc, GfMenuObjEvent_Open());

		if (not OpenQuestHandle)
		{
			SendEvent(ListLayAcc, GfMenuObjEvent_QuestListResume());
		}
	}

	ui::ObjAcc ThumbLayAcc = InMainLayAcc[LAY_thumb];

	ThumbObjList <<= ui::SelectObjList::Create(MM_TAG_CALL(), GfMem_Program);
	ThumbObjList->PickupObj(ThumbLayAcc, LAY_thumb$);

	for (uint32 i = 0; i < ThumbObjList->GetSize(); ++i)
	{
		ui::ObjAcc ItemLayAcc(ThumbObjList->GetContents(i));

		if (GfMenuQuestAdapter* Adapter = GfMenuQuestAdapter::CreateFromList(ThumbLayAcc[TXT_thumb_title$(i)], GfMenuQuestAdapterMode_Text_Title, ThumbQuestList, i, false))
		{
			Adapter->SetLinkDispObjHandle(ItemLayAcc);
		}

		GfMenuQuestAdapter::CreateFromList(ThumbLayAcc[IMG_thumb$(i)], GfMenuQuestAdapterMode_Img_Icon, ThumbQuestList, i, false);
		GfMenuQuestAdapter::CreateFromList(ThumbLayAcc[IMG_thumb_clear$(i)], GfMenuQuestAdapterMode_Disp_Clear, ThumbQuestList, i, false);
		GfMenuQuestAdapter::CreateFromList(ThumbLayAcc[IMG_thumb_active$(i)], GfMenuQuestAdapterMode_Disp_Active, ThumbQuestList, i, true);

		GfMenuObjUtil::CreateFollowDispPlugin(ThumbLayAcc[LAY_thumb_base$(i)], ItemLayAcc);
		GfMenuObjUtil::CreateFollowDispPlugin(ThumbLayAcc[LAY_thumb_ac$(i)], ItemLayAcc);
	}

	GfMenuQuestListParams ThumbQuestListParams;

	ThumbQuestListParams.PageRowSize = ThumbObjList->GetSize();

	ThumbQuestList->Setup(ThumbQuestListParams);

	ui::ControlCursorSelectParams ThumbCursorParams;

	ThumbCursorParams.bDockAbsolute = true;

	ThumbCursor <<= ui::ControlCursorSelect::Create(MM_TAG_CALL(), ThumbLayAcc[IMG_thumb_cursor], ThumbCursorParams, ThumbObjList);
	ThumbPageIndexRef <<= GfMenuReferenceNumber::Create(MM_TAG_CALL());
	ThumbPageCountRef <<= GfMenuReferenceNumber::Create(MM_TAG_CALL());

	if (GfMenuReferenceAdapter* Adapter = GfMenuReferenceAdapter::Create(ThumbLayAcc[TXT_thumb_page_num], ThumbPageIndexRef, true))
	{
		Adapter->SetNumberOffset(1);
	}

	GfMenuReferenceAdapter::Create(ThumbLayAcc[TXT_thumb_page_max], ThumbPageCountRef, true);

	CreateListener<ThumbListener>(this, ThumbLayAcc);

	if (DisplayMode == GfMenuQuestListDisplayMode_Thumb)
	{
		SendEvent(ThumbLayAcc, GfMenuObjEvent_QuestListUpdate());
		SendEvent(ThumbLayAcc, GfMenuObjEvent_Open());

		if (not OpenQuestHandle)
		{
			SendEvent(ThumbLayAcc, GfMenuObjEvent_QuestListResume());
		}
	}

	GfMenuAdapterManager::EndAddAfterUpdate();

	ui::ObjAcc TabLayAcc = InMainLayAcc[LAY_tab];

	TabObjList <<= ui::SelectObjList::Create(MM_TAG_CALL(), GfMem_Program);
	TabObjList->PickupObj(TabLayAcc, TXT_tab_title$);

	CreateListener<TabListener>(this, TabLayAcc);

	TabLayAcc.SetDisp(false);

	ui::ObjAcc TabSelectLayAcc = TabLayAcc[LAY_tab_select];

	TabSelectObjList <<= ui::SelectObjList::Create(MM_TAG_CALL(), GfMem_Program);
	TabSelectObjList->PickupObj(TabSelectLayAcc, LAY_tab_select_item$);

	ui::ControlCursorSelectParams TabSelectCursorParams;

	TabSelectCursorParams.bDockAbsolute = true;

	TabSelectCursor <<= ui::ControlCursorSelect::Create(MM_TAG_CALL(), TabLayAcc[IMG_tab_select_cursor], TabSelectCursorParams, TabSelectObjList);

	CreateListener<TabSelectListener>(this, TabSelectLayAcc);

	TabSelectLayAcc.SetDisp(false);

	ui::ObjAcc TabOpenLayAcc = InMainLayAcc[LAY_tab_open];

	GfMenuObjUtil::DockPos(TabOpenLayAcc[IMG_tab_open_btn], TabOpenLayAcc[TXT_tab_open], ui::DockMode_Left, true);
	GfMenuObjUtil::AddPos(TabOpenLayAcc[IMG_tab_open_btn], -4, 0);

	CreateListener<TabOpenListener>(this, TabOpenLayAcc);

	TabOpenLayAcc.SetDisp(false);

	ui::ObjAcc DetailLayAcc = InMainLayAcc[LAY_detail];

	DetailsQuestRef <<= GfMenuReferenceQuest::Create(MM_TAG_CALL());

	ItemList <<= GfMenuItemList::Create(MM_TAG_CALL());
	ItemList->Initialize(GfMem_Program, ui::ListInfoParams());

	GfMenuQuestAdapter::CreateFromReference(DetailLayAcc[TXT_detail_win_title], GfMenuQuestAdapterMode_Text_Title, DetailsQuestRef, false);
	GfMenuQuestAdapter::CreateFromReference(DetailLayAcc[IMG_detail_thumb], GfMenuQuestAdapterMode_Img_Icon, DetailsQuestRef, false);
	GfMenuQuestAdapter::CreateFromReference(DetailLayAcc[TXT_detail_win_info], GfMenuQuestAdapterMode_Text_Summary, DetailsQuestRef, false);
	GfMenuQuestAdapter::CreateFromReference(DetailLayAcc[TXT_detail_win_result], GfMenuQuestAdapterMode_Text_Result, DetailsQuestRef, false);
	GfMenuQuestAdapter::CreateFromReference(DetailLayAcc[TXT_detail_task_list_step], GfMenuQuestAdapterMode_Num_ClearChildQuestCount, DetailsQuestRef, false);

	uint32 RequiredCharObjCount = DetailLayAcc.CountChildren(IMG_detail_task_cond_pt_face$);

	for (uint32 i = 0; i < RequiredCharObjCount; ++i)
	{
		if (GfMenuQuestAdapter* Adapter = GfMenuQuestAdapter::CreateFromReference(DetailLayAcc[IMG_detail_task_cond_pt_face$(i)], GfMenuQuestAdapterMode_Img_NeedCharacter, DetailsQuestRef, false))
		{
			Adapter->SetIndex(i);
		}
	}

	for (uint32 i = 0; i < GF_QUEST_TASK_MAX; ++i)
	{
		if (GfMenuQuestAdapter* Adapter = GfMenuQuestAdapter::CreateFromReference(DetailLayAcc[TXT_detail_task_info$(i)], GfMenuQuestAdapterMode_Text_TaskInfo, DetailsQuestRef, false))
		{
			Adapter->SetIndex(i);
		}

		GfMenuItemAdapter::CreateFromList(DetailLayAcc[TXT_detail_task_item_name$(i)], GfMenuItemAdapterMode_Text_Name, ItemList, i, false);

		if (GfMenuQuestAdapter* Adapter = GfMenuQuestAdapter::CreateFromReference(DetailLayAcc[TXT_detail_task_item_num$(i)], GfMenuQuestAdapterMode_Num_TaskCount, DetailsQuestRef, false))
		{
			Adapter->SetIndex(i);
		}

		if (GfMenuQuestAdapter* Adapter = GfMenuQuestAdapter::CreateFromReference(DetailLayAcc[TXT_detail_task_item_max$(i)], GfMenuQuestAdapterMode_Num_TaskMax, DetailsQuestRef, false))
		{
			Adapter->SetIndex(i);
		}

		if (GfMenuQuestAdapter* Adapter = GfMenuQuestAdapter::CreateFromReference(DetailLayAcc[IMG_detail_task_cond_tzone$(i)], GfMenuQuestAdapterMode_Img_TaskTime1, DetailsQuestRef, false))
		{
			Adapter->SetIndex(i);
		}

		if (GfMenuQuestAdapter* Adapter = GfMenuQuestAdapter::CreateFromReference(DetailLayAcc[IMG_detail_task_cond_tzone2$(i)], GfMenuQuestAdapterMode_Img_TaskTime2, DetailsQuestRef, false))
		{
			Adapter->SetIndex(i);
		}

		if (GfMenuQuestAdapter* Adapter = GfMenuQuestAdapter::CreateFromReference(DetailLayAcc[IMG_detail_task_cond_tzone3$(i)], GfMenuQuestAdapterMode_Img_TaskTime3, DetailsQuestRef, false))
		{
			Adapter->SetIndex(i);
		}

		if (GfMenuQuestAdapter* Adapter = GfMenuQuestAdapter::CreateFromReference(DetailLayAcc[IMG_detail_task_cond_weather$(i)], GfMenuQuestAdapterMode_Img_TaskWeather, DetailsQuestRef, false))
		{
			Adapter->SetIndex(i);
		}
	}

	GfMenuObjQuestRewardParams RewardParams;

	RewardParams.QuestRef = DetailsQuestRef;
	RewardParams.LayoutObjHandle = DetailLayAcc[LAY_detail_reward];

	GfMenuObjQuestReward::Create(RewardCallContext, RewardParams, true);

	CreateListener<DetailListener>(this, DetailLayAcc);
	DisableInput(DetailLayAcc);
	CreateListener<TaskListener>(this, DetailLayAcc[LAY_detail_task]);

	if (OpenQuestHandle)
	{
		SendEvent(InMainLayAcc[LAY_tab_open], GfMenuObjEvent_Close());
		SendEvent(DetailLayAcc, GfMenuObjEvent_QuestListOpenDetails(OpenQuestHandle));
	}
	else
	{
		SendEvent(InMainLayAcc[LAY_tab_open], GfMenuObjEvent_Open());
	}

	SetupList(OpenQuestHandle);
}

void GfMenuObjQuestList::SetupList(GfQuestHandle InSelectQuestHandle)
{
	GfMenuQuestListParams ListParams;

	ListParams.PageRowSize = ListObjList->GetSize();
	ListParams.bPageScroll = true;

	switch (CategoryMode)
	{
		case GfMenuQuestListCategoryMode_Scenario:
			ListParams.bScenario = true;
			break;
		case GfMenuQuestListCategoryMode_Side:
			ListParams.bSide = true;
			break;
		case GfMenuQuestListCategoryMode_Blade:
			ListParams.bBlade = true;
			break;
		default:
			ListParams.bScenario = true;
			ListParams.bSide = true;
			ListParams.bBlade = true;
			break;
	}

	switch (StateMode)
	{
		case GfMenuQuestListStateMode_Order:
			ListParams.bOrder = true;
			break;
		case GfMenuQuestListStateMode_Complete:
			ListParams.bComplete = true;
			break;
		default:
			ListParams.bOrder = true;
			ListParams.bComplete = true;
			break;
	}

	ListQuestList->Clear();
	ThumbQuestList->Clear();

	ListQuestList->Setup(ListParams);

	for (uint32 i = 0; i < ThumbObjList->GetSize(); ++i)
	{
		if (i < ListQuestList->GetSize())
		{
			ThumbQuestList->AddContents(ListQuestList->GetContents(i));
		}
	}

	ThumbPageIndexRef->SetValue(0);
	ThumbPageCountRef->SetValue(mm::Math::DivRoundUp(ListQuestList->GetSize(), ThumbObjList->GetSize()));

	RootAcc[LAY_thumb_page].SetDisp(ThumbPageCountRef->GetValue() > 0);

	ListQuestList->SetIndex(0);
	ThumbQuestList->SetIndex(0);

	if (InSelectQuestHandle)
	{
		for (uint32 i = 0; i < ListQuestList->GetSize(); ++i)
		{
			if (ListQuestList->GetContents(i) == InSelectQuestHandle)
			{
				ListQuestList->SetIndex(i);

				break;
			}
		}
	}
}

bool GfMenuObjQuestList::ChangeThumbPage(ui::ObjAcc InThumbLayAcc, int32 InPageIndex)
{
	int32 PageCount = ThumbPageCountRef->GetValue();

	if (PageCount <= 1)
	{
		return false;
	}

	if (InPageIndex < 0)
	{
		InPageIndex = PageCount - 1;
	}
	else if (InPageIndex >= PageCount)
	{
		InPageIndex = 0;
	}

	ThumbQuestList->Clear();

	for (uint32 i = 0; i < ThumbObjList->GetSize(); ++i)
	{
		uint32 Index = i + (InPageIndex * ThumbObjList->GetSize());

		if (Index < ListQuestList->GetSize())
		{
			ThumbQuestList->AddContents(ListQuestList->GetContents(Index));
		}
	}

	ThumbQuestList->SetIndex(0);

	ResetInputSelect(InThumbLayAcc);
	SetupInputSelect(InThumbLayAcc, ThumbQuestList);
	SetInputPadLineSize(InThumbLayAcc, 3);

	ThumbPageIndexRef->SetValue(InPageIndex);

	return true;
}

void GfMenuObjQuestList::ChangeView(GfMenuQuestListDisplayMode InDisplayMode)
{
	if (DisplayMode == InDisplayMode)
	{
		return;
	}

	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];

	switch (InDisplayMode)
	{
		case GfMenuQuestListDisplayMode_Thumb:
			SendEvent(MainLayAcc[LAY_thumb], GfMenuObjEvent_Open());
			SendEvent(MainLayAcc[LAY_list], GfMenuObjEvent_Close());
			break;
		case GfMenuQuestListDisplayMode_List:
			SendEvent(MainLayAcc[LAY_list], GfMenuObjEvent_Open());
			SendEvent(MainLayAcc[LAY_thumb], GfMenuObjEvent_Close());
			break;
	}

	DisplayMode = InDisplayMode;
}

bool GfMenuObjQuestList::SeqActivateStart()
{
	if (not ActivateQuestHandle)
	{
		return true;
	}

	ActivateCallContext->Reset();

	uint32 CommonWindowId;

	if (ActivateQuestHandle != GfQuestManager::GetCurrentQuest())
	{
		CommonWindowId = GfMenuCommonWindowId_SetActiveQuest;
	}
	else if (OpenQuestHandle)
	{
		CommonWindowId = GfMenuCommonWindowId_SetActiveQuestMainStory;
	}
	else
	{
		CommonWindowId = GfMenuCommonWindowId_DeactivateQuest;
	}

	GfMenuObjCommonText::Open(ActivateCallContext, CommonWindowId, false);

	Sequence.Call(&GfMenuObjQuestList::SeqActivateSelect);
	Sequence.Call(&GfMenuObjQuestList::SeqActivateEnd);

	return true;
}

bool GfMenuObjQuestList::SeqActivateSelect()
{
	if (not ActivateCallContext)
	{
		return true;
	}

	if (ActivateCallContext->IsActive())
	{
		return false;
	}

	GfMenuCallContextResult CallResult;

	if (ActivateCallContext->PopResult(CallResult) and CallResult.Value1 == 0 and CallResult.Value2 == 0)
	{
		if (ActivateQuestHandle != GfQuestManager::GetCurrentQuest())
		{
			GfQuestManager::SetCurrentQuest(ActivateQuestHandle);
		}
		else
		{
			GfQuestManager::SetCurrentQuest(GfQuestUtil::GetLastOrderCategoryQuest(GfQuestCategory_Scenario));
		}
	}

	return true;
}

bool GfMenuObjQuestList::SeqActivateEnd()
{
	SendEvent(RootAcc[LAY_detail], GfMenuObjEvent_QuestListReturn());

	return true;
}

void GfMenuObjQuestList::MainListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc MainLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			This->InitializeSub(MainLayAcc);

			StartPresetControl(MainLayAcc, GfMenuPresetControlBuilder()
				.Alpha()
				.In()
				.EventParam(1));

			GfMenuObjOperationInfo::SetGuideText(GfMenuOperationGuideId_QuestList, GfMenuOperationInfoGuideType_MainMenu);

			break;
		}
		case ui::ObjEvent_Terminate::EventType:
		{
			if (This->bFadeOut)
			{
				StartPresetControl(MainLayAcc, GfMenuPresetControlBuilder()
					.Alpha()
					.Out()
					.EventParam(2));
			}
			else
			{
				SendEvent(MainLayAcc, ui::ObjEvent_ControlEnd(2, MainLayAcc));
			}

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (Event.Param == 1)
			{
				GfMenuObjMainMenu::SetCloseKeyEnable(true);
			}
			else if (Event.Param == 2)
			{
				MainLayAcc.SetDisp(false);
				MainLayAcc.SetTerm();
			}

			break;
		}
		case GfMenuObjEvent_Close::EventType:
		{
			if (This->bFadeOut)
			{
				StartPresetControl(MainLayAcc, GfMenuPresetControlBuilder()
					.Alpha()
					.Out()
					.EventParam(2));
			}
			else
			{
				SendEvent(MainLayAcc, ui::ObjEvent_ControlEnd(2, MainLayAcc));
			}

			break;
		}
		case GfMenuObjEvent_FadeOut::EventType:
		{
			DisableInput(MainLayAcc[LAY_list]);
			StartPresetControl(MainLayAcc, GfMenuPresetControlBuilder()
				.Alpha()
				.Out()
				.EventParam(1));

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

void GfMenuObjQuestList::ListListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc ListLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			DisableInput(ListLayAcc);

			ListLayAcc.SetDisp(false);

			break;
		}
		case ui::ObjEvent_InputSelect::EventType:
		{
			const ui::ObjEvent_InputSelect& Event = InEvent.As<ui::ObjEvent_InputSelect>();

			if (Event.Index != NO_INDEX)
			{
				This->ListQuestList->SetIndex(Event.Index);
				This->ListObjList->SetIndex(This->ListQuestList->GetIndex(true));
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
				if (GfQuestHandle QuestHandle = This->ListQuestList->GetSelectContents())
				{
					SendEvent(ListLayAcc, GfMenuObjEvent_QuestListSuspend());
					SendEvent(ListLayAcc.SearchSibling(LAY_detail), GfMenuObjEvent_QuestListOpenDetails(QuestHandle));

					GfMenuObjMainMenu::SetCancelKeyEnable(false);
					GfMenuObjUtil::PlaySeConfirm();

					SendEvent(ListLayAcc.SearchSibling(LAY_tab_open), GfMenuObjEvent_Close());
				}
			}

			break;
		}
		case GfMenuObjEvent_Open::EventType:
		{
			ListLayAcc.SetDisp(true);

			break;
		}
		case GfMenuObjEvent_Close::EventType:
		{
			ListLayAcc.SetDisp(false);

			break;
		}
		case GfMenuObjEvent_QuestListSuspend::EventType:
		{
			ListLayAcc[IMG_list_cursor].SetDisp(false);

			if (This->DisplayMode == GfMenuQuestListDisplayMode_List)
			{
				DisableInput(ListLayAcc);

				GfMenuObjOperationInfo::Remove(ListLayAcc);
			}

			break;
		}
		case GfMenuObjEvent_QuestListResume::EventType:
		{
			if (This->DisplayMode == GfMenuQuestListDisplayMode_List)
			{
				EnableInput(ListLayAcc);

				GfMenuObjMainMenu::SetCancelKeyEnable(true);
				GfMenuObjOperationInfo::Add(ListLayAcc);

				bool bAnyQuest = not This->ListQuestList->IsEmpty();

				ListLayAcc[IMG_list_cursor].SetDisp(bAnyQuest);

				GfMenuObjOperationInfo::SetActionEnable(ListLayAcc, ui::InputActionType_Confirm, bAnyQuest);

				ResetInputSelect(ListLayAcc);
				SetupInputSelect(ListLayAcc, This->ListQuestList);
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

void GfMenuObjQuestList::ThumbListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc ThumbLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			DisableInput(ThumbLayAcc);

			ThumbLayAcc[LAY_thumb_input].SetDisp(not This->ListQuestList->IsEmpty() and This->ThumbPageCountRef->GetValue() > 1);
			ThumbLayAcc.SetDisp(false);

			break;
		}
		case ui::ObjEvent_InputSelect::EventType:
		{
			const ui::ObjEvent_InputSelect& Event = InEvent.As<ui::ObjEvent_InputSelect>();

			if (Event.Index != NO_INDEX)
			{
				This->ThumbQuestList->SetIndex(Event.Index);
				This->ThumbObjList->SetIndex(This->ThumbQuestList->GetIndex(true));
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
				if (GfQuestHandle QuestHandle = This->ThumbQuestList->GetSelectContents())
				{
					SendEvent(ThumbLayAcc, GfMenuObjEvent_QuestListSuspend());
					SendEvent(ThumbLayAcc.SearchSibling(LAY_detail), GfMenuObjEvent_QuestListOpenDetails(QuestHandle));

					GfMenuObjMainMenu::SetCancelKeyEnable(false);
					GfMenuObjUtil::PlaySeConfirm();

					SendEvent(ThumbLayAcc.SearchSibling(LAY_tab_open), GfMenuObjEvent_Close());
				}
			}

			break;
		}
		case ui::ObjEvent_InputLimit::EventType:
		{
			const ui::ObjEvent_InputLimit& Event = InEvent.As<ui::ObjEvent_InputLimit>();

			if (Event.LimitType == ui::InputLimitType_ColumnMax)
			{
				if (This->ChangeThumbPage(ThumbLayAcc, This->ThumbPageIndexRef->GetValue() + 1))
				{
					GfMenuObjUtil::PlaySeCursor();
				}
			}
			else if (Event.LimitType == ui::InputLimitType_ColumnMin)
			{
				if (This->ChangeThumbPage(ThumbLayAcc, This->ThumbPageIndexRef->GetValue() - 1))
				{
					GfMenuObjUtil::PlaySeCursor();
				}
			}

			break;
		}
		case GfMenuObjEvent_Open::EventType:
		{
			ThumbLayAcc.SetDisp(true);

			break;
		}
		case GfMenuObjEvent_Close::EventType:
		{
			ThumbLayAcc.SetDisp(false);

			break;
		}
		case GfMenuObjEvent_QuestListSuspend::EventType:
		{
			ThumbLayAcc[IMG_thumb_cursor].SetDisp(false);

			if (This->DisplayMode == GfMenuQuestListDisplayMode_Thumb)
			{
				DisableInput(ThumbLayAcc);

				GfMenuObjOperationInfo::Remove(ThumbLayAcc);
			}

			break;
		}
		case GfMenuObjEvent_QuestListResume::EventType:
		{
			if (This->DisplayMode == GfMenuQuestListDisplayMode_Thumb)
			{
				EnableInput(ThumbLayAcc);

				GfMenuObjMainMenu::SetCancelKeyEnable(true);
				GfMenuObjOperationInfo::Add(ThumbLayAcc);

				bool bAnyQuest = not This->ListQuestList->IsEmpty();

				ThumbLayAcc[IMG_thumb_cursor].SetDisp(bAnyQuest);
				ThumbLayAcc[LAY_thumb_input].SetDisp(bAnyQuest and This->ThumbPageCountRef->GetValue() > 1);

				GfMenuObjOperationInfo::SetActionEnable(ThumbLayAcc, ui::InputActionType_Confirm, bAnyQuest);

				ResetInputSelect(ThumbLayAcc);
				SetupInputSelect(ThumbLayAcc, This->ThumbQuestList);
				SetInputPadLineSize(ThumbLayAcc, 3);
			}

			break;
		}
		case GfMenuObjEvent_QuestListUpdate::EventType:
		{
			This->ChangeThumbPage(ThumbLayAcc, 0);

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}

void GfMenuObjQuestList::TabListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc TabLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			TabLayAcc.SetDisp(false);

			DisableInput(TabLayAcc);

			break;
		}
		case ui::ObjEvent_InputSelect::EventType:
		{
			const ui::ObjEvent_InputSelect& Event = InEvent.As<ui::ObjEvent_InputSelect>();

			if (Event.Index != NO_INDEX)
			{
				if (Event.PrevIndex != NO_INDEX)
				{
					ui::ObjAcc PrevItemObjAcc(This->TabObjList->GetObj(Event.PrevIndex));

					PrevItemObjAcc.LoadDefaultColor();
					PrevItemObjAcc.SetBorderWeight(-0.5f);
				}

				This->TabObjList->SetIndex(Event.Index);

				ui::ObjAcc ItemObjAcc(This->TabObjList->GetObj(Event.Index));

				ItemObjAcc.SetColor("txt_normal");
				ItemObjAcc.SetBorderWeight(1.0f);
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

			if (Event.Action == ui::InputActionType_Confirm)
			{
				SendEvent(TabLayAcc.SearchChild(LAY_tab_select), GfMenuObjEvent_QuestListOpenTab(This->TabObjList->GetIndex()));
				SendEvent(TabLayAcc, GfMenuObjEvent_QuestListSuspend());
				SendEvent(TabLayAcc.SearchSibling(LAY_thumb), GfMenuObjEvent_QuestListSuspend());
				SendEvent(TabLayAcc.SearchSibling(LAY_list), GfMenuObjEvent_QuestListSuspend());

				GfMenuObjUtil::PlaySeConfirm();
			}
			else if (Event.Action == ui::InputActionType_Cancel)
			{
				TabLayAcc.SetDisp(false);

				DisableInput(TabLayAcc);

				GfMenuObjOperationInfo::Remove(TabLayAcc);

				SendEvent(TabLayAcc.SearchSibling(LAY_tab_open), GfMenuObjEvent_Open());

				GfMenuObjUtil::PlaySeCancel();
			}

			break;
		}
		case GfMenuObjEvent_Open::EventType:
		{
			ResetInputSelect(TabLayAcc);
			SetupInputSelect(TabLayAcc, 0, This->TabObjList->GetSize());

			for (uint32 i = 0; i < This->TabObjList->GetSize(); ++i)
			{
				ui::ObjAcc ItemObjAcc(This->TabObjList->GetObj(i));

				ItemObjAcc.LoadDefaultColor();
				ItemObjAcc.SetBorderWeight(-0.5f);
			}

			TabLayAcc.SetDisp(true);

			EnableInput(TabLayAcc);

			GfMenuObjOperationInfo::Add(TabLayAcc);

			break;
		}
		case GfMenuObjEvent_QuestListSuspend::EventType:
		{
			DisableInput(TabLayAcc);

			GfMenuObjOperationInfo::Remove(TabLayAcc);

			break;
		}
		case GfMenuObjEvent_QuestListResume::EventType:
		{
			const GfMenuObjEvent_QuestListResume& Event = InEvent.As<GfMenuObjEvent_QuestListResume>();

			if (Event.Param == 0)
			{
				EnableInput(TabLayAcc);

				GfMenuObjOperationInfo::Add(TabLayAcc);
			}
			else if (Event.Param == 1)
			{
				TabLayAcc.SetDisp(false);

				SendEvent(TabLayAcc.SearchSibling(LAY_tab_open), GfMenuObjEvent_Open());
			}
			else if (Event.Param == 2)
			{
				TabLayAcc.SetDisp(false);

				SendEvent(TabLayAcc.SearchSibling(LAY_tab_open), GfMenuObjEvent_Open());
				SendEvent(TabLayAcc.SearchSibling(LAY_thumb), GfMenuObjEvent_QuestListUpdate());
				SendEvent(TabLayAcc.SearchSibling(LAY_list), GfMenuObjEvent_QuestListUpdate());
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

void GfMenuObjQuestList::TabSelectListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc TabSelectLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			TabSelectLayAcc.SetDisp(false);

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (Event.Param == 1)
			{
				switch (TabIndex)
				{
					case 0:
						InitialIndex = This->DisplayMode;
						break;
					case 1:
						InitialIndex = This->CategoryMode;
						break;
					case 2:
						InitialIndex = This->StateMode;
						break;
				}

				EnableInput(TabSelectLayAcc);
				ResetInputSelect(TabSelectLayAcc);
				SetupInputSelect(TabSelectLayAcc, InitialIndex, SelectCount);

				This->TabSelectCursor->SetDisp(true);

				ui::ObjAcc CursorImgAcc(TabSelectLayAcc.SearchSibling(IMG_tab_select_cursor));

				CursorImgAcc.SetAlpha(0.0f);

				StartControl(CursorImgAcc, GfMenuControlBuilder()
					.Duration(0.1f)
					.FadeIn());

				GfMenuObjOperationInfo::Add(TabSelectLayAcc);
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
					ui::ObjAcc PrevItemObjAcc(This->TabSelectObjList->GetObj(Event.PrevIndex));

					PrevItemObjAcc[TXT_tab_select_item$(Event.PrevIndex)].LoadDefaultColor();
				}

				This->TabSelectObjList->SetIndex(Event.Index);

				ui::ObjAcc ItemObjAcc(This->TabSelectObjList->GetObj(Event.Index));

				ItemObjAcc[TXT_tab_select_item$(Event.Index)].SetColor("txt_normal");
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
				bool bResetQuestList = false;

				if (InitialIndex != Event.SelectIndex)
				{
					switch (TabIndex)
					{
						case 0:
						{
							This->ChangeView((GfMenuQuestListDisplayMode)Event.SelectIndex);

							break;
						}
						case 1:
						{
							This->CategoryMode = (GfMenuQuestListCategoryMode)Event.SelectIndex;

							bResetQuestList = true;

							break;
						}
						case 2:
						{
							This->StateMode = (GfMenuQuestListStateMode)Event.SelectIndex;

							bResetQuestList = true;

							break;
						}
					}
				}

				This->TabSelectCursor->SetDisp(false);

				GfMenuObjUtil::PlaySeConfirm();

				if (bResetQuestList)
				{
					This->SetupList(GfQuestHandle());
				}

				SendEvent(TabSelectLayAcc.GetParentHandle(), GfMenuObjEvent_QuestListResume(bResetQuestList ? 2 : 1));
				SendEvent(TabSelectLayAcc, GfMenuObjEvent_Close());
			}
			else if (Event.Action == ui::InputActionType_Cancel)
			{
				GfMenuObjUtil::PlaySeCancel();

				SendEvent(TabSelectLayAcc.GetParentHandle(), GfMenuObjEvent_QuestListResume(0));
				SendEvent(TabSelectLayAcc, GfMenuObjEvent_Close());
			}

			break;
		}
		case GfMenuObjEvent_QuestListOpenTab::EventType:
		{
			const GfMenuObjEvent_QuestListOpenTab& Event = InEvent.As<GfMenuObjEvent_QuestListOpenTab>();

			TabIndex = Event.Index;
			SelectCount = 0;

			for (uint32 i = 0; i < This->TabSelectObjList->GetSize(); ++i)
			{
				if (uint32 TextId = MNU_MsgQListTab_item(TabIndex + 1, i))
				{
					ui::ObjAcc ItemObjAcc(This->TabSelectObjList->GetObj(i));
					ui::Str Text;

					if (TabIndex == 1 and i)
					{
						Text = ui::Str(menu_quest_cate_ms, TextId);
					}
					else
					{
						Text = ui::Str(menu_ms, TextId);
					}

					ItemObjAcc[TXT_tab_select_item$(i)].SetText(Text);

					SelectCount++;
				}
				else
				{
					break;
				}
			}

			TabSelectLayAcc.SetLayout(TabSelectLayAcc, mm::Str32::Format("tab_arrow_layout_%d", TabIndex + 1));

			StartControl(TabSelectLayAcc, GfMenuControlBuilder()
				.Duration(0.1f)
				.FadeIn()
				.EventParam(1));

			for (uint32 i = 0; i < This->TabSelectObjList->GetSize(); ++i)
			{
				ui::ObjAcc ItemObjAcc(This->TabSelectObjList->GetObj(i));

				ItemObjAcc.SetDisp(i < SelectCount);
			}

			This->TabSelectCursor->SetDisp(false);

			break;
		}
		case GfMenuObjEvent_Close::EventType:
		{
			for (uint32 i = 0; i < This->TabSelectObjList->GetSize(); ++i)
			{
				ui::ObjAcc ItemObjAcc(This->TabSelectObjList->GetObj(i));

				ItemObjAcc.SetDisp(true);
			}

			ui::ObjAcc CursorImgAcc(TabSelectLayAcc.SearchSibling(IMG_tab_select_cursor));

			CursorImgAcc.SetDisp(false);
			TabSelectLayAcc.SetDisp(false);

			DisableInput(TabSelectLayAcc);

			GfMenuObjOperationInfo::Remove(TabSelectLayAcc);

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}

void GfMenuObjQuestList::TabOpenListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc TabOpenLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			DisableInput(TabOpenLayAcc);

			TabOpenLayAcc.SetDisp(false);

			break;
		}
		case ui::ObjEvent_InputAction::EventType:
		{
			const ui::ObjEvent_InputAction& Event = InEvent.As<ui::ObjEvent_InputAction>();

			if (Event.Action == ui::InputActionType_Action1)
			{
				SendEvent(TabOpenLayAcc.SearchSibling(LAY_tab), GfMenuObjEvent_Open());
				SendEvent(TabOpenLayAcc, GfMenuObjEvent_Close());
				SendEvent(TabOpenLayAcc.SearchSibling(LAY_thumb), GfMenuObjEvent_QuestListSuspend());
				SendEvent(TabOpenLayAcc.SearchSibling(LAY_list), GfMenuObjEvent_QuestListSuspend());

				GfMenuObjMainMenu::SetCancelKeyEnable(false);
				GfMenuObjUtil::PlaySe(GfMenuSeId_SubMenuOpen);
			}

			break;
		}
		case GfMenuObjEvent_Open::EventType:
		{
			EnableInput(TabOpenLayAcc);

			TabOpenLayAcc.SetDisp(true);

			GfMenuObjOperationInfo::Add(TabOpenLayAcc);

			SendEvent(TabOpenLayAcc.SearchSibling(LAY_thumb), GfMenuObjEvent_QuestListResume());
			SendEvent(TabOpenLayAcc.SearchSibling(LAY_list), GfMenuObjEvent_QuestListResume());

			GfMenuObjMainMenu::SetCancelKeyEnable(true);

			break;
		}
		case GfMenuObjEvent_Close::EventType:
		{
			DisableInput(TabOpenLayAcc);

			TabOpenLayAcc.SetDisp(false);

			GfMenuObjOperationInfo::Remove(TabOpenLayAcc);

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}

void GfMenuObjQuestList::DetailListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc DetailLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			DisableInput(DetailLayAcc);

			DetailLayAcc.SetDisp(false);

			bComplete = false;

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (Event.Param == 1)
			{
				EnableInput(DetailLayAcc);

				GfMenuObjOperationInfo::Add(DetailLayAcc);
				GfMenuObjOperationInfo::SetActionEnable(DetailLayAcc, ui::InputActionType_Action1, not bComplete);
				GfMenuObjOperationInfo::SetActionEnable(DetailLayAcc, ui::InputActionType_Action2, not bComplete);

				if (not bComplete)
				{
					if (This->DetailsQuestRef->GetQuestHandle() != GfQuestManager::GetCurrentQuest())
					{
						GfMenuObjOperationInfo::SetActionText(DetailLayAcc, ui::InputActionType_Action2, 0);
					}
					else if (not This->OpenQuestHandle)
					{
						GfMenuObjOperationInfo::SetActionText(DetailLayAcc, ui::InputActionType_Action2, 1);
					}
					else
					{
						GfMenuObjOperationInfo::SetActionText(DetailLayAcc, ui::InputActionType_Action2, 2);
					}
				}
			}
			else if (Event.Param == 2)
			{
				DetailLayAcc.SetDisp(false);
			}

			break;
		}
		case ui::ObjEvent_InputAction::EventType:
		{
			const ui::ObjEvent_InputAction& Event = InEvent.As<ui::ObjEvent_InputAction>();

			if (Event.Action == ui::InputActionType_Cancel)
			{
				SendEvent(DetailLayAcc, GfMenuObjEvent_Close());
				SendEvent(DetailLayAcc.SearchSibling(LAY_tab_open), GfMenuObjEvent_Open());

				GfMenuObjUtil::PlaySeCancel();
			}
			else if (Event.Action == ui::InputActionType_Action1)
			{
				if (not GfQuestUtil::IsComplete(This->DetailsQuestRef->GetQuestHandle()))
				{
					SendEvent(DetailLayAcc, GfMenuObjEvent_QuestListSuspend());
					SendEvent(DetailLayAcc[LAY_detail_task], GfMenuObjEvent_Open());

					GfMenuObjUtil::PlaySe(GfMenuSeId_SubMenuOpen);
				}
			}
			else if (Event.Action == ui::InputActionType_Action2)
			{
				GfQuestHandle QuestHandle = This->DetailsQuestRef->GetQuestHandle();

				if (not GfQuestUtil::IsComplete(QuestHandle))
				{
					This->ActivateQuestHandle = QuestHandle;
					This->Sequence.Call(&GfMenuObjQuestList::SeqActivateStart);

					DisableInput(DetailLayAcc);
				}
			}

			break;
		}
		case GfMenuObjEvent_QuestListOpenDetails::EventType:
		{
			const GfMenuObjEvent_QuestListOpenDetails& Event = InEvent.As<GfMenuObjEvent_QuestListOpenDetails>();

			This->DetailsQuestRef->SetQuestHandle(Event.QuestHandle);

			bComplete = GfQuestUtil::IsComplete(Event.QuestHandle);

			DetailLayAcc[LAY_detail_summary].SetDisp(not bComplete);
			DetailLayAcc[LAY_detail_result].SetDisp(bComplete);
			DetailLayAcc[TXT_detail_complete].SetDisp(bComplete);

			if (not bComplete)
			{
				for (uint32 i = 0; i < GF_QUEST_TASK_MAX; ++i)
				{
					GfQuestTaskLogInfo TaskLogInfo;

					if (GfQuestTaskUtil::GetLogInfo(TaskLogInfo, Event.QuestHandle, i))
					{
						DetailLayAcc[LAY_detail_task_status$(i)].SetDisp(true);
						DetailLayAcc[IMG_detail_task_st$(i)].SetImageIndex(TaskLogInfo.bComplete ? 0 : 1);
					}
					else
					{
						DetailLayAcc[LAY_detail_task_status$(i)].SetDisp(false);
					}
				}

				mm::InlineVector<uint16, 3> RequiredCharIds;

				GfQuestUtil::GetRequiredCharacters(RequiredCharIds, Event.QuestHandle);

				DetailLayAcc[IMG_detail_cond_member].SetDisp(not RequiredCharIds.IsEmpty());
			}

			DetailLayAcc[LAY_detail_task_list].SetDisp(not bComplete);

			StartControl(DetailLayAcc, GfMenuControlBuilder()
				.Motion("cmn_fade_motion_lr", "fade_in_l")
				.StartDefault()
				.EventParam(1));

			GfMenuObjQuestReward::Open(This->RewardCallContext, false);

			break;
		}
		case GfMenuObjEvent_Close::EventType:
		{
			StartControl(DetailLayAcc, GfMenuControlBuilder()
				.Motion("cmn_fade_motion_lr", "fade_out_l")
				.StartDefault()
				.EndDefault()
				.EndHide()
				.EventParam(2));
			DisableInput(DetailLayAcc);

			GfMenuObjOperationInfo::Remove(DetailLayAcc);

			GfMenuObjUtil::PlaySeCancel();

			break;
		}
		case GfMenuObjEvent_QuestListSuspend::EventType:
		{
			StartControl(DetailLayAcc[LAY_detail_main], GfMenuControlBuilder()
				.Motion("cmn_fade_motion_lr", "fade_out_l")
				.EndDefault()
				.EndHide());
			DisableInput(DetailLayAcc);

			GfMenuObjOperationInfo::Remove(DetailLayAcc);

			break;
		}
		case GfMenuObjEvent_QuestListResume::EventType:
		{
			StartControl(DetailLayAcc[LAY_detail_main], GfMenuControlBuilder()
				.Motion("cmn_fade_motion_lr", "fade_in_l")
				.EventObj(DetailLayAcc)
				.EventParam(1));

			break;
		}
		case GfMenuObjEvent_QuestListReturn::EventType:
		{
			if (This->DetailsQuestRef->GetQuestHandle() != GfQuestManager::GetCurrentQuest())
			{
				GfMenuObjOperationInfo::SetActionText(DetailLayAcc, ui::InputActionType_Action2, 0);
			}
			else if (not This->OpenQuestHandle)
			{
				GfMenuObjOperationInfo::SetActionText(DetailLayAcc, ui::InputActionType_Action2, 1);
			}
			else
			{
				GfMenuObjOperationInfo::SetActionText(DetailLayAcc, ui::InputActionType_Action2, 2);
			}

			EnableInput(DetailLayAcc);

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}

void GfMenuObjQuestList::TaskListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc TaskLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			DisableInput(TaskLayAcc);

			TaskLayAcc.SetDisp(false);

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (Event.Param == 1)
			{
				EnableInput(TaskLayAcc);

				GfMenuObjOperationInfo::Add(TaskLayAcc);
			}

			break;
		}
		case ui::ObjEvent_InputAction::EventType:
		{
			const ui::ObjEvent_InputAction& Event = InEvent.As<ui::ObjEvent_InputAction>();

			if (Event.Action == ui::InputActionType_Cancel)
			{
				SendEvent(TaskLayAcc, GfMenuObjEvent_Close());
				SendEvent(TaskLayAcc.GetParentHandle(), GfMenuObjEvent_QuestListResume());

				GfMenuObjUtil::PlaySe(GfMenuSeId_SubMenuClose);
			}

			break;
		}
		case GfMenuObjEvent_Open::EventType:
		{
			StartControl(TaskLayAcc, GfMenuControlBuilder()
				.Motion("cmn_fade_motion_lr", "fade_in_l")
				.EventParam(1));

			GfQuestHandle QuestHandle = This->DetailsQuestRef->GetQuestHandle();

			if (GfQuestHandle ProgressQuestHandle = GfQuestUtil::GetProgressQuest(QuestHandle))
			{
				QuestHandle = ProgressQuestHandle;
			}

			mm::InlineVector<uint16, 3> RequiredCharIds;

			GfQuestUtil::GetRequiredCharacters(RequiredCharIds, QuestHandle);

			TaskLayAcc[LAY_detail_task_cond_pt].SetDisp(not RequiredCharIds.IsEmpty());

			uint32 TaskCount = GfQuestUtil::GetTaskCount(QuestHandle);
			uint32 ObjCount = TaskLayAcc.CountChildren(LAY_detail_task$);

			This->ItemList->Clear();

			for (uint32 i = 0; i < ObjCount; ++i)
			{
				GfMenuItemInfo ItemInfo;
				bool bDisp = false;

				if (i < TaskCount)
				{
					GfQuestTaskInfo TaskInfo = GfQuestTaskUtil::GetInfo(QuestHandle, i);

					if (not GfQuestTaskUtil::IsHideUI(TaskInfo))
					{
						GfQuestTaskLogInfo LogInfo;

						if (GfQuestTaskUtil::GetLogInfo(LogInfo, QuestHandle, i))
						{
							ItemInfo.Type = GfItemUtil::GetType(LogInfo.ItemId);
							ItemInfo.Id = LogInfo.ItemId;
							ItemInfo.Count = 1;

							bDisp = LogInfo.Max != 0;
						}
					}
				}

				This->ItemList->AddItem(ItemInfo, false);

				TaskLayAcc[LAY_detail_task_item$(i)].SetDisp(bDisp);
			}

			break;
		}
		case GfMenuObjEvent_Close::EventType:
		{
			StartControl(TaskLayAcc, GfMenuControlBuilder()
				.Motion("cmn_fade_motion_lr", "fade_out_l")
				.EndDefault()
				.EndHide());
			DisableInput(TaskLayAcc);

			GfMenuObjOperationInfo::Remove(TaskLayAcc);

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}
