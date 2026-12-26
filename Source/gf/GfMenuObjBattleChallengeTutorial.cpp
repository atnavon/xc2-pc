#include "GfMenuObjBattleChallengeTutorial.h"

#include "GfBdat_MNU_Tutorial_Chbtl.h"
#include "GfBdat_MSG_menu_tutorial_chbtl.h"
#include "GfGameCondition.h"
#include "GfMenuCallContext.h"
#include "GfMenuIdList.h"
#include "GfMenuObjBattleTime.h"
#include "GfMenuObjOperationInfo.h"
#include "GfMenuObjUtil.h"
#include "UIO_dlc108_btlch_tutorial.h"

#include "bdat/Sheet.h"

#include "ui/Manager.h"
#include "ui/ObjAcc.h"
#include "ui/ObjPluginFit.h"
#include "ui/Str.h"
#include "ui/Util.h"

GfMenuObjBattleChallengeTutorial::GfMenuObjBattleChallengeTutorial(ui::ObjHandle InRootHandle)
	: GfMenuObj(InRootHandle)
	, Sequence(this)
{
	TelopCallContext <<= GfMenuCallContext::Create(MM_TAG_CALL());
	TutorialIdList <<= GfMenuIdList::Create(MM_TAG_CALL());
}

GfMenuObjBattleChallengeTutorial::~GfMenuObjBattleChallengeTutorial()
{
}

void GfMenuObjBattleChallengeTutorial::Initialize()
{
	RootAcc.SetPriority(ui::Util::GetGroupPriority(ui::GroupType_Movie));

	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];
	ui::ObjAcc TutorialLayAcc = MainLayAcc[LAY_tutorial];

	CreateListener<TutorialListener>(this, TutorialLayAcc);

	GfMenuObjUtil::CreateFitPlugin(MainLayAcc[IMG_text_bg], MainLayAcc[LAY_text], ui::ObjFitFlag_None);

	DisableInput(TutorialLayAcc);

	ui::ObjAcc ListLayAcc = MainLayAcc[LAY_list];

	ui::ListInfoParams TutorialIdListParams;

	TutorialIdListParams.PageRowSize = ListLayAcc.CountChildren(LAY_list_item$);
	TutorialIdListParams.bPageScroll = true;

	TutorialIdList->Initialize(GfMem_Program, TutorialIdListParams);

	GfMenuObjUtil::CreateScrollbarPlugin(ListLayAcc[IMG_list_scroll_bar], TutorialIdList, IMG_list_scroll_base, true);

	CreateListener<ListListener>(this, ListLayAcc);
	SendEvent(ListLayAcc, GfMenuObjEvent_Open());

	GfMenuObj::Initialize();
}

void GfMenuObjBattleChallengeTutorial::Update()
{
	Sequence.Update();
}

void GfMenuObjBattleChallengeTutorial::RefreshList()
{
	ui::ObjAcc ListLayAcc = RootAcc[LAY_list];

	for (uint32 i = 0; i < TutorialIdList->GetPageRowSize(); ++i)
	{
		uint32 TutorialId = TutorialIdList->GetId(i, true);
		ui::ObjAcc ItemLayAcc = ListLayAcc[LAY_list_item$(i)];

		ItemLayAcc.SetDisp(TutorialId != 0);

		if (TutorialId)
		{
			ItemLayAcc[TXT_list_item_text$(i)].SetText(ui::Str(menu_tutorial_chbtl, MNU_Tutorial_Chbtl_title(TutorialId)));
		}

		ItemLayAcc[IMG_list_item_cursor$(i)].SetDisp(i == TutorialIdList->GetIndex(true));
	}
}

bool GfMenuObjBattleChallengeTutorial::SeqWaitLoading()
{
	if (ui::Manager::Get().IsLoading())
	{
		return false;
	}

	return true;
}

bool GfMenuObjBattleChallengeTutorial::SeqStartTelop()
{
	TelopCallContext->Reset();

	GfMenuObjBattleChallengeTelop::Open(TelopCallContext, TelopMode, TelopWaveIndex);

	Sequence.Call(&GfMenuObjBattleChallengeTutorial::SeqWaitTelop);

	return true;
}

bool GfMenuObjBattleChallengeTutorial::SeqWaitTelop()
{
	if (not TelopCallContext->IsTerm())
	{
		return false;
	}

	Sequence.Wait(4);
	Sequence.Call(&GfMenuObjBattleChallengeTutorial::SeqStartTelop);

	return true;
}

