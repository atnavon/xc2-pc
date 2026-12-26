#include "GfMenuObjBladeSet.h"

#include "GfDataBlade.h"
#include "GfDataHana.h"
#include "GfDataMenu.h"
#include "GfDataMercenaries.h"
#include "GfDataObjAcc.h"
#include "GfGameManager.h"
#include "GfGameMercenaries.h"
#include "GfMenuAdapterManager.h"
#include "GfMenuBladeList.h"
#include "GfMenuCharDataAdapter.h"
#include "GfMenuDriverList.h"
#include "GfMenuFullscreen.h"
#include "GfMenuObjCharSelect.h"
#include "GfMenuObjCommonStatus.h"
#include "GfMenuObjCommonText.h"
#include "GfMenuObjMainMenu.h"
#include "GfMenuObjOperationInfo.h"
#include "GfMenuObjSort.h"
#include "GfMenuObjUtil.h"
#include "GfMenuReference.h"
#include "GfSmallComFieldVoice.h"
#include "GfSmallComPartyChange.h"
#include "GfSmallComSetBlade.h"
#include "UIO_mnu086_blade_set.h"

#include "ui/EventCondition.h"
#include "ui/ObjAcc.h"
#include "ui/ObjPluginSync.h"

static constexpr uint32 COND_ID_BLADE_CHANGED = 1;
static constexpr uint32 GRID_ROWS = 3;
static constexpr uint32 GRID_COLUMNS = 5;

void GfMenuObjBladeSet::SetCloseToReturn()
{
	RegisterFSLayerParam(GetFSMenuLayerId(GfFSMenuId_EngageBlades), GfMenuBladeSetCloseMode_Return);
}

void GfMenuObjBladeSet::SetCloseToFSClose()
{
	RegisterFSLayerParam(GetFSMenuLayerId(GfFSMenuId_EngageBlades), GfMenuBladeSetCloseMode_FSClose);
}

ui::ControlHandle GfMenuObjBladeSet::SetFadeIn(ui::ObjAcc InObjAcc)
{
	return StartPresetControl(InObjAcc, GfMenuPresetControlBuilder()
		.Alpha()
		.In()
		.EventParam(1));
}

ui::ControlHandle GfMenuObjBladeSet::SetFadeOut(ui::ObjAcc InObjAcc)
{
	return StartPresetControl(InObjAcc, GfMenuPresetControlBuilder()
		.Alpha()
		.Out()
		.EventParam(2));
}

GfMenuObjBladeSet::GfMenuObjBladeSet(ui::ObjHandle InRootHandle)
	: GfMenuObj(InRootHandle)
	, Sequence(this)
	, ImageSequence(this)
{
}

GfMenuObjBladeSet::~GfMenuObjBladeSet()
{
}

void GfMenuObjBladeSet::Initialize()
{
	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];

	AttachExternalCall(GfMenuCallContextType_BladeSet, MainLayAcc);
	CreateListener<MainListener>(this, MainLayAcc);
	CreateListener<BladeSlotListener>(this, RootAcc[LAY_dr_team]);
	CreateListener<BladeListListener>(this, RootAcc[LAY_bl_list]);

	BladeSlotList <<= GfMenuBladeList::Create(MM_TAG_CALL());
	BladeList <<= GfMenuBladeList::Create(MM_TAG_CALL());
	DriverList <<= GfMenuDriverList::Create(MM_TAG_CALL());
	ConfirmCallContext <<= GfMenuCallContext::Create(MM_TAG_CALL());

	PopFSLayerParam(LayerId, CloseMode);

	GfMenuObjCommonStatus::OpenDriver(GfMenuCommonStatusAlign_Left, 0);
	GfMenuObjCommonStatus::OpenBlade(GfMenuCommonStatusAlign_Right);

	GfMenuObjUtil::CreateScrollbarPlugin(RootAcc[IMG_scroll_bar], BladeList, IMG_scroll_base, true);

	BladeListCount = RootAcc.CountChildren(LAY_bl_facelayout$);

	GfMenuObj::Initialize();
}

void GfMenuObjBladeSet::Update()
{
	Sequence.Update();
	ImageSequence.Update();
}

void GfMenuObjBladeSet::SetupBladeSlot(ui::ObjAcc BladeSlotLayAcc)
{
	GfMenuAdapterManager::BeginAddAfterUpdate();

	for (uint32 i = 0; i < GF_DRIVER_BLADE_SLOT_MAX; ++i)
	{
		GfMenuCharDataAdapter::CreateFromBladeList(BladeSlotLayAcc[IMG_tface$(i)], GfMenuCharDataAdapterMode_Img_FaceIcon, BladeSlotList, i, false);

		if (GfMenuCharDataAdapter* Adapter = GfMenuCharDataAdapter::CreateFromBladeList(BladeSlotLayAcc[IMG_twpnicon$(i)], GfMenuCharDataAdapterMode_Img_BladeWeaponIcon, BladeSlotList, i, false))
		{
			Adapter->SetLinkDispObjHandle(BladeSlotLayAcc[IMG_twpnicon_base$(i)]);
		}

		GfMenuCharDataAdapter::CreateFromBladeList(BladeSlotLayAcc[IMG_telemicon$(i)], GfMenuCharDataAdapterMode_Img_BladeAttrIcon, BladeSlotList, i, false);
		GfMenuCharDataAdapter::CreateFromBladeList(BladeSlotLayAcc[IMG_trole_icon$(i)], GfMenuCharDataAdapterMode_Img_BladeRoleIcon, BladeSlotList, i, false);

		if (GfMenuCharDataAdapter* Adapter = GfMenuCharDataAdapter::CreateFromBladeList(BladeSlotLayAcc[IMG_tlock$(i)], GfMenuCharDataAdapterMode_Disp_BladeFavorite, BladeSlotList, i, true))
		{
			Adapter->SetDispAlphaMode(true);
		}
	}

	for (uint32 i = 0; i < GF_DRIVER_BLADE_SLOT_MAX; ++i)
	{
		if (GfMenuCharDataAdapter* Adapter = GfMenuCharDataAdapter::CreateFromReferenceDriver(BladeSlotLayAcc[TXT_dr_class_name$(i)], GfMenuCharDataAdapterMode_Text_DriverClassBuffName, 0, true))
		{
			Adapter->SetIndex(i);
			Adapter->SetVirtual(true);
		}

		if (GfMenuCharDataAdapter* Adapter = GfMenuCharDataAdapter::CreateFromReferenceDriver(BladeSlotLayAcc[IMG_dr_class_eff_lv$(i)], GfMenuCharDataAdapterMode_Num_DriverClassBuffLevel, 0, true))
		{
			Adapter->SetIndex(i);
			Adapter->SetVirtual(true);
		}

		GfMenuObjUtil::CreateSyncPlugin(BladeSlotLayAcc[IMG_dr_class_empty$(i)], BladeSlotLayAcc[TXT_dr_class_name$(i)], ui::ObjSyncFlag_DispRev);
	}

	GfMenuAdapterManager::EndAddAfterUpdate();

	GfMenuCharDataAdapter::CreateFromReferenceDriver(BladeSlotLayAcc[IMG_drimg01], GfMenuCharDataAdapterMode_Img_DriverBustup, 0, false);
	GfMenuCharDataAdapter::CreateFromReferenceBlade(BladeSlotLayAcc[IMG_blimg01], GfMenuCharDataAdapterMode_Img_BladeBustup, 0, false);

	BladeSlotLayAcc[IMG_blimg01].SetStreamImage2();

	AddNumberEventCondition(BladeSlotLayAcc, BladeSlotLayAcc[IMG_blimg01], COND_ID_BLADE_CHANGED, 0);
}

