#include "GfMenuObjQuestLog.h"

#include "GfGameManager.h"
#include "GfGameScene.h"
#include "GfItemUtil.h"
#include "GfMenuCommon.h"
#include "GfMenuFlags.h"
#include "GfMenuItemAdapter.h"
#include "GfMenuManager.h"
#include "GfMenuObjMainMenu.h"
#include "GfMenuObjQuestList.h"
#include "GfMenuObjQuestReward.h"
#include "GfMenuObjUtil.h"
#include "GfMenuQuestAdapter.h"
#include "GfMenuReferenceAdapter.h"
#include "GfMenuReferenceItem.h"
#include "GfMenuReferenceNumber.h"
#include "GfMenuReferenceQuest.h"
#include "GfPlayFactory.h"
#include "GfQuestListAcc.h"
#include "GfQuestManager.h"
#include "GfQuestTaskUtil.h"
#include "GfQuestUtil.h"
#include "UIO_mnu081_quest_log.h"

#include "fw/PadManager.h"

#include "ui/EventCondition.h"
#include "ui/ObjAcc.h"

static constexpr uint32 COND_ID_TASK_ITEM_NUM = 1;

void GfMenuObjQuestLog::Order(GfMenuCallContext* InCallContext, GfQuestHandle InQuestHandle)
{
	if (CheckCallContextStart(InCallContext))
	{
		ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_QuestLog));

		if (MainLayAcc.IsTerm())
		{
			return;
		}

		ui::ObjAcc OrderLayAcc = MainLayAcc[LAY_order];

		SendEvent(OrderLayAcc, GfMenuObjEvent_QuestLogOpenQuest(InQuestHandle));
		StartCallContext(InCallContext, GfMenuCallContextType_QuestLog, OrderLayAcc);
	}
}

void GfMenuObjQuestLog::Complete(GfMenuCallContext* InCallContext, GfQuestHandle InQuestHandle)
{
	if (CheckCallContextStart(InCallContext))
	{
		ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_QuestLog));

		if (MainLayAcc.IsTerm())
		{
			return;
		}

		ui::ObjAcc CompleteLayAcc = MainLayAcc[LAY_complete];

		SendEvent(CompleteLayAcc, GfMenuObjEvent_QuestLogOpenQuest(InQuestHandle));
		StartCallContext(InCallContext, GfMenuCallContextType_QuestLog, CompleteLayAcc);
	}
}

void GfMenuObjQuestLog::UpdateTask()
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_QuestLog));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc[LAY_log], GfMenuObjEvent_QuestLogUpdateTask());
}

void GfMenuObjQuestLog::OpenLog()
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_QuestLog));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc[LAY_log], GfMenuObjEvent_Open());
}

void GfMenuObjQuestLog::CloseLog()
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_QuestLog));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc[LAY_log], GfMenuObjEvent_Close());
}

void GfMenuObjQuestLog::ChangeActiveQuest()
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_QuestLog));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc[LAY_log], GfMenuObjEvent_QuestLogChangeActiveQuest());
}

void GfMenuObjQuestLog::LockOpen()
{
	GfMenuFlags::Set(GfMenuFlag1_QuestLogLockOpen, true);
}

void GfMenuObjQuestLog::UnlockOpen()
{
	GfMenuFlags::Set(GfMenuFlag1_QuestLogLockOpen, false);
}

GfMenuObjQuestLog::GfMenuObjQuestLog(ui::ObjHandle InRootHandle)
	: GfMenuObj(InRootHandle)
	, TitleSequence(this)
	, LogSequence(this)
	, OrderCompleteSequence(this)
{
}

GfMenuObjQuestLog::~GfMenuObjQuestLog()
{
}