void GfMenuObjBattleChallengeTutorial::ListListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc ListLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			This->TutorialIdList->Clear();

			for (uint32 IterTutorialId : MNU_Tutorial_Chbtl)
			{
				uint16 ConditionId = MNU_Tutorial_Chbtl_condition(IterTutorialId);

				if (not ConditionId or (ConditionId != 1 and GfGameCondition::IsCondition(ConditionId)))
				{
					This->TutorialIdList->AddId(IterTutorialId);
				}
			}

			This->TutorialIdList->SetIndex(0);

			ListLayAcc.SetDisp(false);

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (Event.Param == 1)
			{
				EnableInput(ListLayAcc);
				ResetInputSelect(ListLayAcc);
				SetupInputSelect(ListLayAcc, This->TutorialIdList);

				GfMenuObjOperationInfo::Add(ListLayAcc);
			}
			else if (Event.Param == 3)
			{
				ui::Manager::Get().TerminateLayer(This->LayerId, true);
			}

			break;
		}
		case ui::ObjEvent_InputSelect::EventType:
		{
			const ui::ObjEvent_InputSelect& Event = InEvent.As<ui::ObjEvent_InputSelect>();

			if (Event.Index != NO_INDEX)
			{
				This->TutorialIdList->SetIndex(Event.Index);

				This->RefreshList();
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
				SendEvent(ListLayAcc.SearchSibling(LAY_tutorial), GfMenuObjEvent_BattleChallengeTutorialOpen(This->TutorialIdList->GetSelectId()));

				SetCommonFadeOut(ListLayAcc, GfMenuCommonFadeType_Alpha, 2);

				GfMenuObjUtil::PlaySeConfirm();
			}
			else if (Event.Action == ui::InputActionType_Cancel)
			{
				SetCommonFadeOut(ListLayAcc, GfMenuCommonFadeType_Alpha, 3);

				GfMenuObjUtil::PlaySeCancel();
			}
			else
			{
				break;
			}

			DisableInput(ListLayAcc);

			GfMenuObjOperationInfo::Remove(ListLayAcc);

			SendEvent(ListLayAcc, GfMenuObjEvent_Close());

			break;
		}
		case GfMenuObjEvent_Open::EventType:
		{
			This->RefreshList();

			SetCommonFadeIn(ListLayAcc, GfMenuCommonFadeType_Alpha, 1);

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}

