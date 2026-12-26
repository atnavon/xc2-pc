#include "InputLayer.h"

#include "IInputSelectChecker.h"
#include "Util.h"

#include "fw/PadManager.h"

ui::InputLayer::InputLayer(ui::ObjHandle InObjHandle, uint32 InPriority, const ui::InputLayerParams& InParams)
	: mm::RefObj(ui::Mem_Proc)
{
	ObjHandle = InObjHandle;
	Priority = InPriority;

	for (const ui::InputButton& Button : InParams.Buttons)
	{
		Buttons.Add(Button);
	}
}

ui::InputLayer::~InputLayer()
{
}

bool ui::InputLayer::Update()
{
	const fw::PadData& PadData = ui::Util::GetPadData();

	for (const ui::InputButton& Button : Buttons)
	{
		if (not Button.bActionEnable)
		{
			continue;
		}

		ml::PadButtonBitmap ButtonBitmap = ui::Util::GetButtonBitmap(Button.Type, false);

		if (PadData.Down.TestAny(ButtonBitmap) or (Button.bRepeat and PadData.Repeat.TestAny(ButtonBitmap)))
		{
			if (Button.Type == ui::InputButtonType_Confirm)
			{
				InputEvent = ui::ObjEvent_InputConfirm(SelectIndex);
			}
			else if (Button.Type == ui::InputButtonType_Cancel)
			{
				InputEvent = ui::ObjEvent_InputCancel(SelectIndex);
			}
			else
			{
				InputEvent = ui::ObjEvent_InputButton(SelectIndex, Button.Type);
			}

			ActionEvent = ui::ObjEvent_InputAction(SelectIndex, Button.ActionType);

			return true;
		}
	}

	return false;
}

void ui::InputLayer::ClearEvents()
{
	InputEvent = ui::ObjEvent();
	ActionEvent = ui::ObjEvent();
	CustomEvent = ui::ObjEvent();
}

void ui::InputLayer::SetupSelect(int32 InIndex, uint32 InCount)
{
	int32 PrevIndex = SelectIndex;

	SelectCount = InCount;

	if (InIndex >= (int32)InCount)
	{
		SelectIndex = 0;
	}
	else
	{
		SelectIndex = InIndex;
	}

	InputEvent = ui::ObjEvent_InputSelect(PrevIndex, SelectIndex, false);
}

void ui::InputLayer::SetSelectChecker(ui::IInputSelectChecker* InSelectChecker)
{
	SelectChecker = InSelectChecker;
}

void ui::InputLayer::ResetSelect()
{
	SelectIndex = NO_INDEX;
}

bool ui::InputLayer::SetSelectIndex(int32 InIndex, bool bInForward)
{
	int32 PrevIndex = SelectIndex;

	if (SelectIndex == InIndex)
	{
		return false;
	}

	if (not bSelectEnable)
	{
		return false;
	}

	SelectIndex = InIndex;

	InputEvent = ui::ObjEvent_InputSelect(PrevIndex, SelectIndex, bInForward);

	return true;
}

void ui::InputLayer::SetActionEnable(ui::InputActionType InActionType, bool bInEnable)
{
	for (ui::InputButton& Button : Buttons)
	{
		if (Button.ActionType == InActionType)
		{
			Button.bActionEnable = bInEnable;

			break;
		}
	}
}

ui::ObjHandle ui::InputLayer::GetObjHandle() const
{
	return ObjHandle;
}

uint32 ui::InputLayer::GetPriority() const
{
	return Priority;
}

bool ui::InputLayer::IsSelectEnabled(int32 InIndex) const
{
	if (SelectChecker)
	{
		return SelectChecker->IInputSelectChecker_IsEnableSelect(ObjHandle, InIndex);
	}

	return true;
}

const ui::ObjEvent& ui::InputLayer::GetInputEvent() const
{
	return InputEvent;
}

const ui::ObjEvent& ui::InputLayer::GetActionEvent() const
{
	return ActionEvent;
}

const ui::ObjEvent& ui::InputLayer::GetCustomEvent() const
{
	return CustomEvent;
}

bool ui::InputLayer::HasEvents() const
{
	return InputEvent or ActionEvent or CustomEvent;
}

const mm::InlineVector<ui::InputButton, ui::InputButtonType_COUNT>& ui::InputLayer::GetButtons() const
{
	return Buttons;
}
