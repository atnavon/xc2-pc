#include "GfMenuObjCylinderSelect.h"

#include "GfBdat_ITM_SalvageList.h"
#include "GfItemUtil.h"
#include "GfMenuAdapterManager.h"
#include "GfMenuItemAdapter.h"
#include "GfMenuItemList.h"
#include "GfMenuObjCommonText.h"
#include "GfMenuObjUtil.h"
#include "UIO_mnu064_cylinderselect.h"

#include "ui/ObjAcc.h"
#include "ui/SelectObjList.h"

void GfMenuObjCylinderSelect::Open(GfMenuCallContext* InCallContext, uint32 InQuestItemId)
{
	if (CheckCallContextStart(InCallContext))
	{
		ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_CylinderSelect));

		if (MainLayAcc.IsTerm())
		{
			return;
		}

		SendEvent(MainLayAcc, GfMenuObjEvent_CylinderSelectOpen(InQuestItemId));
		StartCallContext(InCallContext, GfMenuCallContextType_CylinderSelect, MainLayAcc);

		MainLayAcc.SetSuspend(false);

		GfMenuAdapterManager::SetActiveCategory(GfMenuAdapterCategory_CylinderSelect, true);
	}
}

void GfMenuObjCylinderSelect::Close(GfMenuCallContext* InCallContext)
{
	if (CheckCallContextNext(InCallContext, GfMenuCallContextType_CylinderSelect))
	{
		ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_CylinderSelect));

		if (MainLayAcc.IsTerm())
		{
			return;
		}

		SendEvent(MainLayAcc, GfMenuObjEvent_Close());
	}
}

GfMenuObjCylinderSelect::GfMenuObjCylinderSelect(ui::ObjHandle InRootHandle)
	: GfMenuObj(InRootHandle)
{
	NoCylindersDialogCallContext <<= GfMenuCallContext::Create(MM_TAG_CALL());
}

GfMenuObjCylinderSelect::~GfMenuObjCylinderSelect()
{
}

void GfMenuObjCylinderSelect::Initialize()
{
	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];

	CylinderList <<= GfMenuItemList::Create(MM_TAG_CALL());
	CylinderObjList <<= ui::SelectObjList::Create(MM_TAG_CALL(), GfMem_Program);

	CylinderObjList->PickupObj(MainLayAcc, LAY_item_base$);

	ui::ControlCursorSelectParams CursorParams;

	CursorParams.Type = ui::ControlCursorSelectType_Center;
	CursorParams.bDockAbsolute = true;

	Cursor <<= ui::ControlCursorSelect::Create(MM_TAG_CALL(), MainLayAcc[IMG_item_cursor], CursorParams, CylinderObjList);

	GfMenuAdapterManager::BeginCategory(GfMenuAdapterCategory_CylinderSelect);

	for (uint32 i = 0; i < CylinderObjList->GetSize(); ++i)
	{
		if (ui::ObjAcc ItemLayAcc = MainLayAcc[LAY_item$(i)])
		{
			if (GfMenuItemAdapter* Adapter = GfMenuItemAdapter::CreateFromList(ItemLayAcc[TXT_item_name$(i)], GfMenuItemAdapterMode_Text_Name, CylinderList, i, false))
			{
				Adapter->SetLinkDispObjHandle(ItemLayAcc);
			}

			GfMenuItemAdapter::CreateFromList(ItemLayAcc[IMG_item_rarelity$(i)], GfMenuItemAdapterMode_Img_RareIcon, CylinderList, i, false);
			GfMenuItemAdapter::CreateFromList(ItemLayAcc[TXT_item_num$(i)], GfMenuItemAdapterMode_Num_Count, CylinderList, i, true);
			GfMenuItemAdapter::CreateFromList(ItemLayAcc[TXT_item_max$(i)], GfMenuItemAdapterMode_Num_CountMax, CylinderList, i, false);
		}
	}

	GfMenuObjUtil::CreateScrollbarPlugin(MainLayAcc[IMG_item_scroll_point], CylinderList, IMG_item_scroll_base, true);

	GfMenuItemAdapter::CreateFromList(MainLayAcc[TXT_info], GfMenuItemAdapterMode_Text_Caption, CylinderList, NO_INDEX, false);

	GfMenuAdapterManager::EndCategory();

	CreateListener<MainListener>(this, MainLayAcc);
	AttachExternalCall(GfMenuCallContextType_CylinderSelect, MainLayAcc);

	MainLayAcc.SetSuspend(true);

	GfMenuObj::Initialize();
}

