#include "GfMenuObjTitle.h"

#include "GfBdat_MNU_Msg_ANGInfo.h"
#include "GfBdat_MSG_menu_ang_info.h"
#include "GfBdat_MSG_menu_pc_ms.h"
#include "GfDataDifficulty.h"
#include "GfGameUtil.h"
#include "GfMenuIdList.h"
#include "GfMenuManager.h"
#include "GfMenuMsgList.h"
#include "GfMenuObjCommonText.h"
#include "GfMenuObjOperationInfo.h"
#include "GfMenuObjOptions.h"
#include "GfMenuObjUtil.h"
#include "GfMenuReferenceAdapter.h"
#include "GfSaveDataUtil.h"
#include "UIO_mnu001_title.h"

#include "bdat/Sheet.h"

#include "ml/Device.h"

#include "tl/TitleMain.h"

#include "ui/InputLayer.h"
#include "ui/Obj.h"
#include "ui/ObjAcc.h"
#include "ui/SelectObjList.h"
#include "ui/Str.h"
#include "ui/Util.h"

bool GfMenuObjTitle::Attach(GfMenuCallContext* InCallContext)
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_Title));

	if (MainLayAcc.IsTerm())
	{
		return false;
	}

	StartCallContext(InCallContext, GfMenuCallContextType_Title, MainLayAcc);

	return true;
}

bool GfMenuObjTitle::IsEnableNewGame()
{
	return true;
}

bool GfMenuObjTitle::IsEnableContinue()
{
	return not bNoSaveData;
}

bool GfMenuObjTitle::IsEnableOptions()
{
	return true;
}

bool GfMenuObjTitle::IsEnableEventTheater()
{
	return not bNoSaveData;
}

bool GfMenuObjTitle::IsEnableQuit()
{
	return true;
}

GfMenuObjTitle::GfMenuObjTitle(ui::ObjHandle InRootHandle)
	: GfMenuObj(InRootHandle)
	, Sequence(this)
{
	bNoSaveData = true;

	ui::ListInfoParams SelectDifficultyListParams;

	SelectDifficultyListParams.PageRowSize = 3;

	SelectDifficultyList <<= GfMenuIdList::Create(MM_TAG_CALL());
	SelectDifficultyList->Initialize(GfMem_Program, SelectDifficultyListParams);
	SelectDifficultyCallContext <<= GfMenuCallContext::Create(MM_TAG_CALL());
}

GfMenuObjTitle::~GfMenuObjTitle()
{
}

struct GfMenuTitleEntryInfo
{
	ui::Name ObjName;
	bool(*EnabledCallback)();
};

static constexpr GfMenuTitleEntryInfo EntryInfos[] =
{
	{ TXT_newgame, GfMenuObjTitle::IsEnableNewGame },
	{ TXT_continue, GfMenuObjTitle::IsEnableContinue },
	{ TXT_option, GfMenuObjTitle::IsEnableOptions },
	{ TXT_theater, GfMenuObjTitle::IsEnableEventTheater },
	{ TXT_newgame_adv, GfMenuObjTitle::IsEnableQuit },
};

void GfMenuObjTitle::Initialize()
{
	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];

	CreateListener<MainListener>(this, MainLayAcc);
	AttachExternalCall(GfMenuCallContextType_Title, MainLayAcc);
	MigrateInput(RootAcc[LAY_list], MainLayAcc);
	MigrateInput(RootAcc[LAY_keywait], MainLayAcc);

	bNoSaveData = tl::TitleMain::Get().GetSaveBuffer()->System.Magic != GF_SAVE_DATA_MAGIC;

	MainLayAcc[IMG_Logo].SetDisp(not bNoSaveData);

	EntryObjList <<= ui::SelectObjList::Create(MM_TAG_CALL(), GfMem_Program);
	Entries.Clear();

	MainLayAcc[TXT_newgame_adv].SetText(ui::Str(menu_pc_ms, GfMenuPcMsgId_QuitGame));

	for (uint32 i = 0; i < mm::CountOf(EntryInfos); ++i)
	{
		if (ui::ObjAcc EntryTxtAcc = RootAcc[EntryInfos[i].ObjName])
		{
			if (EntryInfos[i].EnabledCallback())
			{
				Entries.Add(GfMenuTitleEntry(i));
				EntryObjList->AddObj(EntryTxtAcc);
			}
			else
			{
				EntryTxtAcc.SetDisp(false);
			}
		}
	}

	mm::Recti16 PlaceRect1 = MainLayAcc.GetLayoutRect("option");
	mm::Recti16 PlaceRect2 = MainLayAcc.GetLayoutRect("theater");

	GfMenuObjUtil::PlaceObjectsVert(EntryObjList, mm::Recti16::GetCenter(PlaceRect1), PlaceRect2.Y - PlaceRect1.Y);

	MainLayAcc[TXT_version_num].SetText(ui::Str(GfVersionText, false));

	ui::ObjAcc AngInfoLayAcc = MainLayAcc[LAY_ang_info];

	DisableInput(AngInfoLayAcc);

	GfMenuObj::Initialize();
}

