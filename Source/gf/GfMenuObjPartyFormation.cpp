#include "GfMenuObjPartyFormation.h"

#include "GfDataDriver.h"
#include "GfGameCondition.h"
#include "GfGameManager.h"
#include "GfMenuCharDataAdapter.h"
#include "GfMenuDriverList.h"
#include "GfMenuManager.h"
#include "GfMenuObjCommonText.h"
#include "GfMenuObjMainMenu.h"
#include "GfMenuObjOperationInfo.h"
#include "GfMenuObjPartyStatus.h"
#include "GfMenuObjUtil.h"
#include "GfMenuReferenceAdapter.h"
#include "GfMenuReferenceNumber.h"
#include "UIO_mnu082_ptform.h"

#include "ui/ObjAcc.h"

void GfMenuObjPartyFormation::SetFieldOpen()
{
	RegisterFSLayerParam(GetFSMenuLayerId(GfFSMenuId_PartyFormation), true);
}

GfMenuObjPartyFormation::GfMenuObjPartyFormation(ui::ObjHandle InRootHandle)
	: GfMenuObj(InRootHandle)
	, Sequence(this)
{
}

GfMenuObjPartyFormation::~GfMenuObjPartyFormation()
{
}

void GfMenuObjPartyFormation::Initialize()
{
	bAddRemoveEnable = not GfGameCondition::IsCondition(2672);

	PopFSLayerParam(LayerId, bFieldOpen);

	AttachExternalCall(GfMenuCallContextType_PartyFormation, RootAcc);
	CreateListener<MainListener>(this, RootAcc[LAY_main]);
	CreateListener<DriverSelectListener>(this, RootAcc[LAY_dr_select]);

	GfDriverIdList DriverIdList;

	GfDataDriver::GetListPartyForm(DriverIdList);

	FormationDriverCount = DriverIdList.GetSize();

	DriverIdList.Clear();

	GfDataDriver::GetListReserve(DriverIdList);

	ReserveDriverCount = DriverIdList.GetSize();

	GfMenuDriverListPartyParams DriverListParams;

	DriverListParams.Type = GfMenuDriverListPartyType_All;

	DriverList <<= GfMenuDriverList::Create(MM_TAG_CALL());
	DriverList->SetupFromParty(DriverListParams);

	if (DriverList->GetSize() == 1)
	{
		bAddRemoveEnable = false;
	}

	for (uint32 i = 0; i < DRIVER_MAX; ++i)
	{
		DriverPartyIndices[i] <<= GfMenuReferenceNumber::Create(MM_TAG_CALL());
		DriverPartyIndices[i]->SetValue(GF_PARTY_ACTIVE_MAX);
	}

	DisableInput(RootAcc[LAY_dr_select]);

	DriverDefaultPlateRect = RootAcc[LAY_dr_select].GetLayoutRect("dr_plate01");

	GfMenuObj::Initialize();
}

void GfMenuObjPartyFormation::Update()
{
	Sequence.Update();
}

void GfMenuObjPartyFormation::SetupDriverSelect(ui::ObjAcc InDriverSelectLayAcc)
{
	uint32 DriverCount = FormationDriverCount + ReserveDriverCount;

	SetupDriverLayout(InDriverSelectLayAcc, 0);

	for (uint32 i = 0; i < DRIVER_MAX; ++i)
	{
		if (i < DriverCount)
		{
			GfMenuCharDataAdapter::CreateFromDriverList(InDriverSelectLayAcc[IMG_dr_bustup$(i)], GfMenuCharDataAdapterMode_Img_FaceIcon, DriverList, i, false);
			GfMenuCharDataAdapter::CreateFromDriverList(InDriverSelectLayAcc[TXT_dr_status_lv_num$(i)], GfMenuCharDataAdapterMode_Num_Level, DriverList, i, false);
			GfMenuCharDataAdapter::CreateFromDriverList(InDriverSelectLayAcc[TXT_dr_status_hp_num$(i)], GfMenuCharDataAdapterMode_Num_MaxHp, DriverList, i, false);
			GfMenuCharDataAdapter::CreateFromDriverList(InDriverSelectLayAcc[IMG_dr_bl_icon$(i)], GfMenuCharDataAdapterMode_Img_DriverEquipBladeFace, DriverList, i, false);
			GfMenuReferenceAdapter::Create(InDriverSelectLayAcc[IMG_dr_party_no$(i)], DriverPartyIndices[i], false);

			if (i == 0)
			{
				InDriverSelectLayAcc[LAY_dr$01][IMG_dr_lock$01].SetDisp(GfGameCondition::IsCondition(2717));
			}
		}
	}
}

