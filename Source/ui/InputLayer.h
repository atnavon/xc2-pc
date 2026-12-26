#pragma once

#include "ui.h"

#include "ObjEventListener.h"

#include "mm/InlineVector.h"
#include "mm/RefObj.h"
#include "mm/RTTI.h"

MM_NAMESPACE(ui)

enum InputType : uint8
{
	InputType_None,
	InputType_Pad,
	InputType_DEPRECATED_Wheel,
	InputType_Pointer,
};

enum InputButtonType : uint8
{
	InputButtonType_None,
	InputButtonType_Confirm,
	InputButtonType_Cancel,
	InputButtonType_A,
	InputButtonType_B,
	InputButtonType_X,
	InputButtonType_Y,
	InputButtonType_Up,
	InputButtonType_Down,
	InputButtonType_Right,
	InputButtonType_Left,
	InputButtonType_L1,
	InputButtonType_L2,
	InputButtonType_L3,
	InputButtonType_R1,
	InputButtonType_R2,
	InputButtonType_R3,
	InputButtonType_Start,
	InputButtonType_Select,
	InputButtonType_LThumbDown,
	InputButtonType_LThumbUp,
	InputButtonType_LThumbRight,
	InputButtonType_LThumbLeft,
	InputButtonType_RThumbDown,
	InputButtonType_RThumbUp,
	InputButtonType_RThumbRight,
	InputButtonType_RThumbLeft,
	InputButtonType_COUNT,
};

enum InputActionType : uint8
{
	InputActionType_Confirm = 1,
	InputActionType_Cancel = 2,
	InputActionType_Close = 3,
	InputActionType_Action1 = 9,
	InputActionType_Action2 = 10,
	InputActionType_Action3 = 11,
	InputActionType_Action4 = 12,
	InputActionType_Action5 = 13,
	InputActionType_Action6 = 14,
	InputActionType_Start = 15,
	InputActionType_Select = 16,
	InputActionType_Sort = 17,
	InputActionType_ToggleStatus = 18,
};

enum InputLimitType : uint8
{
	InputLimitType_None,
	InputLimitType_Max,
	InputLimitType_Min,
	InputLimitType_ColumnMax,
	InputLimitType_ColumnMin,
	InputLimitType_RowMax,
	InputLimitType_RowMin,
};

struct InputButton
{
	ui::InputButtonType Type;
	ui::InputActionType ActionType;
	uint16 TextIds[5];
	bool bRepeat;
	bool bActionEnable;
};

struct InputLayerParams
{
	mm::InlineVector<ui::InputButton, ui::InputButtonType_COUNT> Buttons;
};

class InputLayer : public mm::RefObj
{
public:
	MM_RTTI(ui::InputLayer);

	explicit InputLayer(ui::ObjHandle InObjHandle, uint32 InPriority, const ui::InputLayerParams& InParams);
	virtual ~InputLayer() override;
	virtual bool Update();
	void ClearEvents();
	void SetupSelect(int32 InIndex, uint32 InCount);
	void SetSelectChecker(ui::IInputSelectChecker* InSelectChecker);
	void ResetSelect();
	bool SetSelectIndex(int32 InIndex, bool bInForward);
	void SetActionEnable(ui::InputActionType InActionType, bool bInEnable);
	ui::ObjHandle GetObjHandle() const;
	uint32 GetPriority() const;
	bool IsSelectEnabled(int32 InIndex) const;
	const ui::ObjEvent& GetInputEvent() const;
	const ui::ObjEvent& GetActionEvent() const;
	const ui::ObjEvent& GetCustomEvent() const;
	bool HasEvents() const;
	const mm::InlineVector<ui::InputButton, ui::InputButtonType_COUNT>& GetButtons() const;

protected:
	ui::ObjHandle ObjHandle;
	uint32 Priority = 0;
	int32 SelectCount = 0;
	int32 SelectIndex = NO_INDEX;
	bool bSelectEnable = true;
	ui::ObjEvent InputEvent;
	ui::ObjEvent ActionEvent;
	ui::ObjEvent CustomEvent;
	mm::InlineVector<ui::InputButton, ui::InputButtonType_COUNT> Buttons;
	ui::IInputSelectChecker* SelectChecker = nullptr;
};

MM_NAMESPACE_END()