void GfMenuObjTitle::Update()
{
	Sequence.Update();
}

void GfMenuObjTitle::SetInputMode(ui::ObjAcc InLayAcc, GfMenuTitleListState InListState)
{
	if (InListState == GfMenuTitleListState_Keywait)
	{
		EnableInput(InLayAcc[LAY_keywait]);
		DisableInput(InLayAcc[LAY_list]);
	}
	else if (InListState == GfMenuTitleListState_List)
	{
		EnableInput(InLayAcc[LAY_list]);
		DisableInput(InLayAcc[LAY_keywait]);
	}
}

void GfMenuObjTitle::SetDispMode(ui::ObjAcc InLayAcc, GfMenuTitleListState InListState)
{
	bool bKeywait = false;
	bool bList = false;

	if (InListState == GfMenuTitleListState_Keywait)
	{
		bKeywait = true;
	}
	else if (InListState == GfMenuTitleListState_List)
	{
		bList = true;
	}

	InLayAcc[LAY_keywait].SetDisp(bKeywait);
	InLayAcc[LAY_list].SetDisp(bList);
}

void GfMenuObjTitle::MoveCursor(ui::ObjAcc InLayAcc, int32 InIndex)
{
	ui::ObjAcc EntryAcc = InLayAcc[EntryInfos[Entries[InIndex]].ObjName];
	ui::ObjAcc CursorAcc = InLayAcc[LAY_Cursor];

	if (EntryAcc and CursorAcc)
	{
		GfMenuObjUtil::DockPos(CursorAcc, EntryAcc, ui::DockMode_Center, false);
	}
}

bool GfMenuObjTitle::SeqSelectDifficulty(uint32& InOutState)
{
	if (InOutState == 0)
	{
		GfMenuCommonTextSelectParams SelectParams;

		SelectDifficultyList->Clear();
		SelectDifficultyList->AddId(GfMenuSelectMsgId_DifficultyEasy);
		SelectDifficultyList->AddId(GfMenuSelectMsgId_DifficultyNormal);

		if (GfGameUtil::IsAdvancedDifficulty())
		{
			SelectDifficultyList->AddId(GfMenuSelectMsgId_DifficultyHard);
		}

		SelectParams.TitleId = GfMenuSelectTitleMsgId_SelectDifficulty;

		if (SelectDifficultyList->GetSize() == 3)
		{
			SelectParams.HeightOffset = 32;
		}
		else
		{
			SelectParams.HeightOffset = 64;
		}

		uint32 InitialMsgId = GfMenuSelectMsgId_DifficultyNormal;

		switch (GfSaveDataUtil::GetValidOptionsData().Difficulty)
		{
			case GfGameDifficulty_Easy:
			{
				InitialMsgId = GfMenuSelectMsgId_DifficultyEasy;

				break;
			}
			case GfGameDifficulty_Hard:
			{
				if (SelectDifficultyList->GetSize() == 3)
				{
					InitialMsgId = GfMenuSelectMsgId_DifficultyHard;
				}

				break;
			}
		}

		for (uint32 i = 0; i < SelectDifficultyList->GetSize(); ++i)
		{
			if (SelectDifficultyList->GetId(i) == InitialMsgId)
			{
				SelectParams.InitialIndex = i;

				break;
			}
		}

		SelectDifficultyCallContext->Reset();

		GfMenuObjCommonText::OpenSubMenu(SelectDifficultyCallContext, SelectDifficultyList, SelectParams);

		InOutState++;

		return false;
	}

	if (not SelectDifficultyCallContext->IsTerm())
	{
		return false;
	}

	bool bContinue = false;
	GfMenuCallContextResult CallResult;

	if (SelectDifficultyCallContext->PopResult(CallResult) and CallResult.Value2 == 0)
	{
		switch (SelectDifficultyList->GetId(CallResult.Value1))
		{
			case GfMenuSelectMsgId_DifficultyNormal:
				GfDataDifficulty::SetDifficulty(GfSaveDataUtil::GetValidOptionsData(), GfGameDifficulty_Normal);
				break;
			case GfMenuSelectMsgId_DifficultyEasy:
				GfDataDifficulty::SetDifficulty(GfSaveDataUtil::GetValidOptionsData(), GfGameDifficulty_Easy);
				break;
			case GfMenuSelectMsgId_DifficultyHard:
				GfDataDifficulty::SetDifficulty(GfSaveDataUtil::GetValidOptionsData(), GfGameDifficulty_Hard);
				break;
		}

		bContinue = true;
	}

	if (bContinue)
	{
		Sequence.Call(&GfMenuObjTitle::SeqTipsDifficulty);
	}
	else
	{
		SendEvent(RootAcc[LAY_main], GfMenuObjEvent_TitleBack());
	}

	return true;
}

