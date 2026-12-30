#include "GfMenuObjOutfit.h"

#include "GfBdat_ITM_Outfit.h"
#include "GfBdat_MNU_Msg_OperationGuide.h"
#include "GfBdat_MSG_menu_operation_guide.h"
#include "GfComAsm.h"
#include "GfComDynamics.h"
#include "GfDataBlade.h"
#include "GfDataDriver.h"
#include "GfDataItem.h"
#include "GfEquipUtil.h"
#include "GfGameUtil.h"
#include "GfItemUtil.h"
#include "GfMenuCommon.h"
#include "GfMenuFullscreen.h"
#include "GfMenuItemList.h"
#include "GfMenuManager.h"
#include "GfMenuModelView.h"
#include "GfMenuObjMainMenu.h"
#include "GfMenuObjOperationInfo.h"
#include "GfMenuObjUtil.h"
#include "GfObj.h"
#include "GfObjUtil.h"
#include "UIO_mnu076_outfit.h"

#include "bdat/Manager.h"
#include "bdat/Sheet.h"

#include "fw/PadManager.h"
#include "fw/RenderParam.h"

#include "ui/ObjAcc.h"
#include "ui/SelectObjList.h"
#include "ui/Str.h"
#include "ui/Util.h"

void GfMenuObjOutfit::SetOutfit(uint32 InCharId, uint32 InItemId)
{
	if (GfDataDriver::IsValidId(InCharId))
	{
		GfEquipUtil::EquipDriverOutfit(InCharId, InItemId);
	}
	else
	{
		GfEquipUtil::EquipBladeOutfit(InCharId, InItemId);
	}
}

uint32 GfMenuObjOutfit::GetOutfit(uint32 InCharId)
{
	if (GfDataDriver::IsValidId(InCharId))
	{
		return GfDataDriver::GetOutfitItemId(InCharId);
	}
	else
	{
		return GfDataBlade::GetOutfitItemId(InCharId);
	}
}

bool GfMenuObjOutfit::HasOutfit(uint32 InCharId)
{
	mm::InlineVector<uint32, 32> ItemIds;

	GetOutfitItems(InCharId, ItemIds);

	return not ItemIds.IsEmpty();
}

void GfMenuObjOutfit::GetOutfitItems(uint32 InCharId, mm::InlineVector<uint32, 32>& OutItemIds)
{
	for (uint32 IterItemId : ITM_Outfit)
	{
		if (ITM_Outfit_Character(IterItemId) == InCharId and GfItemUtil::GetBoxItemCount(IterItemId) != 0)
		{
			OutItemIds.Add(IterItemId);
		}
	}
}

GfMenuObjOutfit::GfMenuObjOutfit(ui::ObjHandle InRootHandle)
	: GfMenuObj(InRootHandle)
	, Sequence(this)
{
}

GfMenuObjOutfit::~GfMenuObjOutfit()
{
}

void GfMenuObjOutfit::Initialize()
{
	PopFSLayerParam(LayerId, CharId);

	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];
	ui::ObjAcc ItemListLayAcc = RootAcc[LAY_outfit];

	CreateListener<MainListener>(this, MainLayAcc);
	CreateListener<ItemListListener>(this, ItemListLayAcc);

	ModelView = mm::New<GfMenuModelView>(MM_TAG_ALLOC(GfMem_Program), MainLayAcc[SCR_mdl_view], 3);

	SetupItemList();
	DisableInput(ItemListLayAcc);

	Sequence.Clear();
	Sequence.Wait(2);
	Sequence.Call(&GfMenuObjOutfit::SeqStart);
	Sequence.Call(&GfMenuObjOutfit::SeqWaitLoading);
	Sequence.Call(&GfMenuObjOutfit::SeqCreateModel);
	Sequence.Call(&GfMenuObjOutfit::SeqWaitLoading);
	Sequence.Call(&GfMenuObjOutfit::SeqOpen);

	GfMenuObj::Initialize();

	GfMenuObjMainMenu::SetCloseKeyEnable(false);
}

void GfMenuObjOutfit::Finalize()
{
	mm::SafeDelete(GfMem_Program, ModelView);

	GfMenuObj::Finalize();
}

void GfMenuObjOutfit::Update()
{
	Sequence.Update();

	if (not ModelView)
	{
		return;
	}

	ModelView->Update();

	UpdateModel();
	UpdateModelYaw();
	UpdateModelDynamics();
}

void GfMenuObjOutfit::SetGuideText(uint16 InGuideId)
{
	ui::ObjAcc GuideTxtAcc = RootAcc[TXT_guide];

	GuideTxtAcc.SetText(ui::Str(menu_operation_guide, MNU_Msg_OperationGuide_name(InGuideId)));
	GuideTxtAcc.SetDisp(true);

	StartControl(GuideTxtAcc, GfMenuControlBuilder()
		.Duration(0.2f)
		.Motion("cmn_fade_motion_lr", "fade_in_l")
		.StartDefault());
}

