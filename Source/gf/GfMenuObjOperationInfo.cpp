#include "GfMenuObjOperationInfo.h"

#include "GfBdat_MNU_KeyOrder.h"
#include "GfBdat_MNU_Msg_OperationGuide.h"
#include "GfBdat_MSG_menu_operation_guide.h"
#include "GfBdat_MSG_menu_operation_info_ms.h"
#include "GfDataMenu.h"
#include "GfMenuObjMainMenu.h"
#include "GfMenuObjUtil.h"
#include "UIO_mnu051_operation_info.h"

#include "bdat/Sheet.h"

#include "ui/InputLayer.h"
#include "ui/InputManager.h"
#include "ui/InputPad.h"
#include "ui/InputPointer.h"
#include "ui/Obj.h"
#include "ui/ObjAcc.h"
#include "ui/ObjPluginDock.h"
#include "ui/Str.h"
#include "ui/Util.h"

static constexpr uint32 CHANGE_MODE_TEXT_ID = 133;

void GfMenuObjOperationInfo::Open(ui::ObjHandle InObjHandle1, ui::ObjHandle InObjHandle2, ui::ObjHandle InObjHandle3, ui::ObjHandle InObjHandle4)
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_OperationInfo));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc, GfMenuObjEvent_OperationInfoOpen(InObjHandle1, InObjHandle2, InObjHandle3, InObjHandle4));
}

void GfMenuObjOperationInfo::Close()
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_OperationInfo));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc, GfMenuObjEvent_Close());
}

void GfMenuObjOperationInfo::Add(ui::ObjHandle InObjHandle1, ui::ObjHandle InObjHandle2, ui::ObjHandle InObjHandle3, ui::ObjHandle InObjHandle4)
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_OperationInfo));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc, GfMenuObjEvent_OperationInfoAdd(InObjHandle1, InObjHandle2, InObjHandle3, InObjHandle4));
}

void GfMenuObjOperationInfo::Remove(ui::ObjHandle InObjHandle1, ui::ObjHandle InObjHandle2, ui::ObjHandle InObjHandle3, ui::ObjHandle InObjHandle4)
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_OperationInfo));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc, GfMenuObjEvent_OperationInfoRemove(InObjHandle1, InObjHandle2, InObjHandle3, InObjHandle4));
}

void GfMenuObjOperationInfo::SetDisp(bool bInEnable)
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_OperationInfo));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	MainLayAcc.SetDisp(bInEnable);
}

void GfMenuObjOperationInfo::SetGuideDisp(bool bInEnable)
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_OperationInfo));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc, GfMenuObjEvent_OperationInfoGuideDisp(bInEnable));
}

void GfMenuObjOperationInfo::SetGuideText(uint16 InGuideId, GfMenuOperationInfoGuideType InType)
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_OperationInfo));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc, GfMenuObjEvent_OperationInfoGuideText(InGuideId, InType));
}

void GfMenuObjOperationInfo::SetActionText(ui::ObjHandle InObjHandle, ui::InputActionType InActionType, uint32 InTextIndex)
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_OperationInfo));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc, GfMenuObjEvent_OperationInfoChangeText(InObjHandle, InActionType, InTextIndex));
}

void GfMenuObjOperationInfo::SetActionEnable(ui::ObjHandle InObjHandle, ui::InputActionType InActionType, bool bInEnable)
{
	ui::ObjAcc MainLayAcc(GetAttachedObj(GfMenuCallContextType_OperationInfo));

	if (MainLayAcc.IsTerm())
	{
		return;
	}

	SendEvent(MainLayAcc, GfMenuObjEvent_OperationInfoActionEnable(InObjHandle, InActionType, bInEnable));
}

GfMenuObjOperationInfo::GfMenuObjOperationInfo(ui::ObjHandle InRootHandle)
	: GfMenuObj(InRootHandle)
{
}

GfMenuObjOperationInfo::~GfMenuObjOperationInfo()
{
}

void GfMenuObjOperationInfo::Initialize()
{
	ui::ObjAcc MainLayAcc = RootAcc[LAY_main];

	CreateListener<MainListener>(this, MainLayAcc);
	AttachExternalCall(GfMenuCallContextType_OperationInfo, MainLayAcc);

	GfMenuObj::Initialize();
}