bool GfMenuObjTitle::SeqTipsDifficulty(uint32& InOutState)
{
	if (InOutState == 0)
	{
		GfMenuManager::OpenCommonWindow(GfMenuCommonWindowId_NewGameDifficultyTips);

		InOutState++;

		return false;
	}

	if (GfMenuManager::IsOpenCommonWindow())
	{
		return false;
	}

	AddResultCallContext(RootAcc[LAY_main], SelectEntry);

	return true;
}

bool GfMenuObjTitle::SeqConfirmNewGame(uint32& InOutState)
{
	if (InOutState == 0)
	{
		GfMenuManager::OpenCommonWindow(GfMenuCommonWindowId_ConfirmNewGame);

		InOutState++;

		return false;
	}

	if (GfMenuManager::IsOpenCommonWindow())
	{
		return false;
	}

	if (GfMenuManager::GetCommonWindowResult())
	{
		SendEvent(RootAcc[LAY_main], GfMenuObjEvent_TitleBack());
	}
	else
	{
		Sequence.Call(&GfMenuObjTitle::SeqSelectDifficulty);
	}

	return true;
}

bool GfMenuObjTitle::SeqConfirmAdvancedNewGame(uint32& InOutState)
{
	if (InOutState == 0)
	{
		GfMenuManager::OpenCommonWindow(GfMenuCommonWindowId_ConfirmAdvancedNewGame);

		InOutState++;

		return false;
	}

	if (GfMenuManager::IsOpenCommonWindow())
	{
		return false;
	}

	if (GfMenuManager::GetCommonWindowResult())
	{
		EnableInput(RootAcc[LAY_ang_info]);
	}
	else
	{
		SendEvent(RootAcc[LAY_ang_info], GfMenuObjEvent_Close());

		Sequence.Call(&GfMenuObjTitle::SeqSelectDifficulty);
	}

	return true;
}

bool GfMenuObjTitle::SeqAocError(uint32& InOutState)
{
	if (InOutState == 0)
	{
		GfMenuManager::OpenCommonWindow(GfMenuCommonWindowId_InvalidAoc);

		InOutState++;

		return false;
	}

	if (GfMenuManager::IsOpenCommonWindow())
	{
		return false;
	}

	SendEvent(RootAcc[LAY_main], GfMenuObjEvent_TitleBack());

	return true;
}

