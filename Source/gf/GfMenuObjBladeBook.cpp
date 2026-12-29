#include "GfMenuObjBladeBook.h"

#include "GfBdat_CHR_Bl.h"
#include "GfDataBlade.h"
#include "GfDataEvent.h"
#include "GfDataFlags.h"
#include "GfDataUtil.h"
#include "GfGameManager.h"
#include "GfGameVoice.h"
#include "GfMenuAdapterManager.h"
#include "GfMenuBladeList.h"
#include "GfMenuCharDataAdapter.h"
#include "GfMenuCommon.h"
#include "GfMenuFullscreen.h"
#include "GfMenuObjBladeRelease.h"
#include "GfMenuObjMainMenu.h"
#include "GfMenuObjOperationInfo.h"
#include "GfMenuObjUtil.h"
#include "GfMenuReference.h"
#include "UIO_mnu021_blade_book.h"

#include "ui/ControlCursorSelect.h"
#include "ui/EventCondition.h"
#include "ui/InputPointer.h"
#include "ui/SelectObjList.h"

static constexpr uint32 FS_INPUT_SELECT = 0;
static constexpr uint32 FS_INPUT_PREVIEW = 1;
static constexpr uint32 GRID_ROWS = 3;
static constexpr uint32 GRID_COLUMNS = 5;
static constexpr uint32 ZOOM_MAX = 4;

static bool IsSecretBlade(uint32 InBladeId)
{
	if (not GfMenuObjUtil::IsValidBlade(InBladeId))
	{
		return true;
	}

	if (GfDataBlade::IsRegularBlade(InBladeId))
	{
		switch (InBladeId)
		{
			case GfBladeId_Homura:
				return GfDataUtil::GetScenario() < GF_SCENARIO(1, 31);
			case GfBladeId_Hikari:
				return GfDataUtil::GetScenario() < GF_SCENARIO(3, 48);
			case GfBladeId_Byakko:
				return GfDataUtil::GetScenario() < GF_SCENARIO(2, 10);
			case GfBladeId_HanaJS:
				return GfDataUtil::GetScenario() < GF_SCENARIO(2, 33);
			case GfBladeId_HanaJK:
				return GfDataUtil::GetScenario() < GF_SCENARIO(4, 54);
			case GfBladeId_HanaJD:
				return not GfDataFlags::Get(GfFlag1_HanaJDUnlock);
			case GfBladeId_Suzaku:
				return GfDataUtil::GetScenario() < GF_SCENARIO(3, 13);
			case GfBladeId_Kagutsuchi:
				return GfDataUtil::GetScenario() < GF_SCENARIO(5, 4);
			case GfBladeId_Saika:
				return GfDataUtil::GetScenario() < GF_SCENARIO(5, 42);
			case GfBladeId_Nia:
				return GfDataUtil::GetScenario() < GF_SCENARIO(7, 40);
		}
	}
	else if (GfDataBlade::IsRareBlade(InBladeId))
	{
		if (InBladeId == GfBladeId_MomoImaginary)
		{
			InBladeId = GfBladeId_Momo;
		}

		switch (InBladeId)
		{
			case GfBladeId_Hanabuster:
				return not GfDataFlags::Get(GfFlag1_HanabusterUnlock);
			case GfBladeId_Shulk:
				return not GfDataFlags::Get(GfFlag1_ShulkUnlock);
			case GfBladeId_Fiorung:
				return not GfDataFlags::Get(GfFlag1_FiorungUnlock);
			case GfBladeId_Elma:
				return not GfDataFlags::Get(GfFlag1_ElmaUnlock);
			case GfBladeId_Satahiko:
				return not GfDataFlags::Get(GfFlag1_SatahikoUnlock);
		}

		if (not GfDataBlade::IsActivateUnuse(InBladeId))
		{
			return false;
		}

		if (uint32 EventId = GfDataBlade::GetCreateEventId(InBladeId))
		{
			if (GfDataEvent::IsWatchedEvent(EventId))
			{
				return false;
			}
		}
	}

	return true;
}

GfMenuObjBladeBook::GfMenuObjBladeBook(ui::ObjHandle InRootHandle)
	: GfMenuObj(InRootHandle)
	, Sequence(this)
{
}