void GfMenuObjOutfit::SetupItemList()
{
	ui::ObjAcc ItemListLayAcc = RootAcc[LAY_outfit];

	ItemObjList <<= ui::SelectObjList::Create(MM_TAG_CALL(), GfMem_Program);
	ItemObjList->PickupObj(ItemListLayAcc, LAY_outfit_base$);

	ui::ControlCursorSelectParams CursorParams;

	CursorParams.Type = ui::ControlCursorSelectType_Center;
	CursorParams.bDockAbsolute = true;

	ItemCursor <<= ui::ControlCursorSelect::Create(MM_TAG_CALL(), ItemListLayAcc[IMG_outfit_cursor], CursorParams, ItemObjList);

	ui::ListInfoParams ItemListParams;

	ItemListParams.PageRowSize = ItemObjList->GetSize();
	ItemListParams.bPageScroll = true;

	ItemList <<= GfMenuItemList::Create(MM_TAG_CALL());
	ItemList->Initialize(GfMem_Program, ItemListParams);
	ItemList->AddContents(GfMenuItemInfo());

	mm::InlineVector<uint32, 32> ItemIds;

	GetOutfitItems(CharId, ItemIds);

	uint32 OutfitItemId = GetOutfit(CharId);
	uint32 SelectIndex = 0;

	for (uint32 ItemId : ItemIds)
	{
		if (ItemId == OutfitItemId)
		{
			SelectIndex = ItemList->GetSize();
		}

		ItemList->AddContents(GfMenuItemInfo(GfDataItem::GetItemType(ItemId), ItemId, 1));
	}

	ItemList->SetIndex(SelectIndex);

	GfMenuObjUtil::CreateScrollbarPlugin(ItemListLayAcc[IMG_outfit_scroll_bar], ItemList, IMG_outfit_scroll_base, true);
}

void GfMenuObjOutfit::RefreshItemList()
{
	const bdat::Sheet* TextSheet = bdat::Manager::GetSheet("menu_outfit_ms");
	ui::ObjAcc ItemListLayAcc = RootAcc[LAY_outfit];
	uint32 OutfitItemId = GetOutfit(CharId);

	for (uint32 i = 0; i < ItemObjList->GetSize(); ++i)
	{
		bool bValid = ItemList->GetIndexInPage(i) < ItemList->GetSize();

		ItemListLayAcc[LAY_outfit_item$(i)].SetDisp(bValid);

		if (bValid)
		{
			uint32 ItemId = ItemList->GetId(i, true);
			ui::ObjAcc NameTxtAcc = ItemListLayAcc[TXT_outfit_item_name$(i)];

			if (ItemId)
			{
				NameTxtAcc.SetText(GfDataItem::GetName(ItemId));
			}
			else
			{
				NameTxtAcc.SetText(ui::Str(TextSheet, GfMenuOutfitMsgId_Default));
			}

			if (ItemId == OutfitItemId)
			{
				NameTxtAcc.SetColor("txt_disable");
			}
			else
			{
				NameTxtAcc.LoadDefaultColor();
			}
		}
	}
}

void GfMenuObjOutfit::RefreshModel()
{
	const char* NewModelResource = GetModelResource(ItemList->GetSelectId());

	if (NewModelResource == ModelResource)
	{
		return;
	}

	if (LoadingObjHandle)
	{
		ModelView->DeleteObj(LoadingObjHandle);
	}

	ModelResource = NewModelResource;

	if (GfDataDriver::IsValidId(CharId))
	{
		LoadingObjHandle = ModelView->AddDriver(CharId, fw::Transform::Identity, ModelResource, true);
	}
	else
	{
		LoadingObjHandle = ModelView->AddBlade(CharId, fw::Transform::Identity, ModelResource);
	}
}

void GfMenuObjOutfit::UpdateModel()
{
	if (not LoadingObjHandle or not GfObjUtil::IsUpdate(LoadingObjHandle))
	{
		return;
	}

	float LocalTime = 0.0f;

	if (GfObj* Obj = GfObjUtil::GetObj(ModelObjHandle))
	{
		if (GfComAsm* AsmComponent = Obj->GetAsmComponent())
		{
			LocalTime = AsmComponent->GetLocalTime();
		}

		ModelView->DeleteObj(ModelObjHandle);
	}

	ModelObjHandle = LoadingObjHandle;
	LoadingObjHandle = GfObjHandle();

	if (GfComAsm* AsmComponent = GfObjUtil::GetObj(ModelObjHandle)->GetAsmComponent())
	{
		AsmComponent->SetState("S_idle");
		AsmComponent->SetLocalTime(LocalTime);
	}

	ResetDynamicsFrameCounter = 2;
}