void GfMenuObjQuestLog::Initialize()
{
	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];

	AttachExternalCall(GfMenuCallContextType_QuestLog, MainLayAcc);

	TitleQuestRef <<= GfMenuReferenceQuest::Create(MM_TAG_CALL());
	LogQuestRef <<= GfMenuReferenceQuest::Create(MM_TAG_CALL());
	OrderCompleteQuestRef <<= GfMenuReferenceQuest::Create(MM_TAG_CALL());
	LogTaskIndexRef <<= GfMenuReferenceNumber::Create(MM_TAG_CALL());
	LogTaskCountRef <<= GfMenuReferenceNumber::Create(MM_TAG_CALL());
	LogItemRef <<= GfMenuReferenceItem::Create(MM_TAG_CALL());

	ui::ObjAcc TitleLayAcc = MainLayAcc[LAY_title];

	GfMenuQuestAdapter::CreateFromReference(TitleLayAcc[TXT_title], GfMenuQuestAdapterMode_Text_Title, TitleQuestRef, false);

	CreateListener<TitleListener>(this, TitleLayAcc);

	ui::ObjAcc LogLayAcc = MainLayAcc[LAY_log];

	if (GfMenuQuestAdapter* Adapter = GfMenuQuestAdapter::CreateFromReference(LogLayAcc[TXT_log_info_task], GfMenuQuestAdapterMode_Text_TaskInfo, LogQuestRef, false))
	{
		Adapter->SetIndexReference(LogTaskIndexRef);
	}

	if (GfMenuQuestAdapter* Adapter = GfMenuQuestAdapter::CreateFromReference(LogLayAcc[TXT_log_info_task_item_num], GfMenuQuestAdapterMode_Num_TaskCount, LogQuestRef, true))
	{
		Adapter->SetIndexReference(LogTaskIndexRef);
	}

	if (GfMenuQuestAdapter* Adapter = GfMenuQuestAdapter::CreateFromReference(LogLayAcc[TXT_log_info_task_item_max], GfMenuQuestAdapterMode_Num_TaskMax, LogQuestRef, false))
	{
		Adapter->SetIndexReference(LogTaskIndexRef);
	}

	if (GfMenuQuestAdapter* Adapter = GfMenuQuestAdapter::CreateFromReference(LogLayAcc[IMG_log_cond], GfMenuQuestAdapterMode_Disp_TaskHasConditions, LogQuestRef, false))
	{
		Adapter->SetIndexReference(LogTaskIndexRef);
	}

	GfMenuItemAdapter::CreateFromReference(LogLayAcc[TXT_log_info_task_item], GfMenuItemAdapterMode_Text_Name, LogItemRef, false);

	if (GfMenuReferenceAdapter* Adapter = GfMenuReferenceAdapter::Create(LogLayAcc[TXT_log_info_task_page_num], LogTaskIndexRef, true))
	{
		Adapter->SetNumberOffset(1);
	}

	GfMenuReferenceAdapter::Create(LogLayAcc[TXT_log_info_task_page_max], LogTaskCountRef, true);

	CreateListener<LogListener>(this, LogLayAcc);
	AddNumberEventCondition(LogLayAcc, LogLayAcc[TXT_log_info_task_item_num], COND_ID_TASK_ITEM_NUM, 0);

	LogLayAcc[IMG_log_base].StartAnimation("log_fade_in");
	LogLayAcc[LAY_log_index$01].SetDisp(true);

	ui::ObjAcc OrderLayAcc = MainLayAcc[LAY_order];

	CreateListener<OrderListener>(this, OrderLayAcc);

	ui::ObjAcc CompleteLayAcc = MainLayAcc[LAY_complete];

	GfMenuQuestAdapter::CreateFromReference(CompleteLayAcc[TXT_comp_ret_win_title], GfMenuQuestAdapterMode_Text_Title, OrderCompleteQuestRef, false);
	GfMenuQuestAdapter::CreateFromReference(CompleteLayAcc[TXT_comp_ret_win_result], GfMenuQuestAdapterMode_Text_Result, OrderCompleteQuestRef, false);
	GfMenuQuestAdapter::CreateFromReference(CompleteLayAcc[IMG_comp_ret_thumb], GfMenuQuestAdapterMode_Img_Icon, OrderCompleteQuestRef, false);

	CreateListener<CompleteListener>(this, CompleteLayAcc);

	LogLayAcc.SetScaleAnchor(ui::ObjScaleAnchor_RightBottom);

	GfMenuObj::Initialize();
}