GfMenuObjBladeBook::~GfMenuObjBladeBook()
{
}

void GfMenuObjBladeBook::Initialize()
{
	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];

	CreateListener<MainListener>(this, MainLayAcc);

	BladeList <<= GfMenuBladeList::Create(MM_TAG_CALL());

	GfMenuBladeListBookParams BladeListParams;

	BladeListParams.PageRowSize = GRID_ROWS;
	BladeListParams.PageColumnSize = GRID_COLUMNS;

	BladeList->SetupFromBook(BladeListParams);

	GfMenuReference::SetBlade(0, 0);

	ui::ObjAcc SelectLayAcc = MainLayAcc[LAY_select];

	CreateListener<SelectListener>(this, SelectLayAcc);
	SetFSInputObj(FS_INPUT_SELECT, SelectLayAcc);
	SendEvent(SelectLayAcc, GfMenuObjEvent_BladeBookSelectOpen(false));

	GfMenuAdapterManager::BeginAddAfterUpdate();

	ui::ObjAcc ListLayAcc = SelectLayAcc[LAY_list_bl];

	BladeObjList <<= ui::SelectObjList::Create(MM_TAG_CALL(), GfMem_Program);
	BladeObjList->PickupObj(ListLayAcc, LAY_list_bl$);

	ui::ControlCursorSelectParams CursorParams;

	CursorParams.Type = ui::ControlCursorSelectType_Center;
	CursorParams.bDockAbsolute = true;
	CursorParams.IdleAnimationName = "loop";

	Cursor <<= ui::ControlCursorSelect::Create(MM_TAG_CALL(), ListLayAcc[IMG_list_bl_cursor], CursorParams, BladeObjList);

	for (uint32 i = 0; i < BladeObjList->GetSize(); ++i)
	{
		GfMenuCharDataAdapter::CreateFromBladeList(ListLayAcc[IMG_list_bl_face$(i)], GfMenuCharDataAdapterMode_Img_FaceIcon, BladeList, i, false);

		if (GfMenuCharDataAdapter* Adapter = GfMenuCharDataAdapter::CreateFromBladeList(ListLayAcc[IMG_list_bl_info_wpn$(i)], GfMenuCharDataAdapterMode_Img_BladeWeaponIcon, BladeList, i, false))
		{
			Adapter->SetLinkDispObjHandle(ListLayAcc[LAY_list_bl_info_wpn$(i)]);
		}

		if (GfMenuCharDataAdapter* Adapter = GfMenuCharDataAdapter::CreateFromBladeList(ListLayAcc[IMG_list_bl_info_elem$(i)], GfMenuCharDataAdapterMode_Img_BladeAttrIcon, BladeList, i, false))
		{
			Adapter->SetLinkDispObjHandle(ListLayAcc[LAY_list_bl_info_elem$(i)]);
		}
	}

	GfMenuObjUtil::CreateScrollbarPlugin(ListLayAcc[IMG_list_bl_scroll_bar], BladeList, IMG_list_bl_scroll_bar_base, true);

	GfMenuAdapterManager::EndAddAfterUpdate();

	ui::ObjAcc BladeImgAcc = SelectLayAcc[IMG_bl_img];

	GfMenuCharDataAdapter::CreateFromReferenceBlade(BladeImgAcc, GfMenuCharDataAdapterMode_Img_BladeBustup, 0, false);

	BladeImgAcc.SetAlpha(0.0f);
	BladeImgAcc.SetStreamImage2();

	GfMenuAdapterManager::BeginAddAfterUpdate();

	GfMenuCharDataAdapter::CreateFromReferenceBlade(SelectLayAcc[TXT_status_bl_index_name], GfMenuCharDataAdapterMode_Text_Name, 0, false);
	GfMenuCharDataAdapter::CreateFromReferenceBlade(SelectLayAcc[IMG_status_bl_index_wpn_icon], GfMenuCharDataAdapterMode_Img_BladeWeaponIcon, 0, false);
	GfMenuCharDataAdapter::CreateFromReferenceBlade(SelectLayAcc[IMG_status_bl_index_elm_icon], GfMenuCharDataAdapterMode_Img_BladeAttrIcon, 0, false);

	GfMenuAdapterManager::EndAddAfterUpdate();

	ui::ObjAcc PreviewLayAcc = MainLayAcc[LAY_preview];

	GfMenuCharDataAdapter::CreateFromReferenceBlade(PreviewLayAcc[TXT_preview_name], GfMenuCharDataAdapterMode_Text_Name, 0, false);
	GfMenuCharDataAdapter::CreateFromReferenceBlade(PreviewLayAcc[IMG_prev_bl_img], GfMenuCharDataAdapterMode_Img_BladeBustup, 0, false);
	GfMenuCharDataAdapter::CreateFromReferenceBlade(PreviewLayAcc[TXT_preview_cv_name], GfMenuCharDataAdapterMode_Text_BladeVoiceActorName, 0, false);
	GfMenuCharDataAdapter::CreateFromReferenceBlade(PreviewLayAcc[TXT_preview_ilust_name], GfMenuCharDataAdapterMode_Text_BladeIllustratorName, 0, false);

	CreateListener<PreviewListener>(this, PreviewLayAcc);
	SetFSInputObj(FS_INPUT_PREVIEW, PreviewLayAcc);

	ui::ObjAcc PreviewImgAcc = PreviewLayAcc[IMG_prev_bl_img];

	PreviewStartPos = PreviewImgAcc.GetPositionCenter();
	PreviewStartScale = PreviewImgAcc.GetScale();
	PreviewScale = PreviewStartScale.X;

	GfMenuObj::Initialize();
}