void GfMenuObjOutfit::UpdateModelYaw()
{
	if (not GfObjUtil::IsUpdate(ModelObjHandle))
	{
		return;
	}

	ModelYaw = mm::Math::NormalizeRotation(ModelYaw + (ui::Util::GetPadData().ARX * MM_PI * GfMenuManager::GetUpdateDeltaTime()), 0.0f);

	GfMenuModelView::GetTransformLocal(ModelObjHandle).Rotation = mm::Quat::Yaw(ModelYaw);
}

void GfMenuObjOutfit::UpdateModelDynamics()
{
	if (ResetDynamicsFrameCounter == 0)
	{
		return;
	}

	ResetDynamicsFrameCounter--;

	if (GfObj* Obj = GfObjUtil::GetObj(ModelObjHandle))
	{
		if (GfComDynamics* DynamicsComponent = Obj->GetDynamicsComponent())
		{
			DynamicsComponent->Reset();
			DynamicsComponent->ResetMovement();
		}
	}
}

const char* GfMenuObjOutfit::GetModelResource(uint32 InItemId) const
{
	if (InItemId)
	{
		return ITM_Outfit_Model(InItemId);
	}

	if (GfDataDriver::IsValidId(CharId))
	{
		return GfGameUtil::GetDriverDefaultModel(CharId);
	}
	else
	{
		return GfGameUtil::GetBladeDefaultModel(CharId);
	}
}

bool GfMenuObjOutfit::SeqStart()
{
	return not fw::RenderParam::IsSeamMapRead();
}

bool GfMenuObjOutfit::SeqWaitLoading()
{
	return not ModelView->IsLoading();
}

bool GfMenuObjOutfit::SeqCreateModel()
{
	RefreshModel();

	return true;
}

bool GfMenuObjOutfit::SeqOpen()
{
	StartControl(RootAcc[LAY_main], GfMenuControlBuilder()
		.Duration(0.25f)
		.FadeIn());

	SendEvent(RootAcc[LAY_outfit], GfMenuObjEvent_Open());

	ModelView->PlayEffect(8, "bc_30_000", GfObjHandle());

	return true;
}

void GfMenuObjOutfit::MainListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc MainLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			GfMenuObjOperationInfo::SetGuideDisp(false);

			MainLayAcc.SetDisp(false);

			break;
		}
		case ui::ObjEvent_Terminate::EventType:
		{
			StartControl(MainLayAcc, GfMenuControlBuilder()
				.Duration(0.5f)
				.FadeOut()
				.EndTerm());

			GfMenuObjOperationInfo::SetGuideDisp(true);
			GfMenuObjMainMenu::SetCloseKeyEnable(true);
			GfMenuObjMainMenu::DispCloseButton();

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}

void GfMenuObjOutfit::ItemListListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc ItemListLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			ItemListLayAcc.SetDisp(false);

			break;
		}
		case ui::ObjEvent_ControlEnd::EventType:
		{
			const ui::ObjEvent_ControlEnd& Event = InEvent.As<ui::ObjEvent_ControlEnd>();

			if (Event.Param == 1)
			{
				EnableInput(ItemListLayAcc);

				GfMenuObjOperationInfo::Add(ItemListLayAcc, This->RootAcc[LAY_turn]);
			}

			break;
		}
		case ui::ObjEvent_InputSelect::EventType:
		{
			const ui::ObjEvent_InputSelect& Event = InEvent.As<ui::ObjEvent_InputSelect>();

			This->ItemList->SetIndex(Event.Index);
			This->ItemObjList->SetIndex(This->ItemList->GetIndex(true));
			This->RefreshItemList();
			This->RefreshModel();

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
				SetOutfit(This->CharId, This->ItemList->GetSelectId());

				This->RefreshItemList();

				GfMenuObjUtil::PlaySe(GfMenuSeId_EquipAccessory);
			}
			else if (Event.Action == ui::InputActionType_Cancel)
			{
				DisableInput(ItemListLayAcc);

				GfMenuObjOperationInfo::Remove(ItemListLayAcc, This->RootAcc[LAY_turn]);

				ReturnFSLayer(This->RootAcc, GfMenuFullscreen::GetLayerIndex(This->LayerId));

				GfMenuObjUtil::PlaySeCancel();
			}

			break;
		}
		case GfMenuObjEvent_Open::EventType:
		{
			This->RefreshItemList();
			This->SetGuideText(GfMenuOperationGuideId_OutfitSelect);

			ResetInputSelect(ItemListLayAcc);
			SetupInputSelect(ItemListLayAcc, This->ItemList);
			StartControl(ItemListLayAcc, GfMenuControlBuilder()
				.Duration(0.5f)
				.FadeIn()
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