void GfMenuObjBladeSet::SetupBladeList(ui::ObjAcc BladeListLayAcc)
{
	GfMenuAdapterManager::BeginAddAfterUpdate();

	for (uint32 i = 0; i < BladeListCount; ++i)
	{
		GfMenuCharDataAdapter::CreateFromBladeList(BladeListLayAcc[IMG_face$(i)], GfMenuCharDataAdapterMode_Img_FaceIcon, BladeList, i, false);

		if (GfMenuCharDataAdapter* Adapter = GfMenuCharDataAdapter::CreateFromBladeList(BladeListLayAcc[IMG_wpnicon$(i)], GfMenuCharDataAdapterMode_Img_BladeWeaponIcon, BladeList, i, true))
		{
			Adapter->SetLinkDispObjHandle(BladeListLayAcc[IMG_wpnicon_base$(i)]);
		}

		GfMenuCharDataAdapter::CreateFromBladeList(BladeListLayAcc[IMG_elemicon$(i)], GfMenuCharDataAdapterMode_Img_BladeAttrIcon, BladeList, i, false);
		GfMenuCharDataAdapter::CreateFromBladeList(BladeListLayAcc[IMG_role_icon$(i)], GfMenuCharDataAdapterMode_Img_BladeRoleIcon, BladeList, i, false);
		GfMenuCharDataAdapter::CreateFromBladeList(BladeListLayAcc[LAY_mericon$(i)], GfMenuCharDataAdapterMode_Disp_BladeInMercenary, BladeList, i, true);
		GfMenuCharDataAdapter::CreateFromBladeListOwnerDriver(BladeListLayAcc[IMG_dr_icon$(i)], GfMenuCharDataAdapterMode_Img_FaceIcon, BladeList, i, true);
		GfMenuCharDataAdapter::CreateFromBladeList(BladeListLayAcc[IMG_face$(i)], GfMenuCharDataAdapterMode_Col_BladeSelectable, BladeList, i, true);

		if (GfMenuCharDataAdapter* Adapter = GfMenuCharDataAdapter::CreateFromBladeList(BladeListLayAcc[IMG_lock$(i)], GfMenuCharDataAdapterMode_Disp_BladeFavorite, BladeList, i, true))
		{
			Adapter->SetDispAlphaMode(true);
		}
	}

	GfMenuAdapterManager::EndAddAfterUpdate();
}

void GfMenuObjBladeSet::RefreshBladeSlot()
{
	uint32 DriverId = GfMenuReference::GetDriver(0);
	GfMenuBladeListDriverParams BladeListParams;

	BladeListParams.PageRowSize = GfMenuObjUtil::GetBladeSlotCount();
	BladeListParams.Type = GfMenuBladeListDriverType_Driver;
	BladeListParams.DriverId = DriverId;
	BladeListParams.bKeepInvalid = true;

	BladeSlotList->SetupFromDriver(BladeListParams);

	while (BladeSlotList->GetSize() < GF_DRIVER_BLADE_SLOT_MAX)
	{
		BladeSlotList->AddContents(GfMenuBladeInfo(0, DriverId));
	}
}

void GfMenuObjBladeSet::RefreshBladeList()
{
	if (not BladeListCount)
	{
		return;
	}

	BladeList->UpdateOwner();

	uint32 DriverId = GfMenuReference::GetDriver(0);
	ui::ObjAcc FaceLayoutLayAcc = RootAcc[LAY_bl_facelayout];

	for (uint32 i = 0; i < BladeListCount; ++i)
	{
		uint32 BladeId = BladeList->GetId(i, true);
		uint32 BladeDriverId = GfDataBlade::GetDriverId(BladeId);
		bool bDisable = false;

		if (BladeDriverId == DriverId)
		{
			if (BladeId != GfBladeId_Hikari or not GfDataBlade::IsActivateDriver(GfBladeId_Homura) or GfDataBlade::GetBladeSlot(GfBladeId_Homura) != NO_INDEX)
			{
				bDisable = true;
			}
		}

		FaceLayoutLayAcc[IMG_fadeselect$(i)].SetDisp(bDisable);
	}
}

void GfMenuObjBladeSet::UpdateFavoriteOperation(ui::ObjAcc InLayAcc, uint32 InBladeId)
{
	if (GfMenuObjUtil::IsValidBlade(InBladeId))
	{
		GfMenuObjOperationInfo::SetActionEnable(InLayAcc, ui::InputActionType_Action4, true);
		GfMenuObjOperationInfo::SetActionText(InLayAcc, ui::InputActionType_Action4, GfMenuObjUtil::IsBladeFavorite(InBladeId) ? 1 : 0);
	}
	else
	{
		GfMenuObjOperationInfo::SetActionEnable(InLayAcc, ui::InputActionType_Action4, false);
	}
}