void GfMenuObjBladeBook::Finalize()
{
	StopVoice();

	GfMenuObj::Finalize();
}

void GfMenuObjBladeBook::Update()
{
	Sequence.Update();

	if (VoiceHandle and GfGameVoice::GetResult(VoiceHandle) >= GfGameVoiceResult_Stop)
	{
		VoiceHandle = GfVoiceHandle();
	}

	GfMenuObj::Update();
}

void GfMenuObjBladeBook::RefreshBladeList(ui::ObjAcc InSelectLayAcc)
{
	ui::ObjAcc ListLayAcc = InSelectLayAcc[LAY_list_bl];

	for (uint32 i = 0; i < BladeList->GetPageSize(); ++i)
	{
		uint32 BladeId = BladeList->GetId(i, true);
		bool bSecret = IsSecretBlade(BladeId);

		ListLayAcc[IMG_list_bl_face$(i)].SetAlpha(bSecret ? 0.0f : 1.0f);
		ListLayAcc[IMG_list_bl_secret$(i)].SetDisp(bSecret and BladeId);
	}
}

void GfMenuObjBladeBook::RefreshPreviewScale(ui::ObjAcc InPreviewLayAcc)
{
	float NewScale = mm::Math::Lerp(PreviewStartScale.X, 2.0f, mm::Math::FDiv(PreviewZoom, ZOOM_MAX));
	mm::Recti16 NewRect = CalcPreviewRect(InPreviewLayAcc, NewScale);
	float OffsetScale = mm::Math::FDiv(NewRect.Height, PreviewRect.Height);

	PreviewOffset.X = mm::Math::Round(PreviewOffset.X * OffsetScale);
	PreviewOffset.Y = mm::Math::Round(PreviewOffset.Y * OffsetScale);

	if (PreviewZoom == 0)
	{
		PreviewOffset.Y = -(NewRect.Size.Y / 2);
	}

	ui::InputPointerSelectParams PointerSelectParams;

	PointerSelectParams.RegionRect = NewRect;

	SetupInputPointerSelect(InPreviewLayAcc, PointerSelectParams);

	mm::Vec2i16 PointerPos;

	PointerPos.X = NewRect.Pos.X + (NewRect.Size.X / 2) - PreviewOffset.X;
	PointerPos.Y = PreviewStartPos.Y - PreviewOffset.Y;

	SetInputPointerPosition(InPreviewLayAcc, PointerPos);

	PreviewRect = NewRect;
	PreviewScale = NewScale;
}