void GfMenuObjTitle::MainListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc MainLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			GfMenuObjUtil::DockPos(MainLayAcc[LAY_keywait_cursor], MainLayAcc[TXT_keywait], ui::DockMode_Center, true);

			This->SetDispMode(MainLayAcc, GfMenuTitleListState_Keywait);
			This->SetInputMode(MainLayAcc, GfMenuTitleListState_Keywait);
			State = GfMenuTitleListState_Keywait;

			MainLayAcc.SetDisp(true);

			break;
		}
		case ui::ObjEvent_Terminate::EventType:
		{
			TermCallContext(MainLayAcc);
			MainLayAcc.SetTerm();

			break;
		}
		case ui::ObjEvent_InputSelect::EventType:
		{
			const ui::ObjEvent_InputSelect& Event = InEvent.As<ui::ObjEvent_InputSelect>();

			if (State == GfMenuTitleListState_List and Event.Index != NO_INDEX)
			{
				if (Event.PrevIndex != NO_INDEX)
				{
					ui::ObjAcc PrevEntryTxtAcc(This->EntryObjList->GetObj(Event.PrevIndex));

					PrevEntryTxtAcc.LoadDefaultColor();
					PrevEntryTxtAcc.SetBorderWeight(2.0f);
				}

				This->MoveCursor(MainLayAcc, Event.Index);

				ui::ObjAcc EntryTxtAcc(This->EntryObjList->GetObj(Event.Index));

				EntryTxtAcc.SetColor("txt_title_sel");
				EntryTxtAcc.SetBorderWeight(2.0f);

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
			GfMenuTitleListState PrevState = State;

			if (Event.Action == ui::InputActionType_Confirm)
			{
				if (State == GfMenuTitleListState_List)
				{
					GfMenuTitleEntry Entry = This->Entries[Event.SelectIndex];

					if (Entry == GfMenuTitleEntry_NewGame)
					{
						if (bNoSaveData)
						{
							This->Sequence.Clear();
							This->Sequence.Call(&GfMenuObjTitle::SeqSelectDifficulty);
						}
						else
						{
							This->Sequence.Clear();
							This->Sequence.Call(&GfMenuObjTitle::SeqConfirmNewGame);
						}
					}
					else if (mm::OneOf(Entry, GfMenuTitleEntry_Continue, GfMenuTitleEntry_EventTheater))
					{
						if (tl::TitleMain::Get().IsValidAoc())
						{
							AddResultCallContext(MainLayAcc, Entry);
						}
						else
						{
							This->Sequence.Clear();
							This->Sequence.Call(&GfMenuObjTitle::SeqAocError);
						}
					}
					else if (Entry == GfMenuTitleEntry_Options)
					{
						AddResultCallContext(MainLayAcc, Entry);
					}
					else if (Entry == GfMenuTitleEntry_Quit)
					{
						ml::Device::Get().Close();
					}

					This->SelectEntry = Entry;
					State = GfMenuTitleListState_Select;

					DisableInput(MainLayAcc);
				}
			}
			else if (Event.Action == ui::InputActionType_Cancel)
			{
				if (State == GfMenuTitleListState_List)
				{
					This->SetDispMode(MainLayAcc, GfMenuTitleListState_Keywait);
					This->SetInputMode(MainLayAcc, GfMenuTitleListState_Keywait);
					State = GfMenuTitleListState_Keywait;
				}
			}
			else
			{
				if (State == GfMenuTitleListState_Keywait)
				{
					This->SetDispMode(MainLayAcc, GfMenuTitleListState_List);
					This->SetInputMode(MainLayAcc, GfMenuTitleListState_List);
					State = GfMenuTitleListState_List;

					uint32 SelectItemIndex = This->Entries.IndexOf(GfMenuTitleEntry_Continue);

					if (SelectItemIndex == NO_INDEX)
					{
						SelectItemIndex = 0;
					}

					SetupInputSelect(MainLayAcc[LAY_list], SelectItemIndex, This->Entries.GetSize());
				}
			}

			if (State != PrevState)
			{
				if (State == GfMenuTitleListState_List)
				{
					GfMenuObjUtil::PlaySeConfirm();
				}
				else
				{
					GfMenuObjUtil::PlaySeAction(Event.Action);
				}
			}

			break;
		}
		case GfMenuObjEvent_TitleBack::EventType:
		{
			State = GfMenuTitleListState_List;

			EnableInput(MainLayAcc);

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}