void GfMenuObjQuestLog::Update()
{
	TitleSequence.Update();
	LogSequence.Update();
	OrderCompleteSequence.Update();

	GfQuestHandle TaskLogQuestHandle = GfGameScene::GetTaskLogQuestHandle();

	if (LogQuestRef->GetQuestHandle() != TaskLogQuestHandle)
	{
		LogQuestRef->SetQuestHandle(TaskLogQuestHandle);

		ChangeActiveQuest();
	}

	RootAcc[LAY_log_to_detail_main].SetAlpha(GfGameManager::IsEnableOpenMainMenu() ? 1.0f : 0.5f);
}

void GfMenuObjQuestLog::SetupLog()
{
	GfQuestHandle QuestHandle = LogQuestRef->GetQuestHandle();

	bLogDetailEnable = GfQuestUtil::IsDispUI(QuestHandle);

	if (bLogOpen)
	{
		RootAcc[LAY_log_to_detail].SetDisp(bLogDetailEnable);

		GfMenuManager::SetEnableQuestOpen(bLogDetailEnable);
	}

	TaskCount = GfQuestUtil::GetTaskCount(QuestHandle);

	uint32 DispTaskCount = TaskCount;

	for (uint32 i = 0; i < TaskCount; ++i)
	{
		GfQuestTaskInfo TaskInfo(QuestHandle, i);

		if (GfQuestTaskUtil::IsHideUI(TaskInfo))
		{
			DispTaskCount--;
		}
	}

	LogTaskIndexRef->SetValue(0);
	LogTaskCountRef->SetValue(DispTaskCount);
}

void GfMenuObjQuestLog::SetupLogItem()
{
	GfQuestTaskLogInfo TaskLogInfo;

	GfQuestTaskUtil::GetLogInfo(TaskLogInfo, LogQuestRef->GetQuestHandle(), LogTaskIndexRef->GetValue());

	GfMenuItemInfo ItemInfo;

	ItemInfo.Type = GfItemUtil::GetType(TaskLogInfo.ItemId);
	ItemInfo.Id = TaskLogInfo.ItemId;
	ItemInfo.Count = 1;

	LogItemRef->SetItemInfo(GfMenuItemInfo(ItemInfo));

	RootAcc[LAY_log_info_task_item].SetDisp(TaskLogInfo.Max != 0);
}

void GfMenuObjQuestLog::SetupLogClear()
{
	GfQuestTaskInfo TaskInfo = GfQuestTaskUtil::GetInfo(LogQuestRef->GetQuestHandle(), LogTaskIndexRef->GetValue());

	RootAcc[IMG_log_complete].SetImageIndex(GfQuestTaskUtil::IsCompleteFlag(TaskInfo) ? 0 : 1);
}

bool GfMenuObjQuestLog::SeqLogIn(uint32& InOutState)
{
	ui::ObjAcc LogLayAcc = RootAcc[LAY_log];

	if (InOutState == 0)
	{
		LogLayAcc.SetDisp(true);

		StartPresetControl(LogLayAcc, GfMenuPresetControlBuilder()
			.Right()
			.In()
			.EndKeepSlot()
			.Slot(GetControlHandle(LogLayAcc)));

		InOutState++;

		return false;
	}

	if (IsControlBusy(LogLayAcc))
	{
		return false;
	}

	LogSequence.Call(&GfMenuObjQuestLog::SeqLogStart);

	return true;
}

bool GfMenuObjQuestLog::SeqLogStart()
{
	ui::ObjAcc LogLayAcc = RootAcc[LAY_log];

	EnableInput(LogLayAcc);

	return true;
}