mm::Recti16 GfMenuObjBladeBook::CalcPreviewRect(ui::ObjAcc InPreviewLayAcc, float InScale)
{
	mm::Recti16 ImageRect = InPreviewLayAcc[IMG_prev_bl_img].GetRect(false, false);
	mm::Recti16 Rect;

	Rect.Size.X = mm::Math::Round(ImageRect.Size.X * InScale);
	Rect.Size.Y = mm::Math::Round(ImageRect.Size.Y * InScale);
	Rect.Size -= ui::Util::GetScreenSize();
	Rect.Size.X = mm::Math::Max(Rect.Size.X, 0);
	Rect.Size.Y = mm::Math::Max(Rect.Size.Y, 0);
	Rect.Pos = PreviewStartPos - (Rect.Size / 2);

	return Rect;
}

void GfMenuObjBladeBook::StopVoice()
{
	if (VoiceHandle)
	{
		GfGameVoice::StopVoice(VoiceHandle);

		VoiceHandle = GfVoiceHandle();
	}
}

void GfMenuObjBladeBook::PlayVoice(const char* InName)
{
	if (mm::String::IsNullOrEmpty(InName))
	{
		return;
	}

	StopVoice();

	VoiceHandle = GfGameVoice::PlayVoice(InName);
}

bool GfMenuObjBladeBook::SeqOpenImage()
{
	ui::ObjAcc BladeImgAcc = RootAcc[IMG_bl_img];

	if (BladeImgAcc.IsStreaming())
	{
		BladeImgAcc.SetAlpha(0.0f);

		return false;
	}

	uint32 BladeId = GfMenuReference::GetBlade(0);

	RootAcc[LAY_select].SetLayout(BladeImgAcc, "bl_img01");

	GfMenuCharImageParams ImageParams;

	if (GfMenuObjUtil::GetCharImageParams(true, BladeId, 1, ImageParams))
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

	if (IsSecretBlade(BladeId))
	{
		RootAcc[LAY_bl_img].SetColorMul("black");
		RootAcc[LAY_bl_img].SetColorAdd("txt_list_index_mul");
	}
	else
	{
		RootAcc[LAY_bl_img].SetColorMul("white");
		RootAcc[LAY_bl_img].SetColorAdd("black");
	}

	return true;
}

void GfMenuObjBladeBook::MainListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc MainLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			GfMenuObjMainMenu::SetSubIndexText(GfMenuMainSubContentsId_BladeBook);

			StartPresetControl(MainLayAcc, GfMenuPresetControlBuilder()
				.Alpha()
				.In());

			break;
		}
		case ui::ObjEvent_Terminate::EventType:
		{
			GfMenuObjMainMenu::SetDispGuide(true);

			StartPresetControl(MainLayAcc, GfMenuPresetControlBuilder()
				.Alpha()
				.Out()
				.EndTerm());

			break;
		}
		case GfMenuObjEvent_BladeBookOpenPreview::EventType:
		{
			GfMenuObjMainMenu::SetDispGuide(false);

			SendEvent(MainLayAcc[LAY_select], GfMenuObjEvent_Close());
			SendEvent(MainLayAcc[LAY_preview], GfMenuObjEvent_Open());

			break;
		}
		case GfMenuObjEvent_BladeBookClosePreview::EventType:
		{
			GfMenuObjMainMenu::SetDispGuide(true);

			SendEvent(MainLayAcc[LAY_select], GfMenuObjEvent_BladeBookSelectOpen(true));
			SendEvent(MainLayAcc[LAY_preview], GfMenuObjEvent_Close());

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}