void GfMenuObjPartyFormation::SetupDriverLayout(ui::ObjAcc InDriverSelectLayAcc, uint32 InMode)
{
	uint32 DriverCount = FormationDriverCount + ReserveDriverCount;

	for (uint32 i = 0; i < DRIVER_MAX; ++i)
	{
		ui::ObjAcc DriverLayAcc(InDriverSelectLayAcc[LAY_dr$(i)]);

		if (i < DriverCount)
		{
			DriverLayAcc.SetDisp(true);

			uint32 SlotIndex;

			if (i < FormationDriverCount)
			{
				DriverPartyIndices[i]->SetValue(i);

				SlotIndex = i;
			}
			else
			{
				DriverPartyIndices[i]->SetValue(GF_PARTY_ACTIVE_MAX);

				SlotIndex = GF_PARTY_ACTIVE_MAX + i - 1;
			}

			mm::Str16 PlateSlotName = mm::Str16::Format("dr_plate%02d", SlotIndex + 1);

			if (InMode == 0)
			{
				InDriverSelectLayAcc.SetLayout(DriverLayAcc, PlateSlotName);
			}
			else if (InMode == 1)
			{
				StartControl(DriverLayAcc, GfMenuControlBuilder()
					.Duration(0.1f + (i / 32.0f))
					.Curve(ui::CurveType_Sin90)
					.PosOutBottom()
					.EventObj(InDriverSelectLayAcc)
					.EventParam(3));
			}
			else if (InMode == 2)
			{
				mm::Recti16 PlateSlotRect = InDriverSelectLayAcc.GetLayoutRect(PlateSlotName);

				DriverLayAcc.SetPositionX(PlateSlotRect.X);

				StartControl(DriverLayAcc, GfMenuControlBuilder()
					.Duration(0.1f + (i / 32.0f))
					.Curve(ui::CurveType_Sin90)
					.Pos(PlateSlotRect.X, PlateSlotRect.Y)
					.EventObj(InDriverSelectLayAcc)
					.EventParam(4));
			}
		}
		else
		{
			DriverLayAcc.SetDisp(false);
		}
	}
}

void GfMenuObjPartyFormation::RefreshRemoveAddOperation(ui::ObjAcc InDriverSelectLayAcc, uint32 InDriverIndex)
{
	if (DragIndex != NO_INDEX)
	{
		return;
	}

	uint8 ActionIndex = NO_INDEX;

	if (InDriverIndex < FormationDriverCount)
	{
		if (bAddRemoveEnable and FormationDriverCount > 1)
		{
			ActionIndex = 0;
		}
	}
	else
	{
		if (FormationDriverCount < GF_PARTY_ACTIVE_MAX)
		{
			ActionIndex = 1;
		}
	}

	if (ActionIndex != NO_INDEX)
	{
		GfMenuObjOperationInfo::SetActionEnable(InDriverSelectLayAcc, ui::InputActionType_Action1, true);
		GfMenuObjOperationInfo::SetActionText(InDriverSelectLayAcc, ui::InputActionType_Action1, ActionIndex);
	}
	else
	{
		GfMenuObjOperationInfo::SetActionEnable(InDriverSelectLayAcc, ui::InputActionType_Action1, false);
	}
}

bool GfMenuObjPartyFormation::SeqAnnounceChange()
{
	if (not AnnounceChangeCallContext)
	{
		AnnounceChangeCallContext <<= GfMenuCallContext::Create(MM_TAG_CALL());

		GfMenuObjCommonText::Open(AnnounceChangeCallContext, GfMenuCommonWindowId_PartyFormationChanged, false);

		return false;
	}

	if (not AnnounceChangeCallContext->IsTerm())
	{
		return false;
	}

	return true;
}

bool GfMenuObjPartyFormation::SeqWaitOpen()
{
	EnableInput(RootAcc[LAY_dr_select]);

	return true;
}