bool GfMenuObjQuestLog::SeqLogOpen(uint32& InOutState)
{
	ui::ObjAcc LogLayAcc = RootAcc[LAY_log];

	if (InOutState == 0)
	{
		LogSequence.Animate(LogLayAcc[IMG_log_base], "info_fade_in");

		LogLayAcc[LAY_log_info].SetDisp(true);
		LogLayAcc[LAY_log_index$02].SetDisp(true);

		if (bLogDetailEnable)
		{
			LogLayAcc[LAY_log_to_detail].SetDisp(true);
		}

		StartControl(LogLayAcc[LAY_log_info], GfMenuControlBuilder()
			.Motion("cmn_fade_motion_lr", "fade_in_r")
			.StartDefault()
			.EndDefault());
		StartControl(LogLayAcc[LAY_log_index$02], GfMenuControlBuilder()
			.Motion("cmn_fade_motion_lr", "fade_in_r")
			.StartDefault()
			.EndDefault());

		if (bLogDetailEnable)
		{
			StartControl(LogLayAcc[LAY_log_to_detail], GfMenuControlBuilder()
				.Motion("cmn_fade_motion_lr", "fade_in_r")
				.StartDefault()
				.EndDefault());
		}
		else
		{
			LogLayAcc[LAY_log_to_detail].SetDisp(false);
		}

		SetupLogClear();
		SetupLogItem();

		LogLayAcc[LAY_log_index$01].SetDisp(false);

		InOutState++;

		return false;
	}

	if (LogLayAcc[IMG_log_base].IsPlayingAnimation())
	{
		return false;
	}

	bLogOpen = true;

	EnableInput(LogLayAcc);

	return true;
}

bool GfMenuObjQuestLog::SeqLogNext()
{
	ui::ObjAcc LogLayAcc = RootAcc[LAY_log];

	LogControlHandle = StartControl(LogLayAcc[LAY_log_info], GfMenuControlBuilder()
		.Motion("cmn_fade_motion_lr", "fade_in_r")
		.StartDefault());

	SetupLogClear();
	SetupLogItem();

	LogSequence.Call(&GfMenuObjQuestLog::SeqLogNextWaitInfo);
	LogSequence.Call(&GfMenuObjQuestLog::SeqLogNextEnd);

	return true;
}

bool GfMenuObjQuestLog::SeqLogNextWaitInfo()
{
	if (IsControlBusy(LogControlHandle))
	{
		return false;
	}

	return true;
}

bool GfMenuObjQuestLog::SeqLogNextEnd()
{
	ui::ObjAcc LogLayAcc = RootAcc[LAY_log];

	EnableInput(LogLayAcc);

	return true;
}

bool GfMenuObjQuestLog::SeqLogClose()
{
	ui::ObjAcc LogLayAcc = RootAcc[LAY_log];

	LogLayAcc[LAY_log_info].SetDisp(false);
	LogLayAcc[LAY_log_to_detail].SetDisp(false);
	LogLayAcc[LAY_log_index$02].SetDisp(false);
	LogLayAcc[LAY_log_index$01].SetDisp(true);

	LogControlHandle = StartControl(LogLayAcc[LAY_log_index$01], GfMenuControlBuilder()
		.Motion("cmn_fade_motion_lr", "fade_in_r")
		.StartDefault()
		.EndDefault());

	LogSequence.Animate(LogLayAcc[IMG_log_base], "info_fade_out");
	LogSequence.Call(&GfMenuObjQuestLog::SeqLogCloseEnd);

	return true;
}

bool GfMenuObjQuestLog::SeqLogCloseEnd()
{
	ui::ObjAcc LogLayAcc = RootAcc[LAY_log];

	EnableInput(LogLayAcc);

	bLogOpen = false;

	return true;
}

bool GfMenuObjQuestLog::SeqLogOut(uint32& InOutState)
{
	ui::ObjAcc LogLayAcc = RootAcc[LAY_log];

	if (InOutState == 0)
	{
		StartPresetControl(LogLayAcc, GfMenuPresetControlBuilder()
			.Right()
			.Out()
			.EndKeepSlot()
			.Slot(GetControlHandle(LogLayAcc)));

		InOutState++;

		return false;
	}

	if (IsControlBusy(LogLayAcc))
	{
		return false;
	}

	return true;
}