void GfMenuObjOperationInfo::CreateIconTable(ui::ObjHandle InMainObjHandle)
{
	ui::ObjAcc MainLayAcc(InMainObjHandle);
	ui::ObjAcc MoveLayAcc = MainLayAcc[LAY_move];
	ui::ObjAcc DockToObjAcc = MainLayAcc[IMG_bg];

	for (uint32 i = 0; i < ICON_MAX; ++i)
	{
		ui::ObjAcc ItemLayAcc(MoveLayAcc.DuplicateChild(LAY_item));

		if (not ItemLayAcc)
		{
			break;
		}

		ui::ObjPluginDock* DockPlugin = ui::ObjPluginDock::Create(ItemLayAcc);

		DockPlugin->SetTargetObj(DockToObjAcc);
		DockPlugin->SetOffset(mm::Vec2i16(-24, 0));

		if (i == 0)
		{
			DockPlugin->SetDockMode(ui::ObjDockMode_Right);
			DockPlugin->SetInner(true);
		}
		else
		{
			DockPlugin->SetDockMode(ui::ObjDockMode_Left);
			DockPlugin->SetInner(false);
		}

		GfMenuOperationInfoIcon& IconInfo = IconTable.Add();

		IconInfo.ObjHandle = ItemLayAcc;

		DockToObjAcc = ItemLayAcc;
		ItemLayAcc.SetDisp(false);
	}
}

void GfMenuObjOperationInfo::SetupList(ui::ObjAcc InMainLayAcc)
{
	uint32 IconCount = 0;

	for (uint32 i = 0; i < InputTable.GetSize(); ++i)
	{
		SetupList(InMainLayAcc, i, IconCount);
	}

	for (uint32 i = IconCount; i < IconTable.GetSize(); ++i)
	{
		GfMenuOperationInfoIcon& IconInfo = IconTable[i];

		if (ui::ObjAcc IconLayAcc = ui::ObjAcc(IconInfo.ObjHandle))
		{
			IconInfo.bEnable = false;
			IconLayAcc.SetDisp(false);
		}
	}

	for (uint32 i = 0; i < IconTable.GetSize() - 1; ++i)
	{
		GfMenuOperationInfoIcon& IconInfo = IconTable[i];

		if (not IconInfo.bEnable)
		{
			continue;
		}

		uint32 BestIconIndex = i;
		uint16 BestPriority = IconInfo.Priority;

		for (uint32 j = i + 1; j < IconTable.GetSize(); ++j)
		{
			GfMenuOperationInfoIcon& IterIconInfo = IconTable[j];

			if (IterIconInfo.bEnable and IterIconInfo.Priority > BestPriority)
			{
				BestPriority = IterIconInfo.Priority;
				BestIconIndex = j;
			}
		}

		if (BestIconIndex != i)
		{
			GfMenuOperationInfoIcon& BestIconInfo = IconTable[BestIconIndex];

			mm::Swap(IconInfo.Priority, BestIconInfo.Priority);
			mm::Swap(IconInfo.IconId, BestIconInfo.IconId);
			mm::Swap(IconInfo.TextId, BestIconInfo.TextId);
		}
	}

	for (uint32 i = 0; i < IconTable.GetSize(); ++i)
	{
		GfMenuOperationInfoIcon& IconInfo = IconTable[i];

		if (not IconInfo.bEnable)
		{
			continue;
		}

		ui::ObjAcc IconLayAcc(IconInfo.ObjHandle);

		if (IconLayAcc)
		{
			IconLayAcc.SetDisp(true);
			IconLayAcc[TXT_operation].SetText(ui::Str(menu_operation_info_ms, IconInfo.TextId));
			IconLayAcc[IMG_button_icon].SetImageIndex(GfDataMenu::GetIconImageIndex(IconInfo.IconId));
		}
	}
}