void GfMenuObjBladeBook::SelectListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc SelectLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			SelectIndex = 0;

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (Event.Param == 1)
			{
				EnableFSInput(FS_INPUT_SELECT);

				GfMenuObjOperationInfo::Add(SelectLayAcc);
			}

			break;
		}
		case ui::ObjEvent_InputSelect::EventType:
		{
			const ui::ObjEvent_InputSelect& Event = InEvent.As<ui::ObjEvent_InputSelect>();

			if (Event.Index != NO_INDEX)
			{
				This->BladeList->SetIndex(Event.Index);
				This->BladeObjList->SetIndex(Event.Index - This->BladeList->GetColumnSize() * This->BladeList->GetRowOffset());

				uint32 BladeId = This->BladeList->GetId(Event.Index);
				uint32 PrevBladeId = GfMenuReference::GetBlade(0);

				GfMenuReference::SetBlade(0, BladeId);

				if (GfMenuObjUtil::IsBladeDifferentImage(PrevBladeId, BladeId))
				{
					StopControl(SelectLayAcc[IMG_bl_img]);

					SelectLayAcc[IMG_bl_img].SetAlpha(0.0f);

					if (BladeId)
					{
						This->Sequence.Clear();
						This->Sequence.Call(&GfMenuObjBladeBook::SeqOpenImage);
					}
				}

				This->RefreshBladeList(SelectLayAcc);

				SelectLayAcc[LAY_bl_name].SetDisp(not IsSecretBlade(BladeId));

				if (Event.PrevIndex != NO_INDEX and Event.Index != Event.PrevIndex)
				{
					GfMenuObjUtil::PlaySeCursor();
				}
			}

			SelectIndex = Event.Index;

			break;
		}
		case ui::ObjEvent_InputAction::EventType:
		{
			const ui::ObjEvent_InputAction& Event = InEvent.As<ui::ObjEvent_InputAction>();

			if (Event.Action == ui::InputActionType_Confirm)
			{
				if (SelectIndex >= This->BladeList->GetSize())
				{
					GfMenuObjUtil::PlaySeCancel();

					break;
				}

				uint32 BladeId = This->BladeList->GetSelectId();

				if (IsSecretBlade(BladeId))
				{
					GfMenuObjUtil::PlaySeCancel();

					break;
				}

				DisableInput(SelectLayAcc);

				GfMenuObjOperationInfo::Remove(SelectLayAcc);

				SendEvent(This->RootAcc[LAY_main], GfMenuObjEvent_BladeBookOpenPreview());

				GfMenuObjUtil::PlaySeConfirm();
			}
			else if (Event.Action == ui::InputActionType_Cancel)
			{
				ReturnFSLayer(This->RootAcc, GfMenuFullscreen::GetLayerIndex(This->LayerId));
				DisableFSInput();

				GfMenuObjOperationInfo::Remove(SelectLayAcc);
				GfMenuObjUtil::PlaySeCancel();
			}

			break;
		}
		case GfMenuObjEvent_BladeBookSelectOpen::EventType:
		{
			const GfMenuObjEvent_BladeBookSelectOpen& Event = InEvent.As<GfMenuObjEvent_BladeBookSelectOpen>();

			if (Event.bReturn)
			{
				SetCommonFadeIn(SelectLayAcc, GfMenuCommonFadeType_Alpha, 1);
			}
			else
			{
				ResetInputSelect(SelectLayAcc);
				SetupInputSelect(SelectLayAcc, SelectIndex, mm::Math::AlignUp(This->BladeList->GetSize(), GRID_COLUMNS));
				SetInputPadLineSize(SelectLayAcc, GRID_COLUMNS);
				EnableFSInput(FS_INPUT_SELECT);

				GfMenuObjOperationInfo::Add(SelectLayAcc);
			}

			GfMenuObjOperationInfo::SetGuideText(GfMenuOperationGuideId_SelectBlade, GfMenuOperationInfoGuideType_MainMenu);

			This->Cursor->SetDisp(true);

			This->RefreshBladeList(SelectLayAcc);

			break;
		}
		case GfMenuObjEvent_Close::EventType:
		{
			SetCommonFadeOut(SelectLayAcc, GfMenuCommonFadeType_Alpha);

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}