void GfMenuObjPartyFormation::MainListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc MainLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			This->Sequence.Clear();

			ui::ObjAcc DriverSelectLayAcc = This->RootAcc[LAY_dr_select];

			if (This->bFieldOpen)
			{
				GfMenuObjOperationInfo::Open(DriverSelectLayAcc);

				This->RefreshRemoveAddOperation(DriverSelectLayAcc, 0);
				This->Sequence.Call(&GfMenuObjPartyFormation::SeqAnnounceChange);
			}
			else
			{
				GfMenuObjOperationInfo::Add(DriverSelectLayAcc);

				This->RefreshRemoveAddOperation(DriverSelectLayAcc, 0);

				MainLayAcc[LAY_index].SetDisp(false);

				GfMenuObjMainMenu::SetSubIndexText(GfMenuMainSubContentsId_ChangeOrder);
				GfMenuObjMainMenu::SetCancelKeyEnable(false);
			}

			GfMenuObjOperationInfo::SetGuideText(GfMenuOperationGuideId_CharacterSelect, This->bFieldOpen ? GfMenuOperationInfoGuideType_Top : GfMenuOperationInfoGuideType_MainMenu);

			SetCommonFadeIn(MainLayAcc, GfMenuCommonFadeType_Alpha, 1);

			break;
		}
		case ui::ObjEvent_Terminate::EventType:
		{
			if (This->bPartyChanged)
			{
				GfDriverIdList NewDriverIds;

				for (uint32 i = 0; i < This->FormationDriverCount; ++i)
				{
					NewDriverIds.Add(This->DriverList->GetId(i));
				}

				for (uint32 i = This->FormationDriverCount; i < GF_PARTY_ACTIVE_MAX; ++i)
				{
					NewDriverIds.Add(0);
				}

				for (uint32 i = This->FormationDriverCount; i < This->DriverList->GetSize(); ++i)
				{
					NewDriverIds.Add(This->DriverList->GetId(i));
				}

				for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
				{
					GfMenuObjPartyStatus::MemberChange(i, NewDriverIds[i]);
				}

				GfMenuObjUtil::SetupPartyDrivers(NewDriverIds);
			}

			if (This->bFieldOpen)
			{
				GfMenuObjOperationInfo::Close();
			}
			else
			{
				GfMenuObjOperationInfo::Remove(This->RootAcc[LAY_dr_select]);
			}

			SetCommonFadeOut(MainLayAcc, GfMenuCommonFadeType_Alpha, 2);

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (Event.Param == 1)
			{
				This->Sequence.Call(&GfMenuObjPartyFormation::SeqWaitOpen);
			}
			else if (Event.Param == 2)
			{
				MainLayAcc.SetTerm();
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
			MainLayAcc.SetDisp(false);

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}

void GfMenuObjPartyFormation::DriverSelectListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc DriverSelectLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			This->SetupDriverSelect(DriverSelectLayAcc);

			SetupInputSelect(DriverSelectLayAcc, 0, This->FormationDriverCount + This->ReserveDriverCount);
			DisableInput(DriverSelectLayAcc);

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (Event.Param == 3)
			{
				This->SetupDriverLayout(DriverSelectLayAcc, 2);
			}
			else if (Event.Param == 4)
			{
				GfMenuObjMainMenu::SetCloseKeyEnable(true);

				EnableInput(DriverSelectLayAcc);

				This->bRefreshing = false;
			}
			else if (Event.Param == 5)
			{
				GfMenuObjMainMenu::SetCloseKeyEnable(true);

				EnableInput(DriverSelectLayAcc);
			}

			break;
		}
		case ui::ObjEvent_InputSelect::EventType:
		{
			const ui::ObjEvent_InputSelect& Event = InEvent.As<ui::ObjEvent_InputSelect>();

			if (Event.Index == NO_INDEX)
			{
				break;
			}

			if (Event.Index == Event.PrevIndex)
			{
				break;
			}

			DriverSelectLayAcc[IMG_dr_frame$(Event.Index)].SetImageIndex(1);

			if (Event.PrevIndex != NO_INDEX)
			{
				DriverSelectLayAcc[IMG_dr_frame$(Event.PrevIndex)].SetImageIndex(Event.PrevIndex == This->DragIndex ? 2 : 0);
			}

			This->RefreshRemoveAddOperation(DriverSelectLayAcc, Event.Index);

			This->SelectIndex = Event.Index;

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
				if (Event.SelectIndex == This->DragIndex)
				{
					break;
				}

				if (Event.SelectIndex == 0 and GfGameCondition::IsCondition(2717))
				{
					GfMenuManager::OpenCommonWindow(GfMenuCommonWindowId_CannotSubstituteCharacterRightNow);

					break;
				}

				if (This->DragIndex == NO_INDEX)
				{
					ui::ObjAcc DriverLayAcc = DriverSelectLayAcc[LAY_dr$(This->SelectIndex)];

					DriverLayAcc.SetPositionY(This->DriverDefaultPlateRect.Y - 48);

					This->DragIndex = This->SelectIndex;

					GfMenuObjOperationInfo::SetGuideText(GfMenuOperationGuideId_DriverMovePos, This->bFieldOpen ? GfMenuOperationInfoGuideType_Top : GfMenuOperationInfoGuideType_MainMenu);

					if (This->bAddRemoveEnable)
					{
						GfMenuObjOperationInfo::SetActionEnable(DriverSelectLayAcc, ui::InputActionType_Action1, false);
					}

					GfMenuObjUtil::PlaySeConfirm();
				}
				else
				{
					ui::ObjAcc DriverLayAcc = DriverSelectLayAcc[LAY_dr$(This->DragIndex)];

					DriverLayAcc.SetPositionY(This->DriverDefaultPlateRect.Y);
					DriverSelectLayAcc[IMG_dr_frame$(This->DragIndex)].SetImageIndex(This->DragIndex == This->SelectIndex ? 1 : 0);

					mm::Swap(This->DriverList->GetContents(This->SelectIndex), This->DriverList->GetContents(This->DragIndex));

					StartControl(DriverSelectLayAcc[IMG_dr_bustup$(This->SelectIndex)], GfMenuControlBuilder()
						.Duration(0.2f)
						.Curve(ui::CurveType_Triangle)
						.Scale2D(0.0f, 1.0f)
						.EventObj(DriverSelectLayAcc)
						.EventParam(5));
					StartControl(DriverSelectLayAcc[IMG_dr_bustup$(This->DragIndex)], GfMenuControlBuilder()
						.Duration(0.2f)
						.Curve(ui::CurveType_Triangle)
						.Scale2D(0.0f, 1.0f));

					This->DragIndex = NO_INDEX;
					This->bPartyChanged = true;

					GfMenuObjMainMenu::SetCloseKeyEnable(false);
					GfMenuObjOperationInfo::SetGuideText(GfMenuOperationGuideId_DriverMovePos, This->bFieldOpen ? GfMenuOperationInfoGuideType_Top : GfMenuOperationInfoGuideType_MainMenu);

					This->RefreshRemoveAddOperation(DriverSelectLayAcc, This->SelectIndex);

					DisableInput(DriverSelectLayAcc);

					GfMenuObjUtil::PlaySeConfirm();
				}
			}
			else if (Event.Action == ui::InputActionType_Cancel)
			{
				if (This->bRefreshing)
				{
					break;
				}

				if (This->DragIndex != NO_INDEX)
				{
					ui::ObjAcc DriverLayAcc = DriverSelectLayAcc[LAY_dr$(This->DragIndex)];

					DriverLayAcc.SetPositionY(This->DriverDefaultPlateRect.Y);
					DriverSelectLayAcc[IMG_dr_frame$(This->DragIndex)].SetImageIndex(This->DragIndex == This->SelectIndex ? 1 : 0);

					This->DragIndex = NO_INDEX;

					GfMenuObjOperationInfo::SetGuideText(GfMenuOperationGuideId_CharacterSelect, This->bFieldOpen ? GfMenuOperationInfoGuideType_Top : GfMenuOperationInfoGuideType_MainMenu);

					This->RefreshRemoveAddOperation(DriverSelectLayAcc, This->SelectIndex);

					GfMenuObjUtil::PlaySeCancel();

					break;
				}

				if (This->bFieldOpen)
				{
					CloseFSLayer(This->RootAcc, true, true);
				}
				else
				{
					ReturnFSLayer(This->RootAcc, 1);
				}

				GfMenuObjUtil::PlaySeCancel();
			}
			else if (Event.Action == ui::InputActionType_Action1)
			{
				if (This->DragIndex != NO_INDEX)
				{
					break;
				}

				if (This->SelectIndex < This->FormationDriverCount)
				{
					if (This->FormationDriverCount > 1)
					{
						GfMenuDriverInfo DriverInfo = This->DriverList->GetContents(This->SelectIndex);

						This->DriverList->RemoveContents(This->SelectIndex);
						This->DriverList->AddContents(DriverInfo);

						This->FormationDriverCount--;
						This->ReserveDriverCount++;

						This->SetupDriverLayout(DriverSelectLayAcc, 1);
						This->RefreshRemoveAddOperation(DriverSelectLayAcc, This->SelectIndex);

						This->bPartyChanged = true;

						GfMenuObjMainMenu::SetCloseKeyEnable(false);

						DisableInput(DriverSelectLayAcc);

						GfMenuObjUtil::PlaySeConfirm();

						This->bRefreshing = true;
					}
					else
					{
						GfMenuObjUtil::PlaySeCancel();
					}
				}
				else
				{
					if (This->FormationDriverCount < GF_PARTY_ACTIVE_MAX)
					{
						GfMenuDriverInfo DriverInfo = This->DriverList->GetContents(This->SelectIndex);

						This->DriverList->RemoveContents(This->SelectIndex);
						This->DriverList->InsertContents(This->FormationDriverCount, DriverInfo);

						This->FormationDriverCount++;
						This->ReserveDriverCount--;

						This->SetupDriverLayout(DriverSelectLayAcc, 1);
						This->RefreshRemoveAddOperation(DriverSelectLayAcc, This->SelectIndex);

						This->bPartyChanged = true;

						GfMenuObjMainMenu::SetCloseKeyEnable(false);

						DisableInput(DriverSelectLayAcc);

						GfMenuObjUtil::PlaySeConfirm();

						This->bRefreshing = true;
					}
					else
					{
						GfMenuObjUtil::PlaySeCancel();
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