void GfMenuObjOperationInfo::SetupList(ui::ObjAcc InMainLayAcc, uint32 InInputTableIndex, uint32& InOutIconTableIndex)
{
	if (not InMainLayAcc)
	{
		return;
	}

	GfMenuOperationInfoInput& InputInfo = InputTable[InInputTableIndex];

	if (not InputInfo.ObjHandle)
	{
		return;
	}

	if (not ui::Util::IsValidObj(InputInfo.ObjHandle))
	{
		return;
	}

	ui::InputHandle InputHandle = ui::InputManager::Get().SearchInputHandle(InputInfo.ObjHandle);

	if (not InputHandle)
	{
		return;
	}

	ui::InputLayer* InputLayer = ui::InputManager::Get().GetInputLayer(InputHandle);
	uint8 KeySort = 0;
	ui::InputPad* InputPad = mm::RTTI::Cast<ui::InputPad>(InputLayer);
	ui::InputPointer* InputPointer = mm::RTTI::Cast<ui::InputPointer>(InputLayer);

	if (InputPad)
	{
		KeySort = InputPad->GetKeySort();
	}
	else if (InputPointer)
	{
		KeySort = InputPointer->GetKeySort();
	}

	for (const ui::InputButton& Button : InputLayer->GetButtons())
	{
		if (Button.bActionEnable)
		{
			uint32 TextId = Button.TextIds[0];

			for (const GfMenuOperationInfoAction& ActionInfo : InputInfo.ActionInfos)
			{
				if (ActionInfo.Type == Button.ActionType)
				{
					if (ActionInfo.TextIndex < mm::CountOf(Button.TextIds))
					{
						TextId = Button.TextIds[ActionInfo.TextIndex];

						break;
					}
					else if (mm::OneOf(ActionInfo.TextIndex, 5, 6))
					{
						TextId = CHANGE_MODE_TEXT_ID;

						break;
					}
				}
			}

			if (TextId and menu_operation_info_ms_name(TextId))
			{
				uint16 IconId = GfMenuObjUtil::GetButtonIconId(ui::Util::GetButtonBitmap(Button.Type, false));

				if (SetupIconTable(InOutIconTableIndex, IconId, TextId, KeySort))
				{
					InOutIconTableIndex++;
				}
			}
		}
	}

	if (InputPad)
	{
		if (uint32 SelectTextId = InputPad->GetSelectTextId())
		{
			uint16 IconId = 0;
			ui::ObjAcc ObjAcc(InputInfo.ObjHandle);

			if (mm::String::Equals(ObjAcc.GetName(), "LAY_parts_window"))
			{
				IconId = GfMenuObjUtil::GetPadSelectIconId(ui::PadSelectType_LeftRightLineUpDown);
			}
			else
			{
				IconId = GfMenuObjUtil::GetPadSelectIconId(InputPad->GetSelectType());
			}

			if (SetupIconTable(InOutIconTableIndex, IconId, SelectTextId, KeySort))
			{
				InOutIconTableIndex++;
			}
		}
	}
	else if (InputPointer)
	{
		if (uint32 SelectTextId = InputPointer->GetSelectTextId())
		{
			uint32 IconId = GfMenuObjUtil::GetPointerSelectIconId();

			if (SetupIconTable(InOutIconTableIndex, IconId, SelectTextId, KeySort))
			{
				InOutIconTableIndex++;
			}
		}
	}
}

bool GfMenuObjOperationInfo::SetupIconTable(uint32 InIconTableIndex, uint16 InIconId, uint32 InTextId, uint8 InKeySort)
{
	if (InIconTableIndex >= IconTable.GetSize())
	{
		return false;
	}

	for (uint32 i = 0; i < InIconTableIndex; ++i)
	{
		const GfMenuOperationInfoIcon& IconInfo = IconTable[i];

		if (IconInfo.bEnable and IconInfo.IconId == InIconId)
		{
			return false;
		}
	}

	GfMenuOperationInfoIcon& IconInfo = IconTable[InIconTableIndex];

	IconInfo.IconId = InIconId;
	IconInfo.TextId = InTextId;
	IconInfo.Priority = 0;

	for (uint32 IterKeyOrderId : MNU_KeyOrder)
	{
		if (MNU_KeyOrder_key(IterKeyOrderId) == InIconId)
		{
			if (InKeySort)
			{
				IconInfo.Priority = MNU_KeyOrder_order2(IterKeyOrderId);
			}
			else
			{
				IconInfo.Priority = MNU_KeyOrder_order(IterKeyOrderId);
			}
		}
	}

	IconInfo.bEnable = true;

	return true;
}