void GfMenuObjBladeSet::CreateBladeList(uint32 InDriverId)
{
	BladeList->Clear();

	GfMenuBladeListDriverParams BladeListParams;

	BladeListParams.Type = GfMenuBladeListDriverType_All;
	BladeListParams.DriverId = InDriverId;
	BladeListParams.bKeepInvalid = true;
	BladeListParams.bBladeSetFilter = true;
	BladeListParams.PageRowSize = GRID_ROWS;
	BladeListParams.PageColumnSize = GRID_COLUMNS;

	BladeList->SetupFromDriver(BladeListParams);

	SortBladeList();
}

void GfMenuObjBladeSet::SortBladeList()
{
	uint32 SortId = GfMenuObjSort::GetSortId(GfMenuSortGroupId_Blade, SortIndex);
	bool bSortReverse = false;

	switch (SortId)
	{
		case GfMenuSortId_WeaponType:
		case GfMenuSortId_Attribute:
		case GfMenuSortId_Creator:
			bSortReverse = true;
			break;
	}

	BladeList->Sort(SortId, bSortReverse);
}

void GfMenuObjBladeSet::CreateDriverList()
{
	GfMenuDriverListPartyParams DriverListParams;

	DriverListParams.Type = GfMenuDriverListPartyType_Active;
	DriverListParams.PageRowSize = 5;

	DriverList->SetupFromParty(DriverListParams);
}

void GfMenuObjBladeSet::UpdateBladeId(uint32 InBladeId)
{
	uint32 PrevBladeId = GfMenuReference::GetBlade(0);
	bool bBladeImageChange = GfMenuObjUtil::IsBladeDifferentImage(PrevBladeId, InBladeId);

	GfMenuReference::SetBlade(0, InBladeId);

	if (bBladeImageChange)
	{
		ui::ObjAcc BladeImgAcc = RootAcc[IMG_blimg01];

		if (ui::ControlHandle ControlHandle = GetControlHandle(BladeImgAcc))
		{
			StopControl(ControlHandle);

			BladeImgAcc.SetAlpha(0.0f);
		}

		if (not PrevBladeId)
		{
			OpenBladeImage();
		}
	}
}

void GfMenuObjBladeSet::OpenBladeImage()
{
	ui::ObjAcc BladeImgAcc = RootAcc[IMG_blimg01];

	ImageSequence.Clear();
	ImageSequence.Call(&GfMenuObjBladeSet::SeqOpenImage);

	BladeImgAcc.SetAlpha(0.0f);
}

bool GfMenuObjBladeSet::CheckBladeSet(uint32 InBladeId)
{
	uint32 SlotIndex = BladeSlotList->GetIndex();

	if (BladeSlotList->GetSelectId())
	{
		for (uint32 i = 0; i < BladeSlotList->GetSize(); ++i)
		{
			if (i != SlotIndex and BladeSlotList->GetId(i) == InBladeId)
			{
				return true;
			}
		}
	}

	return not CheckInSlot(InBladeId);
}

bool GfMenuObjBladeSet::CheckInSlot(uint32 InBladeId)
{
	return BladeSlotList->FindId(InBladeId) != NO_INDEX;
}

bool GfMenuObjBladeSet::SeqReturnBladeSlot()
{
	SendEvent(RootAcc[LAY_dr_team], GfMenuObjEvent_BladeSetFocusGain(true, true));
	RefreshBladeList();

	return true;
}

bool GfMenuObjBladeSet::SeqOpenImage()
{
	ui::ObjAcc BladeImgAcc = RootAcc[IMG_blimg01];

	if (BladeImgAcc.IsStreaming())
	{
		BladeImgAcc.SetAlpha(0.0f);

		return false;
	}

	uint32 BladeId = GfMenuReference::GetBlade(0);
	ui::ObjAcc BladeListLayAcc = RootAcc[LAY_bl_list];

	BladeListLayAcc.SetLayout(BladeImgAcc, "blade");

	GfMenuCharImageParams ImageParams;

	if (BladeId and GfMenuObjUtil::GetCharImageParams(true, BladeId, 1, ImageParams))
	{
		GfMenuObjUtil::Scale(BladeImgAcc, ImageParams.Scale);
		GfMenuObjUtil::AddPos(BladeImgAcc, ImageParams.Offset.X, ImageParams.Offset.Y);
	}

	BladeImgAcc.SetAlpha(1.0f);

	StartControl(BladeImgAcc, GfMenuControlBuilder()
		.Motion("cmn_fade_motion_lr", "fade_in_r")
		.StartDefault()
		.EndDefault());

	BladeImgAcc.SetAlpha(0.0f);

	return true;
}