void GfMenuObjCylinderSelect::MainListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc MainLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			DisableInput(MainLayAcc);

			MainLayAcc.SetDisp(false);

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (Event.Param == 1)
			{
				ResetInputSelect(MainLayAcc);
				SetupInputSelect(MainLayAcc, This->CylinderList);
				EnableInput(MainLayAcc);
			}
			else if (Event.Param == 2)
			{
				TermCallContext(MainLayAcc);

				MainLayAcc.SetSuspend(true);

				GfMenuAdapterManager::SetActiveCategory(GfMenuAdapterCategory_CylinderSelect, false);
			}

			break;
		}
		case ui::ObjEvent_InputSelect::EventType:
		{
			const ui::ObjEvent_InputSelect& Event = InEvent.As<ui::ObjEvent_InputSelect>();

			if (Event.Index != NO_INDEX)
			{
				This->CylinderList->SetIndex(Event.Index);
				This->CylinderObjList->SetIndex(Event.Index);

				if (Event.PrevIndex != NO_INDEX and Event.Index != Event.PrevIndex)
				{
					GfMenuObjUtil::PlaySeCursor();
				}

				This->Cursor->SetDisp(true);
			}

			break;
		}
		case ui::ObjEvent_InputAction::EventType:
		{
			const ui::ObjEvent_InputAction& Event = InEvent.As<ui::ObjEvent_InputAction>();

			if (Event.Action == ui::InputActionType_Confirm)
			{
				AddResultCallContext(MainLayAcc, This->CylinderList->GetSelectId());

				GfMenuObjUtil::PlaySeConfirm();

				StartPresetControl(MainLayAcc, GfMenuPresetControlBuilder()
					.Alpha()
					.Out()
					.EventParam(2));
				DisableInput(MainLayAcc);
			}
			else if (Event.Action == ui::InputActionType_Cancel)
			{
				AddResultCallContext(MainLayAcc, 0, 1);

				GfMenuObjUtil::PlaySeCancel();

				StartPresetControl(MainLayAcc, GfMenuPresetControlBuilder()
					.Alpha()
					.Out()
					.EventParam(2));
				DisableInput(MainLayAcc);
			}

			break;
		}
		case GfMenuObjEvent_CylinderSelectOpen::EventType:
		{
			const GfMenuObjEvent_CylinderSelectOpen& Event = InEvent.As<GfMenuObjEvent_CylinderSelectOpen>();

			GfMenuItemListBoxParams CylinderListParams;

			CylinderListParams.PageRowSize = 10;
			CylinderListParams.bPageScroll = true;
			CylinderListParams.Type = GfItemType_Salvage;
			CylinderListParams.bEmptyStack = true;

			This->CylinderList->SetupFromBox(CylinderListParams);

			for (uint32 i = 0; i < This->CylinderList->GetSize(); ++i)
			{
				GfMenuItemInfo ItemInfo = This->CylinderList->GetContents(i);

				if (ITM_SalvageList_Quest(ItemInfo.Id) and ItemInfo.Id != Event.QuestItemId)
				{
					This->CylinderList->DecItem(ItemInfo, false);

					i--;
				}
			}

			if (not This->CylinderList->IsEmpty())
			{
				This->CylinderList->Sort(GfMenuSortId_Id, true);

				StartPresetControl(MainLayAcc, GfMenuPresetControlBuilder()
					.Alpha()
					.In()
					.EventParam(1));
			}
			else
			{
				This->NoCylindersDialogCallContext->Reset();

				GfMenuObjCommonText::Open(This->NoCylindersDialogCallContext, GfMenuCommonWindowId_NoSalvageCylinders, false);

				SetCallContextEventHandler(This->NoCylindersDialogCallContext, MainLayAcc);
			}

			This->Cursor->SetDisp(false);

			break;
		}
		case GfMenuObjEvent_CallContextTerm::EventType:
		{
			AddResultCallContext(MainLayAcc, 0, 1);
			TermCallContext(MainLayAcc);

			MainLayAcc.SetSuspend(true);

			GfMenuAdapterManager::SetActiveCategory(GfMenuAdapterCategory_CylinderSelect, false);

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}