bool GfMenuObjQuestLog::SeqTitleStart()
{
	ui::ObjAcc TitleBaseImgAcc = RootAcc[IMG_title_base];
	bool bScenario = GfQuestListAcc::GetCategory(TitleQuestRef->GetQuestHandle()) == GfQuestCategory_Scenario;

	TitleBaseImgAcc.StartAnimation(bScenario ? "start_scenario" : "start");

	TitleSequence.Wait(20);
	TitleSequence.Call(&GfMenuObjQuestLog::SeqTitleFadeInText);
	TitleSequence.Call(bScenario ? &GfMenuObjQuestLog::SeqTitleFadeInScenario : &GfMenuObjQuestLog::SeqTitleFadeInNormal);
	TitleSequence.Wait(119);
	TitleSequence.Call(bScenario ? &GfMenuObjQuestLog::SeqTitleFadeOutScenario : &GfMenuObjQuestLog::SeqTitleFadeOutNormal);
	TitleSequence.Call(&GfMenuObjQuestLog::SeqTitleEndWait);

	if (bTitleOrder)
	{
		TitleSequence.Call(&GfMenuObjQuestLog::SeqOrderActivation);
	}

	TitleBaseImgAcc.SetDisp(true);

	return true;
}

bool GfMenuObjQuestLog::SeqTitleFadeInText()
{
	StartControl(RootAcc[TXT_title], GfMenuControlBuilder()
		.Duration(0.2f)
		.FadeIn());

	if (not bTitleOrder)
	{
		GfMenuObjUtil::PlayJingle(GfMenuBgmId_JingleQuestComplete);
	}

	return true;
}

bool GfMenuObjQuestLog::SeqTitleFadeInScenario()
{
	StartControl(RootAcc[TXT_title_sub_scenario], GfMenuControlBuilder()
		.Duration(0.2f)
		.FadeIn());

	return true;
}

bool GfMenuObjQuestLog::SeqTitleFadeInNormal()
{
	StartControl(RootAcc[TXT_title_sub_normal], GfMenuControlBuilder()
		.Duration(0.2f)
		.FadeIn());

	return true;
}

bool GfMenuObjQuestLog::SeqTitleFadeOutScenario()
{
	StartControl(RootAcc[TXT_title], GfMenuControlBuilder()
		.Duration(0.2f)
		.FadeOut()
		.EndHide());
	StartControl(RootAcc[TXT_title_sub_scenario], GfMenuControlBuilder()
		.Duration(0.2f)
		.FadeOut()
		.EndHide());

	return true;
}

bool GfMenuObjQuestLog::SeqTitleFadeOutNormal()
{
	StartControl(RootAcc[TXT_title], GfMenuControlBuilder()
		.Duration(0.2f)
		.FadeOut()
		.EndHide());
	StartControl(RootAcc[TXT_title_sub_normal], GfMenuControlBuilder()
		.Duration(0.2f)
		.FadeOut()
		.EndHide());

	return true;
}

bool GfMenuObjQuestLog::SeqTitleEndWait()
{
	ui::ObjAcc TitleBaseImgAcc = RootAcc[IMG_title_base];

	if (TitleBaseImgAcc.IsPlayingAnimation())
	{
		return false;
	}

	TitleBaseImgAcc.SetDisp(false);

	return true;
}

bool GfMenuObjQuestLog::SeqOrderActivation(uint32& InOutState)
{
	if (InOutState == 0)
	{
		GfMenuManager::OpenCommonWindow(GfMenuCommonWindowId_SetActiveQuest);

		InOutState++;

		return false;
	}

	if (GfMenuManager::IsOpenCommonWindow())
	{
		return false;
	}

	if (not GfMenuManager::GetCommonWindowResult())
	{
		GfQuestManager::SetCurrentQuest(TitleQuestRef->GetQuestHandle());
	}

	SendEvent(RootAcc[LAY_order], GfMenuObjEvent_QuestLogEnd());

	return true;
}