void GfMenuObjBladeSet::MainListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc MainLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			MainLayAcc.SetDisp(true);

			SetFadeIn(MainLayAcc);

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (Event.Param == 2)
			{
				MainLayAcc.SetDisp(false);
				MainLayAcc.SetTerm();

				if (This->CloseMode == GfMenuBladeSetCloseMode_Return)
				{
					GfMenuObjMainMenu::CloseCharChange();

					ReturnFSLayer(This->RootAcc, GfMenuFullscreen::GetLayerIndex(This->LayerId));
				}
				else if (This->CloseMode == GfMenuBladeSetCloseMode_FSClose)
				{
					CloseFSLayer(MainLayAcc, true, true);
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
			GfMenuObjCommonStatus::CloseDriver();
			GfMenuObjCommonStatus::CloseBlade();

			SetFadeOut(MainLayAcc);

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}

void GfMenuObjBladeSet::BladeSlotListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc BladeSlotLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			This->SetupBladeSlot(BladeSlotLayAcc);

			GfMenuObjOperationInfo::SetGuideText(GfMenuOperationGuideId_BladeSlot, GfMenuOperationInfoGuideType_MainMenu);
			GfMenuObjMainMenu::SetSubIndexText(GfMenuMainSubContentsId_EngageBlades);

			GfMenuCursorControlParams CursorParams;

			CursorParams.CursorParams.Type = ui::ControlCursorSelectType_Center;
			CursorParams.CursorParams.bDockAbsolute = true;
			CursorParams.CursorParams.IdleAnimationName = "loop";
			CursorParams.ParentHandle = BladeSlotLayAcc.GetParentHandle();
			CursorParams.CursorHandle = BladeSlotLayAcc[IMG_blcursor_team];
			CursorParams.ObjNameList = IMG_tfacebase$;

			This->BladeSlotCursor <<= GfMenuObjUtil::CreateCursor(CursorParams);
			This->BladeSlotCursor->Open(0);

			GfMenuReference::SetBlade(0, 0);

			SendEvent(BladeSlotLayAcc, GfMenuObjEvent_BladeSetFocusGain(true, true));
			SendEvent(This->RootAcc[LAY_bl_list], GfMenuObjEvent_BladeSetFocusLose());

			break;
		}
		case ui::ObjEvent_InputSelect::EventType:
		{
			const ui::ObjEvent_InputSelect& Event = InEvent.As<ui::ObjEvent_InputSelect>();

			if (Event.Index != NO_INDEX)
			{
				This->BladeSlotList->SetIndex(Event.Index);

				uint32 BladeId = This->BladeSlotList->GetSelectId();

				This->UpdateBladeId(BladeId);

				GfMenuObjOperationInfo::SetActionEnable(BladeSlotLayAcc, ui::InputActionType_Action6, BladeId);

				uint32 BladeSlot = NO_INDEX;

				if (GfMenuObjUtil::IsValidBlade(BladeId))
				{
					BladeSlot = GfDataBlade::GetBladeSlot(BladeId);

					if (BladeSlot == GF_DRIVER_BLADE_SLOT_HIKARI)
					{
						BladeSlot = GfDataBlade::GetBladeSlot(GfBladeId_Homura);
					}
				}
				else
				{
					uint32 FirstBladeId = This->BladeSlotList->GetId(0);

					if (FirstBladeId == GfBladeId_Hikari and GfMenuObjUtil::HasHomura(GfMenuReference::GetDriver(0)))
					{
						FirstBladeId = GfBladeId_Homura;
					}

					BladeSlot = GfDataBlade::GetBladeSlot(FirstBladeId) + This->BladeSlotList->GetIndex(false);
					BladeSlot %= GF_DRIVER_BLADE_SLOT_MAX;
				}

				if (BladeSlot != NO_INDEX)
				{
					GfMenuReference::SetDriverVirtualBladeSlot(BladeSlot);
				}

				This->UpdateFavoriteOperation(BladeSlotLayAcc, BladeId);

				This->BladeSlotCursor->InputChange(Event.Index);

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
				if (not This->BladeList->IsEmpty())
				{
					SendEvent(BladeSlotLayAcc, GfMenuObjEvent_BladeSetFocusLose());
					SendEvent(This->RootAcc[LAY_bl_list], GfMenuObjEvent_BladeSetFocusGain());

					GfMenuObjOperationInfo::Remove(BladeSlotLayAcc);
					GfMenuObjUtil::PlaySeConfirm();
				}
			}
			else if (Event.Action == ui::InputActionType_Cancel)
			{
				SendEvent(BladeSlotLayAcc, GfMenuObjEvent_BladeSetFocusLose());
				SendEvent(This->RootAcc[LAY_main], GfMenuObjEvent_Close());

				GfMenuReference::SetDriverVirtualBladeSlot(0);
				GfMenuObjMainMenu::DisableCharChange();
				GfMenuObjUtil::PlaySeCancel();
			}
			else if (Event.Action == ui::InputActionType_Action4)
			{
				uint32 BladeId = This->BladeSlotList->GetSelectId();

				if (GfMenuObjUtil::IsValidBlade(BladeId))
				{
					if (GfMenuObjUtil::IsBladeFavorite(BladeId))
					{
						GfMenuObjUtil::SetFavorite(BladeId, false);
						GfMenuObjUtil::PlaySeCancel();
					}
					else
					{
						GfMenuObjUtil::SetFavorite(BladeId, true);
						GfMenuObjUtil::PlaySeConfirm();
					}

					This->UpdateFavoriteOperation(BladeSlotLayAcc, BladeId);
				}
				else
				{
					GfMenuObjUtil::PlaySeCancel();
				}
			}
			else if (Event.Action == ui::InputActionType_Action6)
			{
				if (uint32 BladeId = This->BladeSlotList->GetSelectId())
				{
					GfMenuCanDisengageBladeResult DisengageResult = GfMenuObjUtil::CanDisengageBlade(BladeId, 0, nullptr);
					uint32 BladeSlotCount = 0;

					for (uint32 i = 0; i < This->BladeSlotList->GetSize(); ++i)
					{
						if (GfMenuObjUtil::IsValidBlade(This->BladeSlotList->GetId(i)))
						{
							BladeSlotCount++;
						}
					}

					if (DisengageResult == GfMenuCanDisengageBladeResult_Allowed and BladeSlotCount > 1)
					{
						This->ConfirmWindowId = GfMenuCommonWindowId_DisengageBlade;
					}
					else
					{
						This->ConfirmWindowId = GfMenuCommonWindowId_CannotDisengageBlade;
					}

					This->ConfirmCallContext->Reset();

					GfMenuObjCommonText::Open(This->ConfirmCallContext, This->ConfirmWindowId, false);

					SetCallContextEventHandler(This->ConfirmCallContext, BladeSlotLayAcc);
					DisableInput(BladeSlotLayAcc);

					GfMenuObjOperationInfo::SetDisp(false);
				}
			}
			else if (Event.Action == ui::InputActionType_Sort)
			{
				GfMenuObjSort::Open(BladeSlotLayAcc, This->RootAcc[TXT_index_sort_label], GfMenuSortGroupId_Blade, This->SortIndex);

				DisableInput(BladeSlotLayAcc);

				GfMenuObjOperationInfo::Remove(BladeSlotLayAcc);
			}

			break;
		}
		case ui::ObjEvent_Condition::EventType:
		{
			const ui::ObjEvent_Condition& Event = InEvent.As<ui::ObjEvent_Condition>();

			if (Event.Id == COND_ID_BLADE_CHANGED and Event.Result == ui::EventConditionResult_NumberChanged)
			{
				This->OpenBladeImage();
			}

			break;
		}
		case GfMenuObjEvent_CallContextResult::EventType:
		{
			const GfMenuObjEvent_CallContextResult& Event = InEvent.As<GfMenuObjEvent_CallContextResult>();

			if (This->ConfirmCallContext and Event.Id == This->ConfirmCallContext->GetId())
			{
				if (Event.Result.Value1 or This->ConfirmWindowId != GfMenuCommonWindowId_DisengageBlade)
				{
					EnableInput(BladeSlotLayAcc);

					GfMenuObjOperationInfo::SetDisp(true);
				}
				else
				{
					uint32 DriverId = GfMenuReference::GetDriver(0);
					uint32 BladeId = This->BladeSlotList->GetSelectId();

					if (not BladeId)
					{
						SetInputActionEnable(BladeSlotLayAcc, ui::InputActionType_Action6, false);
						EnableInput(BladeSlotLayAcc);

						GfMenuObjOperationInfo::SetDisp(true);

						break;
					}

					GfDataObjAcc DriverDataAcc(GfObjType_Driver, DriverId);
					uint32 DisengageBladeId = BladeId;
					uint32 NewActiveBladeSlot = DriverDataAcc.GetActiveBladeSlot();

					if (NewActiveBladeSlot == GF_DRIVER_BLADE_SLOT_HIKARI)
					{
						NewActiveBladeSlot = GfDataBlade::GetBladeSlot(GfBladeId_Homura);
					}

					if (DriverDataAcc.GetBladeId() == BladeId)
					{
						do
						{
							NewActiveBladeSlot = (NewActiveBladeSlot + 1) % GfMenuObjUtil::GetBladeSlotCount();
						}
						while (not DriverDataAcc.GetBladeId(NewActiveBladeSlot));
					}

					if (DriverDataAcc.GetBladeId(NewActiveBladeSlot) == GfBladeId_Homura and GfDataBlade::IsHikariCurrent())
					{
						NewActiveBladeSlot = GF_DRIVER_BLADE_SLOT_HIKARI;
					}

					if (DisengageBladeId == GfBladeId_Hikari and GfMenuObjUtil::HasHomura(DriverId))
					{
						DisengageBladeId = GfBladeId_Homura;
					}

					GfSetBladeParams SetBladeParams;

					SetBladeParams.DriverId = DriverId;

					for (uint32 i = 0; i < GF_DRIVER_BLADE_SLOT_MAX_WITH_RULE; ++i)
					{
						uint32 CurBladeId = DriverDataAcc.GetBladeId(i);

						if (CurBladeId != DisengageBladeId)
						{
							SetBladeParams.BladeIds[i] = CurBladeId;
						}
					}

					SetBladeParams.ActiveBladeId = SetBladeParams.BladeIds[NewActiveBladeSlot];

					if (DriverId == GfDriverId_Rex and GfDataBlade::GetCreatorDriverId(BladeId) != GfDriverId_Rex)
					{
						GfDataBlade::SetEnableEngageRex(BladeId, false);
					}

					This->SetBladeCommandHandle = GfSmallComSetBlade::Create(SetBladeParams);

					This->Sequence.Wait(2);
					This->Sequence.Call(&GfMenuObjBladeSet::SeqReturnBladeSlot);

					DisableInput(BladeSlotLayAcc);

					GfMenuObjOperationInfo::Remove(BladeSlotLayAcc);

					if (GfDataBlade::IsFreeEngage(BladeId))
					{
						GfDataBlade::SetCreatorDriverId(BladeId, 0);
					}

					SetInputActionEnable(BladeSlotLayAcc, ui::InputActionType_Action6, false);
				}
			}

			break;
		}
		case GfMenuObjEvent_BladeSetFocusGain::EventType:
		{
			const GfMenuObjEvent_BladeSetFocusGain& Event = InEvent.As<GfMenuObjEvent_BladeSetFocusGain>();
			uint32 BladeSlot = This->BladeSlotList->GetIndex();

			if (Event.bRefresh)
			{
				This->RefreshBladeSlot();

				SetupInputSelect(BladeSlotLayAcc, BladeSlot, GfMenuObjUtil::GetBladeSlotCount());
				EnableInput(BladeSlotLayAcc);

				This->CreateBladeList(GfMenuReference::GetDriver(0));
				This->RefreshBladeList();
			}

			uint32 BladeId = This->BladeSlotList->GetSelectId();

			This->UpdateBladeId(BladeId);

			GfMenuReference::SetDriverVirtualBlade(0);

			if (Event.bActivate)
			{
				This->BladeSlotCursor->SetDisp(true);

				for (uint32 i = 0; i < GF_DRIVER_BLADE_SLOT_MAX; ++i)
				{
					BladeSlotLayAcc[IMG_tfram$(i)].SetImageIndex(0);
				}

				GfMenuObjOperationInfo::SetDisp(true);
				GfMenuObjOperationInfo::Add(BladeSlotLayAcc);

				This->UpdateFavoriteOperation(BladeSlotLayAcc, BladeId);

				GfMenuObjOperationInfo::SetGuideText(GfMenuOperationGuideId_BladeSlot, GfMenuOperationInfoGuideType_MainMenu);

				EnableInput(BladeSlotLayAcc);

				if (This->CloseMode == GfMenuBladeSetCloseMode_Default)
				{
					GfMenuObjMainMenu::OpenCharChange(BladeSlotLayAcc, GfMainMenuCharChangeMode_Driver, false);
				}
			}

			break;
		}
		case GfMenuObjEvent_BladeSetFocusLose::EventType:
		{
			GfMenuObjOperationInfo::Remove(BladeSlotLayAcc);

			DisableInput(BladeSlotLayAcc);

			break;
		}
		case GfMenuObjEvent_BladeSetEngage::EventType:
		{
			uint32 DriverId = GfMenuReference::GetDriver(0);
			GfDataObjAcc DriverDataAcc(GfObjType_Driver, DriverId);
			bool bHasHomura = GfMenuObjUtil::HasHomura(DriverId);
			uint32 BladeId = This->BladeList->GetSelectId();

			GfSmallComFieldVoice::CreateEngage(BladeId);

			if (bHasHomura and BladeId == GfBladeId_Hikari)
			{
				BladeId = GfBladeId_Homura;
			}

			uint32 BladeSlotCount = GfMenuObjUtil::GetBladeSlotCount();
			uint32 ActiveBladeSlot = DriverDataAcc.GetActiveBladeSlot();

			if (ActiveBladeSlot == GF_DRIVER_BLADE_SLOT_HIKARI)
			{
				ActiveBladeSlot = GfDataBlade::GetBladeSlot(GfBladeId_Homura);
			}

			if (ActiveBladeSlot == NO_INDEX)
			{
				ActiveBladeSlot = 0;
			}

			uint32 NewBladeSlot = ActiveBladeSlot + This->BladeSlotList->GetIndex();

			if (NewBladeSlot >= BladeSlotCount)
			{
				NewBladeSlot -= BladeSlotCount;
			}

			uint32 PrevBladeSlot = NO_INDEX;

			for (uint32 i = 0; i < BladeSlotCount; ++i)
			{
				if (DriverDataAcc.GetBladeId(i) == BladeId)
				{
					PrevBladeSlot = i;

					break;
				}
			}

			GfSetBladeParams SetBladeParams;

			for (uint32 i = 0; i < GF_DRIVER_BLADE_SLOT_MAX_WITH_RULE; ++i)
			{
				if (i == NewBladeSlot)
				{
					SetBladeParams.BladeIds[i] = BladeId;
				}
				else if (i == PrevBladeSlot)
				{
					SetBladeParams.BladeIds[i] = This->BladeSlotList->GetSelectId();
				}
				else
				{
					SetBladeParams.BladeIds[i] = DriverDataAcc.GetBladeId(i);
				}

				if (bHasHomura and i < GF_DRIVER_BLADE_SLOT_MAX and SetBladeParams.BladeIds[i] == GfBladeId_Hikari)
				{
					SetBladeParams.BladeIds[i] = GfBladeId_Homura;
				}
			}

			SetBladeParams.DriverId = DriverId;

			if (uint32 ActiveBladeId = SetBladeParams.BladeIds[ActiveBladeSlot])
			{
				SetBladeParams.ActiveBladeId = ActiveBladeId;
			}
			else
			{
				SetBladeParams.ActiveBladeId = SetBladeParams.BladeIds[NewBladeSlot];
			}

			if (SetBladeParams.ActiveBladeId == GfBladeId_Homura and GfDataBlade::IsHikariCurrent())
			{
				SetBladeParams.ActiveBladeId = GfBladeId_Hikari;
			}

			if (PrevBladeSlot == NO_INDEX)
			{
				if (uint32 PrevDriverId = GfDataBlade::GetDriverId(BladeId))
				{
					GfSmallComPartyChange::RemoveBlade(PrevDriverId, GfDataBlade::GetBladeSlot(BladeId), true);

					if (not GfDataBlade::IsFreeEngage(BladeId))
					{
						GfDataBlade::SetEnableEngageRex(BladeId, DriverId == GfDriverId_Rex);
					}

					This->Sequence.Wait(4);
				}
				else if (DriverId == GfDriverId_Rex and GfGameManager::IsRexAwakening())
				{
					if (not GfDataBlade::IsFreeEngage(BladeId))
					{
						GfDataBlade::SetEnableEngageRex(BladeId, true);
					}
				}

				if (uint32 ReplacedBladeId = This->BladeSlotList->GetSelectId())
				{
					if (GfDataBlade::IsFreeEngage(ReplacedBladeId))
					{
						GfDataBlade::SetCreatorDriverId(ReplacedBladeId, 0);
					}
					else if (GfDataBlade::IsEnableEngageRex(ReplacedBladeId))
					{
						GfDataBlade::SetEnableEngageRex(ReplacedBladeId, false);
					}
				}
			}

			This->SetBladeCommandHandle = GfSmallComSetBlade::Create(SetBladeParams);

			This->Sequence.Wait(2);
			This->Sequence.Call(&GfMenuObjBladeSet::SeqReturnBladeSlot);

			DisableInput(BladeSlotLayAcc);

			GfMenuObjOperationInfo::Remove(BladeSlotLayAcc);

			if (GfDataBlade::IsFreeEngage(BladeId))
			{
				GfDataBlade::SetCreatorDriverId(BladeId, DriverId);
			}

			break;
		}
		case GfMenuObjEvent_CharChange::EventType:
		{
			const GfMenuObjEvent_CharChange& Event = InEvent.As<GfMenuObjEvent_CharChange>();

			GfMenuReference::SetDriver(0, Event.Id);

			SendEvent(BladeSlotLayAcc, GfMenuObjEvent_BladeSetFocusGain(true, false));

			break;
		}
		case GfMenuObjEvent_Sort::EventType:
		{
			const GfMenuObjEvent_Sort& Event = InEvent.As<GfMenuObjEvent_Sort>();

			EnableInput(BladeSlotLayAcc);

			GfMenuObjOperationInfo::Add(BladeSlotLayAcc);

			if (Event.bConfirm)
			{
				This->SortIndex = Event.SortIndex;

				This->SortBladeList();
				This->RefreshBladeList();
			}

			This->UpdateFavoriteOperation(BladeSlotLayAcc, This->BladeSlotList->GetSelectId());

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}