void GfMenuObjBladeBook::PreviewListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc PreviewLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			PreviewLayAcc.SetDisp(false);

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (Event.Param == 1)
			{
				EnableFSInput(FS_INPUT_PREVIEW);

				GfMenuObjOperationInfo::Add(PreviewLayAcc);
				GfMenuObjOperationInfo::SetActionEnable(PreviewLayAcc, ui::InputActionType_Action1, true);
				GfMenuObjOperationInfo::SetActionEnable(PreviewLayAcc, ui::InputActionType_Action2, false);
			}

			break;
		}
		case ui::ObjEvent_InputAction::EventType:
		{
			const ui::ObjEvent_InputAction& Event = InEvent.As<ui::ObjEvent_InputAction>();

			if (Event.Action == ui::InputActionType_Cancel)
			{
				if (This->VoiceHandle)
				{
					GfGameVoice::StopVoice(This->VoiceHandle);

					This->VoiceHandle = GfVoiceHandle();
				}

				DisableFSInput();

				GfMenuObjOperationInfo::Remove(PreviewLayAcc);

				SendEvent(This->RootAcc[LAY_main], GfMenuObjEvent_BladeBookClosePreview());

				GfMenuObjUtil::PlaySeCancel();
			}
			else if (Event.Action == ui::InputActionType_Action1)
			{
				if (This->PreviewZoom < ZOOM_MAX)
				{
					This->PreviewZoom++;

					GfMenuObjOperationInfo::SetActionEnable(PreviewLayAcc, ui::InputActionType_Action1, This->PreviewZoom < ZOOM_MAX);
					GfMenuObjOperationInfo::SetActionEnable(PreviewLayAcc, ui::InputActionType_Action2, true);
					GfMenuObjUtil::PlaySe(GfMenuSeId_ZoomIn);

					This->RefreshPreviewScale(PreviewLayAcc);
				}
				else
				{
					GfMenuObjUtil::PlaySeCancel();
				}
			}
			else if (Event.Action == ui::InputActionType_Action2)
			{
				if (This->PreviewZoom > 0)
				{
					This->PreviewZoom--;

					GfMenuObjOperationInfo::SetActionEnable(PreviewLayAcc, ui::InputActionType_Action1, true);
					GfMenuObjOperationInfo::SetActionEnable(PreviewLayAcc, ui::InputActionType_Action2, This->PreviewZoom > 0);
					GfMenuObjUtil::PlaySe(GfMenuSeId_ZoomOut);

					This->RefreshPreviewScale(PreviewLayAcc);
				}
				else
				{
					GfMenuObjUtil::PlaySeCancel();
				}
			}
			else if (Event.Action == ui::InputActionType_Action3)
			{
				This->PlayVoice(CHR_Bl_MnuVoice1(GfMenuReference::GetBlade(0)));
			}
			else if (Event.Action == ui::InputActionType_Action4)
			{
				This->PlayVoice(CHR_Bl_MnuVoice2(GfMenuReference::GetBlade(0)));
			}
			else if (Event.Action == ui::InputActionType_Action5)
			{
				This->PlayVoice(CHR_Bl_MnuVoice3(GfMenuReference::GetBlade(0)));
			}

			break;
		}
		case ui::ObjEvent_InputPointer::EventType:
		{
			const ui::ObjEvent_InputPointer& Event = InEvent.As<ui::ObjEvent_InputPointer>();

			This->PreviewOffset = mm::Recti16::GetCenter(This->PreviewRect) - Event.Position;

			PreviewLayAcc[IMG_prev_bl_img].SetPositionCenter(This->PreviewStartPos - This->PreviewOffset);
			PreviewLayAcc[IMG_prev_bl_img].SetScale(mm::Vec2(This->PreviewScale));

			break;
		}
		case GfMenuObjEvent_Open::EventType:
		{
			This->PreviewOffset = mm::Vec2i16::Zero;
			This->PreviewZoom = 0;

			PreviewLayAcc[IMG_prev_bl_img].SetPositionCenter(This->PreviewStartPos);
			PreviewLayAcc[IMG_prev_bl_img].SetScale(This->PreviewStartScale);

			This->PreviewRect = This->CalcPreviewRect(PreviewLayAcc, This->PreviewStartScale.Y);

			This->RefreshPreviewScale(PreviewLayAcc);

			PreviewLayAcc[IMG_prev_bl_img].SetPositionCenter(This->PreviewStartPos - This->PreviewOffset);
			PreviewLayAcc[IMG_prev_bl_img].SetScale(mm::Vec2(This->PreviewScale));

			SetCommonFadeIn(PreviewLayAcc, GfMenuCommonFadeType_Alpha, 1);

			break;
		}
		case GfMenuObjEvent_Close::EventType:
		{
			SetCommonFadeOut(PreviewLayAcc, GfMenuCommonFadeType_Alpha);

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}