bool GfMenuObjQuestLog::SeqOrderStart()
{
	StartControl(RootAcc[TXT_order], GfMenuControlBuilder()
		.Motion("sample", "fadein"));

	OrderCompleteSequence.Wait(55);
	OrderCompleteSequence.Call(&GfMenuObjQuestLog::SeqOrderWaitControl);

	GfMenuObjUtil::PlayJingle(GfMenuBgmId_JingleQuestOrder);

	return true;
}

bool GfMenuObjQuestLog::SeqOrderWaitControl()
{
	if (IsControlBusy(RootAcc[TXT_order]))
	{
		return false;
	}

	StartControl(RootAcc[TXT_order], GfMenuControlBuilder()
		.Motion("cmn_fade_motion_zoom", "fade_out")
		.EndDefault()
		.EndHide());

	OrderCompleteSequence.Call(&GfMenuObjQuestLog::SeqOrderWait);

	return true;
}

bool GfMenuObjQuestLog::SeqOrderWait()
{
	if (IsControlBusy(RootAcc[TXT_order]))
	{
		return false;
	}

	return true;
}

bool GfMenuObjQuestLog::SeqCompleteStart()
{
	RootAcc[IMG_complete_base].StartAnimation("start");
	RootAcc[IMG_complete_eff].StartAnimation("start");

	StartControl(RootAcc[TXT_complete], GfMenuControlBuilder()
		.Motion("sample", "fadein"));

	OrderCompleteSequence.Wait(54);
	OrderCompleteSequence.Call(&GfMenuObjQuestLog::SeqCompleteWaitControl);

	return true;
}

bool GfMenuObjQuestLog::SeqCompleteWaitControl()
{
	if (IsControlBusy(RootAcc[TXT_complete]))
	{
		return false;
	}

	StartControl(RootAcc[TXT_complete], GfMenuControlBuilder()
		.Motion("cmn_fade_motion_zoom", "fade_out")
		.EndDefault()
		.EndHide());

	OrderCompleteSequence.Call(&GfMenuObjQuestLog::SeqCompleteWait);

	return true;
}

bool GfMenuObjQuestLog::SeqCompleteWait()
{
	if (RootAcc[IMG_complete_base].IsPlayingAnimation())
	{
		return false;
	}

	if (RootAcc[IMG_complete_eff].IsPlayingAnimation())
	{
		return false;
	}

	SendEvent(RootAcc[LAY_complete], GfMenuObjEvent_QuestLogEnd());

	return true;
}

void GfMenuObjQuestLog::TitleListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc TitleLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			TitleLayAcc.SetDisp(false);

			break;
		}
		case GfMenuObjEvent_QuestLogOpenQuest::EventType:
		{
			const GfMenuObjEvent_QuestLogOpenQuest& Event = InEvent.As<GfMenuObjEvent_QuestLogOpenQuest>();

			This->TitleQuestRef->SetQuestHandle(Event.QuestHandle);

			This->TitleSequence.Clear();
			This->TitleSequence.Call(&GfMenuObjQuestLog::SeqTitleStart);

			TitleLayAcc.SetDisp(true);

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}