void GfMenuObjBladeSet::BladeListListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc BladeListLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			This->SetupBladeList(BladeListLayAcc);

			GfMenuCursorControlParams CursorParams;

			CursorParams.CursorParams.Type = ui::ControlCursorSelectType_Center;
			CursorParams.CursorParams.bDockAbsolute = true;
			CursorParams.CursorParams.IdleAnimationName = "loop";
			CursorParams.ParentHandle = BladeListLayAcc.GetParentHandle();
			CursorParams.CursorHandle = BladeListLayAcc[IMG_blcursor_list];
			CursorParams.ObjNameList = IMG_facebase$;

			This->BladeListCursor <<= GfMenuObjUtil::CreateCursor(CursorParams);

			This->CreateBladeList(GfMenuReference::GetDriver(0));

			DisableInput(BladeListLayAcc);

			This->SortIndex = 0;

			uint32 SortId = GfMenuObjSort::GetSortId(GfMenuSortGroupId_Blade, This->SortIndex);

			GfMenuObjSort::SetSortLabelText(This->RootAcc[TXT_index_sort_label], SortId);

			SelectIndex = 0;

			break;
		}
		case ui::ObjEvent_InputSelect::EventType:
		{
			const ui::ObjEvent_InputSelect& Event = InEvent.As<ui::ObjEvent_InputSelect>();

			This->BladeList->SetIndex(Event.Index);

			if (This->BladeListCursor->InputChange(Event.Index - This->BladeList->GetColumnSize() * This->BladeList->GetRowOffset()))
			{
				uint32 BladeId = This->BladeList->GetId(Event.Index);

				This->UpdateBladeId(BladeId);

				GfMenuReference::SetDriverVirtualBlade(BladeId);

				This->UpdateFavoriteOperation(BladeListLayAcc, BladeId);
			}

			if (Event.PrevIndex != NO_INDEX and Event.Index != Event.PrevIndex)
			{
				GfMenuObjUtil::PlaySeCursor();
			}

			This->RefreshBladeList();

			SelectIndex = Event.Index;

			break;
		}
		case ui::ObjEvent_InputAction::EventType:
		{
			const ui::ObjEvent_InputAction& Event = InEvent.As<ui::ObjEvent_InputAction>();

			if (Event.Action == ui::InputActionType_Confirm)
			{
				uint32 NewBladeId = This->BladeList->GetId(Event.SelectIndex);
				uint32 PrevBladeId = This->BladeSlotList->GetSelectId();

				if (not NewBladeId or PrevBladeId == NewBladeId)
				{
					GfMenuObjUtil::PlaySeCancel();

					break;
				}

				uint32 DriverId = GfMenuReference::GetDriver(0);
				uint32 EngageErrorWindowId = 0;

				if (This->CheckBladeSet(NewBladeId) and not This->CheckInSlot(NewBladeId))
				{
					if (GfDataBlade::GetDriverId(NewBladeId))
					{
						if (GfMenuCanDisengageBladeResult DisengageResult = GfMenuObjUtil::CanDisengageBlade(NewBladeId, DriverId, nullptr))
						{
							if (DisengageResult == GfMenuCanDisengageBladeResult_OtherDriverTopPosition)
							{
								EngageErrorWindowId = GfMenuCommonWindowId_CannotDisengageOtherDriverTopBlade;
							}
							else
							{
								EngageErrorWindowId = GfMenuCommonWindowId_CannotDisengageBlade;
							}
						}
					}

					if (GfMenuCanDisengageBladeResult DisengageResult = GfMenuObjUtil::CanDisengageBlade(PrevBladeId, 0, nullptr))
					{
						if (DisengageResult == GfMenuCanDisengageBladeResult_CantMoveTopPosition)
						{
							if (GfDataBlade::GetCreatorDriverId(NewBladeId) != GfDataBlade::GetCreatorDriverId(PrevBladeId))
							{
								if (not GfDataBlade::IsFreeEngage(NewBladeId))
								{
									EngageErrorWindowId = GfMenuCommonWindowId_CannotDisengageBlade;
								}
							}
						}
						else
						{
							EngageErrorWindowId = GfMenuCommonWindowId_CannotDisengageBlade;
						}
					}
				}

				if (not PrevBladeId and This->BladeSlotList->GetId(0) == NewBladeId)
				{
					EngageErrorWindowId = GfMenuCommonWindowId_CannotMoveTopBlade;
				}

				if (not EngageErrorWindowId)
				{
					SendEvent(BladeListLayAcc, GfMenuObjEvent_BladeSetFocusLose());

					uint32 EngageWindowId = 0;

					if (GfDataBlade::IsActivateMercenaryTeam(NewBladeId))
					{
						EngageWindowId = GfMenuCommonWindowId_RecallMercenaryBladeAndEngage;

						This->ConfirmWindowId = EngageWindowId;
						This->ConfirmCallContext->Reset();

						GfMenuObjCommonText::OpenMissionStop(This->ConfirmCallContext, This->ConfirmWindowId, NewBladeId);

						SetCallContextEventHandler(This->ConfirmCallContext, BladeListLayAcc);
					}
					else
					{
						if (GfDataBlade::IsFreeEngage(NewBladeId))
						{
							if (GfDataBlade::GetCreatorDriverId(NewBladeId) and GfDataBlade::GetCreatorDriverId(NewBladeId) != DriverId)
							{
								EngageWindowId = GfMenuCommonWindowId_EngageOtherDriverBlade;
							}
						}
						else
						{
							if (DriverId != GfDriverId_Rex and GfDataBlade::IsEnableEngageRex(NewBladeId))
							{
								EngageWindowId = GfMenuCommonWindowId_DisengageBladeRestoreDriver;
							}
							else if (DriverId == GfDriverId_Rex
								and not GfDataBlade::IsEnableEngageRex(NewBladeId)
								and GfDataBlade::GetCreatorDriverId(NewBladeId) != GfDriverId_Rex)
							{
								EngageWindowId = GfMenuCommonWindowId_EngageOtherDriverBlade;
							}
						}

						if (EngageWindowId)
						{
							This->ConfirmWindowId = EngageWindowId;
							This->ConfirmCallContext->Reset();

							GfMenuObjCommonText::Open(This->ConfirmCallContext, This->ConfirmWindowId, false);

							SetCallContextEventHandler(This->ConfirmCallContext, BladeListLayAcc);
						}
					}

					if (EngageWindowId)
					{
						if (This->CloseMode == GfMenuBladeSetCloseMode_Default)
						{
							GfMenuObjMainMenu::DisableCharChange();
						}
					}
					else
					{
						SendEvent(This->RootAcc[LAY_dr_team], GfMenuObjEvent_BladeSetEngage());
					}

					GfMenuObjUtil::PlaySeConfirm();
				}
				else
				{
					This->ConfirmWindowId = EngageErrorWindowId;
					This->ConfirmCallContext->Reset();

					GfMenuObjCommonText::Open(This->ConfirmCallContext, This->ConfirmWindowId, false);

					SetCallContextEventHandler(This->ConfirmCallContext, BladeListLayAcc);
				}
			}
			else if (Event.Action == ui::InputActionType_Cancel)
			{
				SendEvent(BladeListLayAcc, GfMenuObjEvent_BladeSetFocusLose());
				SendEvent(This->RootAcc[LAY_dr_team], GfMenuObjEvent_BladeSetFocusGain(false, true));

				GfMenuReference::SetDriverVirtualBlade(0);
				GfMenuObjMainMenu::DisableCharChange();
				GfMenuObjUtil::PlaySeCancel();
			}
			else if (Event.Action == ui::InputActionType_Action4)
			{
				uint32 BladeId = This->BladeList->GetSelectId();

				if (GfMenuObjUtil::IsValidBlade(BladeId))
				{
					if (GfMenuObjUtil::IsBladeFavorite(BladeId))
					{
						GfMenuObjUtil::SetFavorite(BladeId, false);
						GfMenuObjUtil::PlaySeCancel();
					}
					else
					{
						GfMenuObjUtil::SetFavorite(BladeId, true);
						GfMenuObjUtil::PlaySeConfirm();
					}

					This->UpdateFavoriteOperation(BladeListLayAcc, BladeId);
				}
				else
				{
					GfMenuObjUtil::PlaySeCancel();
				}
			}
			else if (Event.Action == ui::InputActionType_Sort)
			{
				GfMenuObjSort::Open(BladeListLayAcc, This->RootAcc[TXT_index_sort_label], GfMenuSortGroupId_Blade, This->SortIndex);

				DisableInput(BladeListLayAcc);

				GfMenuObjOperationInfo::Remove(BladeListLayAcc);
			}

			break;
		}
		case GfMenuObjEvent_CallContextResult::EventType:
		{
			const GfMenuObjEvent_CallContextResult& Event = InEvent.As<GfMenuObjEvent_CallContextResult>();

			if (This->ConfirmCallContext and Event.Id == This->ConfirmCallContext->GetId())
			{
				if (mm::OneOf(This->ConfirmWindowId,
					GfMenuCommonWindowId_EngageBlade,
					GfMenuCommonWindowId_RecallMercenaryBladeAndEngage,
					GfMenuCommonWindowId_EngageOtherDriverBlade,
					GfMenuCommonWindowId_DisengageBladeRestoreDriver))
				{
					if (Event.Result.Value1 == 0)
					{
						if (This->ConfirmWindowId == GfMenuCommonWindowId_RecallMercenaryBladeAndEngage)
						{
							uint32 BladeId = This->BladeList->GetSelectId();
							uint32 TeamId = GfDataMercenaries::GetTeamIdByBlade(BladeId);

							GfGameMercenaries::CancelMission(GfDataMercenaries::GetTeamMission(TeamId));

							if (GfDataHana::IsValid(BladeId))
							{
								GfGameMercenaries::ClearTeamMemberForHana(TeamId);
							}
							else
							{
								GfGameMercenaries::ClearTeamMember(TeamId);
							}
						}

						SendEvent(BladeListLayAcc, GfMenuObjEvent_BladeSetFocusLose());
						SendEvent(This->RootAcc[LAY_dr_team], GfMenuObjEvent_BladeSetEngage());
					}
					else
					{
						SendEvent(BladeListLayAcc, GfMenuObjEvent_BladeSetFocusGain());
					}
				}

				GfMenuObjOperationInfo::SetDisp(true);
			}

			break;
		}
		case GfMenuObjEvent_BladeSetFocusGain::EventType:
		{
			This->BladeListCursor->Open(0);
			This->BladeListCursor->SetDisp(true);

			GfMenuObjOperationInfo::Add(BladeListLayAcc);
			GfMenuObjOperationInfo::SetGuideText(GfMenuOperationGuideId_BladeEngage, GfMenuOperationInfoGuideType_MainMenu);

			SelectIndex = This->BladeList->GetIndex();

			ResetInputSelect(BladeListLayAcc);
			SetupInputSelect(BladeListLayAcc, SelectIndex, mm::Math::AlignUp(This->BladeList->GetSize(), GRID_COLUMNS));
			SetInputPadLineSize(BladeListLayAcc, 5);
			EnableInput(BladeListLayAcc);

			if (This->CloseMode == GfMenuBladeSetCloseMode_Default)
			{
				GfMenuObjMainMenu::OpenCharChange(BladeListLayAcc, GfMainMenuCharChangeMode_Driver, false);
			}

			break;
		}
		case GfMenuObjEvent_BladeSetFocusLose::EventType:
		{
			This->BladeListCursor->SetDisp(false);

			GfMenuObjOperationInfo::Remove(BladeListLayAcc);

			DisableInput(BladeListLayAcc);

			break;
		}
		case GfMenuObjEvent_CharChange::EventType:
		{
			const GfMenuObjEvent_CharChange& Event = InEvent.As<GfMenuObjEvent_CharChange>();

			GfMenuReference::SetDriver(0, Event.Id);

			SendEvent(BladeListLayAcc, GfMenuObjEvent_BladeSetFocusLose());
			SendEvent(This->RootAcc[LAY_dr_team], GfMenuObjEvent_BladeSetFocusGain(true, true));

			break;
		}
		case GfMenuObjEvent_Sort::EventType:
		{
			const GfMenuObjEvent_Sort& Event = InEvent.As<GfMenuObjEvent_Sort>();

			EnableInput(BladeListLayAcc);

			GfMenuObjOperationInfo::Add(BladeListLayAcc);

			if (Event.bConfirm)
			{
				This->SortIndex = Event.SortIndex;

				This->SortBladeList();

				uint32 BladeId = This->BladeList->GetSelectId();

				This->UpdateBladeId(BladeId);

				GfMenuReference::SetDriverVirtualBlade(BladeId);

				This->RefreshBladeList();
				This->UpdateFavoriteOperation(BladeListLayAcc, This->BladeList->GetSelectId());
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