void GfMenuObjOperationInfo::AddList(ui::ObjAcc InMainLayAcc, ui::ObjHandle(&InInputObjHandles)[4])
{
	for (uint32 i = 0; i < 4; ++i)
	{
		ui::ObjHandle InputObjHandle = InInputObjHandles[i];

		if (not InputObjHandle)
		{
			continue;
		}

		bool bDuplicate = false;

		for (const GfMenuOperationInfoInput& InputInfo : InputTable)
		{
			if (InputInfo.ObjHandle == InputObjHandle)
			{
				bDuplicate = true;

				break;
			}
		}

		if (not bDuplicate)
		{
			GfMenuOperationInfoInput& InputInfo = InputTable.Add();

			InputInfo.ObjHandle = InputObjHandle;
		}
	}

	SetupList(InMainLayAcc);

	StartControl(InMainLayAcc[LAY_move], GfMenuControlBuilder()
		.Duration(0.4f)
		.Motion("cmn_fade_motion_lr", "fade_in_l")
		.StartDefault()
		.EndDefault());
}

void GfMenuObjOperationInfo::RemoveList(ui::ObjAcc InMainLayAcc, ui::ObjHandle(&InInputObjHandles)[4])
{
	for (uint32 i = 0; i < 4; ++i)
	{
		ui::ObjHandle InputObjHandle = InInputObjHandles[i];

		if (not InputObjHandle)
		{
			continue;
		}

		for (auto Iter = InputTable.Iter(); Iter; ++Iter)
		{
			const GfMenuOperationInfoInput& InputInfo = *Iter;

			if (InputInfo.ObjHandle == InputObjHandle)
			{
				Iter.RemoveCurrent();

				break;
			}
		}
	}

	SetupList(InMainLayAcc);
}

bool GfMenuObjOperationInfo::AddAction(ui::ObjHandle InObjHandle, ui::InputActionType InActionType, uint32 InTextIndex)
{
	for (GfMenuOperationInfoInput& InputInfo : InputTable)
	{
		if (InputInfo.ObjHandle == InObjHandle)
		{
			for (GfMenuOperationInfoAction& ActionInfo : InputInfo.ActionInfos)
			{
				if (ActionInfo.Type == InActionType)
				{
					if (ActionInfo.TextIndex == InTextIndex)
					{
						return false;
					}
					else
					{
						ActionInfo.TextIndex = InTextIndex;

						return true;
					}
				}
			}

			GfMenuOperationInfoAction& ActionInfo = InputInfo.ActionInfos.Add();

			ActionInfo.Type = InActionType;
			ActionInfo.TextIndex = InTextIndex;

			return true;
		}
	}

	return false;
}

bool GfMenuObjOperationInfo::RemoveAction(ui::ObjHandle InObjHandle, ui::InputActionType InActionType)
{
	for (GfMenuOperationInfoInput& InputInfo : InputTable)
	{
		if (InputInfo.ObjHandle == InObjHandle)
		{
			for (auto Iter = InputInfo.ActionInfos.Iter(); Iter; ++Iter)
			{
				const GfMenuOperationInfoAction& ActionInfo = *Iter;

				if (ActionInfo.Type == InActionType)
				{
					Iter.RemoveCurrent();

					return true;
				}
			}

			break;
		}
	}

	return false;
}