void GfMenuObjQuestLog::LogListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc LogLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			DisableInput(LogLayAcc);
			SetInputActionEnable(LogLayAcc, ui::InputActionType_Action2, false);

			GfMenuManager::SetEnableQuestOpen(false);

			LogLayAcc.SetDisp(false);

			break;
		}
		case ui::ObjEvent_InputAction::EventType:
		{
			const ui::ObjEvent_InputAction& Event = InEvent.As<ui::ObjEvent_InputAction>();

			if (Event.Action == ui::InputActionType_Action1)
			{
				if (not GfMenuFlags::Get(GfMenuFlag1_QuestLogLockOpen) and GfMenuManager::IsFieldHudInputEnable())
				{
					DisableInput(LogLayAcc);

					if (This->bLogOpen)
					{
						GfQuestHandle QuestHandle = This->LogQuestRef->GetQuestHandle();
						uint32 TaskIndex = This->LogTaskIndexRef->GetValue();

						for (uint32 i = TaskIndex + 1; i < This->TaskCount; ++i)
						{
							GfQuestTaskInfo TaskInfo(QuestHandle, i);

							if (not GfQuestTaskUtil::IsHideUI(TaskInfo))
							{
								TaskIndex = i;

								break;
							}
						}

						if (This->LogTaskIndexRef->GetValue() == TaskIndex)
						{
							GfMenuObjUtil::PlaySe(GfMenuSeId_QuestLogOpenClose);

							This->LogSequence.Call(&GfMenuObjQuestLog::SeqLogClose);

							SetInputActionEnable(LogLayAcc, ui::InputActionType_Action2, false);

							GfMenuManager::SetEnableQuestOpen(false);

							This->LogTaskIndexRef->SetValue(0);
						}
						else
						{
							GfMenuObjUtil::PlaySe(GfMenuSeId_QuestLogNext);

							This->LogSequence.Call(&GfMenuObjQuestLog::SeqLogNext);

							This->LogTaskIndexRef->SetValue(TaskIndex);
						}
					}
					else
					{
						GfMenuObjUtil::PlaySe(GfMenuSeId_QuestLogOpenClose);

						This->LogSequence.Call(&GfMenuObjQuestLog::SeqLogOpen);

						SetInputActionEnable(LogLayAcc, ui::InputActionType_Action2, true);

						GfMenuManager::SetEnableQuestOpen(This->bLogDetailEnable);
					}
				}
			}
			else if (Event.Action == ui::InputActionType_Action2)
			{
				if (This->bLogOpen and This->bLogDetailEnable and not ui::Util::GetPadData().Button.Test(ml::PadButton_R1))
				{
					if (GfGameManager::IsEnableOpenMainMenu())
					{
						GfMenuObjMainMenu::SetOpenCategory(GfMainMenuCategory_Quests);
						GfMenuObjQuestList::SetOpenQuest(This->LogQuestRef->GetQuestHandle());
						GfMenuObjUtil::PlaySe(GfMenuSeId_OpenMenu);
						GfPlayFactory::CreateOpenMainMenu(GfMainMenuType_Root);
					}
					else
					{
						GfMenuObjUtil::PlaySeCancel();
					}
				}
			}

			break;
		}
		case ui::ObjEvent_Condition::EventType:
		{
			const ui::ObjEvent_Condition& Event = InEvent.As<ui::ObjEvent_Condition>();

			if (Event.Result == ui::EventConditionResult_NumberChanged)
			{
				if (Event.Id == COND_ID_TASK_ITEM_NUM and Event.Value > 0)
				{
					StartControl(LogLayAcc[LAY_log_info_task_item], GfMenuControlBuilder()
						.Duration(0.2f)
						.Curve(ui::CurveType_Sin180)
						.ScaleAdd(0.5f)
						.StartDefault());
				}
			}

			break;
		}
		case GfMenuObjEvent_Open::EventType:
		{
			if (not This->bLogIn and not This->LogSequence.IsFull())
			{
				This->LogSequence.Call(&GfMenuObjQuestLog::SeqLogIn);

				This->bLogIn = true;
			}

			break;
		}
		case GfMenuObjEvent_Close::EventType:
		{
			if (This->bLogIn and not This->LogSequence.IsFull())
			{
				DisableInput(LogLayAcc);

				This->LogSequence.Call(&GfMenuObjQuestLog::SeqLogOut);

				This->bLogIn = false;
			}

			break;
		}
		case GfMenuObjEvent_QuestLogChangeActiveQuest::EventType:
		{
			This->SetupLog();
			This->SetupLogItem();
			This->SetupLogClear();

			break;
		}
		case GfMenuObjEvent_QuestLogUpdateTask::EventType:
		{
			This->SetupLogItem();
			This->SetupLogClear();

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}