void GfMenuObjBattleChallengeTutorial::TutorialListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc TutorialLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			TextCount = TutorialLayAcc.CountChildren(LAY_text$);

			TutorialLayAcc.SetDisp(false);

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			switch (Event.Param)
			{
				case 1:
				{
					EnableInput(TutorialLayAcc);

					GfMenuObjOperationInfo::Add(TutorialLayAcc);

					uint32 Index = This->TutorialIdList->GetIndex();

					GfMenuObjOperationInfo::SetActionEnable(TutorialLayAcc, ui::InputActionType_Confirm, false);
					GfMenuObjOperationInfo::SetActionEnable(TutorialLayAcc, ui::InputActionType_Action1, Index < This->TutorialIdList->GetSize() - 1);
					GfMenuObjOperationInfo::SetActionEnable(TutorialLayAcc, ui::InputActionType_Action2, Index != 0);

					break;
				}
				case 2:
				{
					ui::ObjAcc BgLayAcc(TutorialLayAcc.SearchSibling(LAY_bg));
					uint32 BgCount = BgLayAcc.CountChildren(IMG_bg$);

					for (uint32 i = 0; i < BgCount; ++i)
					{
						BgLayAcc[IMG_bg$(i)].SetDisp(false);
					}

					TutorialId = 0;

					break;
				}
				case 3:
				{
					This->TutorialIdList->SetIndex(This->TutorialIdList->GetIndex() + 1);

					SendEvent(TutorialLayAcc, GfMenuObjEvent_BattleChallengeTutorialOpen(This->TutorialIdList->GetSelectId()));

					break;
				}
				case 4:
				{
					This->TutorialIdList->SetIndex(This->TutorialIdList->GetIndex() - 1);

					SendEvent(TutorialLayAcc, GfMenuObjEvent_BattleChallengeTutorialOpen(This->TutorialIdList->GetSelectId()));

					break;
				}
			}

			break;
		}
		case ui::ObjEvent_InputAction::EventType:
		{
			const ui::ObjEvent_InputAction& Event = InEvent.As<ui::ObjEvent_InputAction>();

			if (Event.Action == ui::InputActionType_Cancel)
			{
				SetCommonFadeOut(TutorialLayAcc, GfMenuCommonFadeType_Alpha, 2);

				SendEvent(TutorialLayAcc.SearchSibling(LAY_list), GfMenuObjEvent_Open());

				SetCommonFadeOut(TutorialLayAcc.SearchSibling(LAY_bg), GfMenuCommonFadeType_Alpha);

				GfMenuObjUtil::PlaySeCancel();
			}
			else if (Event.Action == ui::InputActionType_Action2)
			{
				SetCommonFadeOut(TutorialLayAcc, GfMenuCommonFadeType_Alpha, 4);

				GfMenuObjUtil::PlaySeCursor();
			}
			else if (Event.Action == ui::InputActionType_Action1)
			{
				SetCommonFadeOut(TutorialLayAcc, GfMenuCommonFadeType_Alpha, 3);

				GfMenuObjUtil::PlaySeCursor();
			}
			else
			{
				break;
			}

			if (This->Sequence.IsRunning())
			{
				GfMenuObjBattleChallengeTelop::ForceClose();

				This->Sequence.Clear();
			}

			GfMenuObjBattleTime::CloseAll();

			DisableInput(TutorialLayAcc);

			if (Event.Action == ui::InputActionType_Cancel)
			{
				GfMenuObjOperationInfo::Remove(TutorialLayAcc);
			}

			break;
		}
		case GfMenuObjEvent_BattleChallengeTutorialOpen::EventType:
		{
			const GfMenuObjEvent_BattleChallengeTutorialOpen& Event = InEvent.As<GfMenuObjEvent_BattleChallengeTutorialOpen>();

			if (not Event.TutorialId or not MNU_Tutorial_Chbtl->IsValidRowId(Event.TutorialId))
			{
				break;
			}

			uint16 TitleId = MNU_Tutorial_Chbtl_title(Event.TutorialId);

			TutorialLayAcc[TXT_title].SetText(ui::Str(menu_tutorial_chbtl, TitleId));
			TutorialLayAcc[TXT_title_shadow].SetText(ui::Str(menu_tutorial_chbtl, TitleId));

			HookControlEvent(TutorialLayAcc, SetCommonFadeIn(TutorialLayAcc[LAY_title], GfMenuCommonFadeType_Left, 1));

			ui::ObjAcc BgLayAcc(TutorialLayAcc.SearchSibling(LAY_bg));
			uint32 NewBgType = MNU_Tutorial_Chbtl_bg_type(Event.TutorialId);

			if (not TutorialId or BgType != NewBgType)
			{
				SetCommonFadeIn(BgLayAcc[IMG_bg$(NewBgType)], GfMenuCommonFadeType_Alpha);

				if (TutorialId)
				{
					SetCommonFadeOut(BgLayAcc[IMG_bg$(BgType)], GfMenuCommonFadeType_Alpha);
				}

				BgType = NewBgType;

				BgLayAcc.SetAlpha(1.0f);
			}

			bool bTelop = true;

			switch (MNU_Tutorial_Chbtl_use_telop(Event.TutorialId))
			{
				case 1:
					This->TelopMode = GfMenuBattleChallengeTelopMode_Title;
					break;
				case 2:
					This->TelopMode = GfMenuBattleChallengeTelopMode_Success;
					break;
				case 3:
					This->TelopMode = GfMenuBattleChallengeTelopMode_Failed;
					break;
				case 4:
					This->TelopMode = GfMenuBattleChallengeTelopMode_FailedTimeUp;
					break;
				case 5:
					This->TelopMode = GfMenuBattleChallengeTelopMode_Wave;
					This->TelopWaveIndex = 1;
					break;
				case 6:
					This->TelopMode = GfMenuBattleChallengeTelopMode_WaveTimeUp;
					This->TelopWaveIndex = 1;
					break;
				default:
					bTelop = false;
					break;
			}

			if (bTelop)
			{
				This->Sequence.Clear();
				This->Sequence.Call(&GfMenuObjBattleChallengeTutorial::SeqWaitLoading);
				This->Sequence.Call(&GfMenuObjBattleChallengeTutorial::SeqStartTelop);
			}

			if (MNU_Tutorial_Chbtl_use_hud_time(Event.TutorialId) == 1)
			{
				GfMenuObjBattleTime::Open(GfMenuBattleTimeType_Time);
			}

			if (MNU_Tutorial_Chbtl_use_hud_cube(Event.TutorialId) == 1)
			{
				GfMenuObjBattleTime::Open(GfMenuBattleTimeType_Ether);
			}

			for (uint32 i = 0; i < TextCount; ++i)
			{
				int16 WindowY = 0;
				uint16 MessageId = 0;

				switch (i)
				{
					case 0:
						WindowY = MNU_Tutorial_Chbtl_window_y1(Event.TutorialId);
						MessageId = MNU_Tutorial_Chbtl_message1(Event.TutorialId);
						break;
					case 1:
						WindowY = MNU_Tutorial_Chbtl_window_y2(Event.TutorialId);
						MessageId = MNU_Tutorial_Chbtl_message2(Event.TutorialId);
						break;
					case 2:
						WindowY = MNU_Tutorial_Chbtl_window_y3(Event.TutorialId);
						MessageId = MNU_Tutorial_Chbtl_message3(Event.TutorialId);
						break;
				}

				bool bDisp = WindowY != 0;

				if (bDisp)
				{
					TutorialLayAcc[TXT_text$(i)].SetText(ui::Str(menu_tutorial_chbtl, MessageId));
				}

				ui::ObjAcc TextLayAcc = TutorialLayAcc[LAY_text$(i)];

				TextLayAcc.SetDisp(bDisp);

				if (bDisp)
				{
					TextLayAcc.SetPositionY(WindowY);
				}

				TutorialLayAcc[IMG_text_arrow$(i)].SetDisp(false);
			}

			TutorialLayAcc.SetDisp(true);
			TutorialLayAcc.SetAlpha(1.0f);

			TutorialId = Event.TutorialId;

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}