void GfMenuObjOperationInfo::MainListener::ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle)
{
	ui::ObjAcc MainLayAcc(InObjHandle);

	switch (InEvent.Type)
	{
		case ui::ObjEvent_Initialize::EventType:
		{
			MainLayAcc.SetDisp(false);

			This->CreateIconTable(MainLayAcc);

			break;
		}
		case GfMenuObjEvent_OperationInfoOpen::EventType:
		{
			const GfMenuObjEvent_OperationInfoOpen& Event = InEvent.As<GfMenuObjEvent_OperationInfoOpen>();

			MainLayAcc[LAY_guide].SetDisp(true);
			MainLayAcc.SetDisp(true);

			This->InputTable.Clear();

			ui::ObjHandle ObjHandles[] =
			{
				Event.ObjHandle1,
				Event.ObjHandle2,
				Event.ObjHandle3,
				Event.ObjHandle4,
			};

			This->AddList(MainLayAcc, ObjHandles);

			break;
		}
		case GfMenuObjEvent_Close::EventType:
		{
			MainLayAcc.SetDisp(false);

			break;
		}
		case GfMenuObjEvent_OperationInfoGuideText::EventType:
		{
			const GfMenuObjEvent_OperationInfoGuideText& Event = InEvent.As<GfMenuObjEvent_OperationInfoGuideText>();

			if (Event.GuideType == GfMenuOperationInfoGuideType_MainMenu)
			{
				MainLayAcc[LAY_guide_up].SetDisp(false);
				MainLayAcc[LAY_guide_down].SetDisp(false);

				GfMenuObjMainMenu::SetGuideText(Event.GuideId);
			}
			else
			{
				ui::Str TextStr;

				if (Event.GuideId)
				{
					TextStr.InitializeBdat(menu_operation_guide, MNU_Msg_OperationGuide_name(Event.GuideId));
				}
				else
				{
					TextStr.InitializeReference(" ");
				}

				MainLayAcc[LAY_guide_up].SetDisp(Event.GuideType == GfMenuOperationInfoGuideType_Top);
				MainLayAcc[LAY_guide_down].SetDisp(Event.GuideType == GfMenuOperationInfoGuideType_Bottom);

				ui::ObjAcc GuideTxtAcc = MainLayAcc[Event.GuideType == GfMenuOperationInfoGuideType_Bottom ? TXT_guide : TXT_guide_up];

				GuideTxtAcc.SetText(TextStr);

				StartControl(GuideTxtAcc, GfMenuControlBuilder()
					.Duration(0.2f)
					.Motion("cmn_fade_motion_lr", "fade_in_l")
					.StartDefault()
					.EndDefault());
			}

			break;
		}
		case GfMenuObjEvent_OperationInfoAdd::EventType:
		{
			const GfMenuObjEvent_OperationInfoAdd& Event = InEvent.As<GfMenuObjEvent_OperationInfoAdd>();

			ui::ObjHandle ObjHandles[] =
			{
				Event.ObjHandle1,
				Event.ObjHandle2,
				Event.ObjHandle3,
				Event.ObjHandle4,
			};

			This->AddList(MainLayAcc, ObjHandles);

			break;
		}
		case GfMenuObjEvent_OperationInfoRemove::EventType:
		{
			const GfMenuObjEvent_OperationInfoRemove& Event = InEvent.As<GfMenuObjEvent_OperationInfoRemove>();

			ui::ObjHandle ObjHandles[] =
			{
				Event.ObjHandle1,
				Event.ObjHandle2,
				Event.ObjHandle3,
				Event.ObjHandle4,
			};

			This->RemoveList(MainLayAcc, ObjHandles);

			break;
		}
		case GfMenuObjEvent_OperationInfoChangeText::EventType:
		{
			const GfMenuObjEvent_OperationInfoChangeText& Event = InEvent.As<GfMenuObjEvent_OperationInfoChangeText>();

			if (Event.ObjHandle)
			{
				if (This->AddAction(Event.ObjHandle, Event.ActionType, Event.TextIndex))
				{
					This->SetupList(MainLayAcc);
				}
			}

			break;
		}
		case GfMenuObjEvent_OperationInfoActionEnable::EventType:
		{
			const GfMenuObjEvent_OperationInfoActionEnable& Event = InEvent.As<GfMenuObjEvent_OperationInfoActionEnable>();

			if (Event.ObjHandle)
			{
				SetInputActionEnable(Event.ObjHandle, Event.ActionType, Event.bEnable);

				if (Event.bEnable)
				{
					This->AddAction(Event.ObjHandle, Event.ActionType, 0);
				}
				else
				{
					This->RemoveAction(Event.ObjHandle, Event.ActionType);
				}

				This->SetupList(MainLayAcc);
			}

			break;
		}
		case GfMenuObjEvent_OperationInfoGuideDisp::EventType:
		{
			const GfMenuObjEvent_OperationInfoGuideDisp& Event = InEvent.As<GfMenuObjEvent_OperationInfoGuideDisp>();

			MainLayAcc[LAY_guide].SetDisp(Event.bEnable);

			break;
		}
		default:
		{
			GfMenuObjListener::ReceiveEvent(InEvent, InObjHandle);

			break;
		}
	}
}