void GfMenuObjQuestLog::OrderListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc OrderLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			OrderLayAcc.SetDisp(false);

			DisableInput(OrderLayAcc);

			break;
		}
		case GfMenuObjEvent_QuestLogOpenQuest::EventType:
		{
			const GfMenuObjEvent_QuestLogOpenQuest& Event = InEvent.As<GfMenuObjEvent_QuestLogOpenQuest>();

			This->bTitleOrder = true;

			SendEvent(OrderLayAcc.SearchSibling(LAY_title), Event);

			This->OrderCompleteQuestRef->SetQuestHandle(Event.QuestHandle);

			This->OrderCompleteSequence.Clear();
			This->OrderCompleteSequence.Wait(75);
			This->OrderCompleteSequence.Call(&GfMenuObjQuestLog::SeqOrderStart);

			OrderLayAcc.SetDisp(true);

			break;
		}
		case GfMenuObjEvent_QuestLogEnd::EventType:
		{
			This->OrderCompleteQuestRef->SetQuestHandle(GfQuestHandle());

			TermCallContext(OrderLayAcc);

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}

void GfMenuObjQuestLog::CompleteListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc CompleteLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			CompleteLayAcc.SetDisp(false);

			DisableInput(CompleteLayAcc);

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (Event.Param == 1)
			{
				EnableInput(CompleteLayAcc);
			}
			else if (Event.Param == 2)
			{
				This->OrderCompleteQuestRef->SetQuestHandle(GfQuestHandle());

				TermCallContext(CompleteLayAcc);

				CompleteLayAcc.SetDisp(false);
			}

			break;
		}
		case ui::ObjEvent_InputAction::EventType:
		{
			const ui::ObjEvent_InputAction& Event = InEvent.As<ui::ObjEvent_InputAction>();

			if (Event.Action == ui::InputActionType_Confirm)
			{
				StartControl(CompleteLayAcc[LAY_comp_result], GfMenuControlBuilder()
					.Motion("cmn_fade_motion_lr", "fade_out_l")
					.EndDefault()
					.EndHide()
					.EventObj(CompleteLayAcc)
					.EventParam(2));
				DisableInput(CompleteLayAcc);

				GfMenuObjUtil::PlaySeConfirm();
			}

			break;
		}
		case GfMenuObjEvent_QuestLogOpenQuest::EventType:
		{
			const GfMenuObjEvent_QuestLogOpenQuest& Event = InEvent.As<GfMenuObjEvent_QuestLogOpenQuest>();

			if (not This->CompleteRewardCallContext)
			{
				This->CompleteRewardCallContext <<= GfMenuCallContext::Create(MM_TAG_CALL());

				GfMenuObjQuestRewardParams Params;

				Params.QuestRef = This->OrderCompleteQuestRef;
				Params.LayoutObjHandle = CompleteLayAcc[LAY_comp_ret_reward];

				GfMenuObjQuestReward::Create(This->CompleteRewardCallContext, Params, false);
			}

			This->bTitleOrder = false;

			SendEvent(CompleteLayAcc.SearchSibling(LAY_title), Event);

			This->OrderCompleteQuestRef->SetQuestHandle(Event.QuestHandle);

			This->OrderCompleteSequence.Clear();
			This->OrderCompleteSequence.Wait(75);
			This->OrderCompleteSequence.Call(&GfMenuObjQuestLog::SeqCompleteStart);

			GfMenuObjQuestReward::Open(This->CompleteRewardCallContext, false);

			CompleteLayAcc.SetDisp(true);

			break;
		}
		case GfMenuObjEvent_QuestLogEnd::EventType:
		{
			StartControl(CompleteLayAcc[LAY_comp_result], GfMenuControlBuilder()
				.Motion("cmn_fade_motion_lr", "fade_in_l")
				.StartDefault()
				.EventObj(CompleteLayAcc)
				.EventParam(1));

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}
