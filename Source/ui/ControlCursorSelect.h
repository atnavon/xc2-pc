#pragma once

#include "ui.h"

#include "ControlObj.h"
#include "ControlSimple.h"

MM_NAMESPACE(ui)

UI_EVENT3(ObjEvent_ControlCursorSelectMoveStart, 18, uint16, ControlId, int16, Index, int16, PrevIndex);
UI_EVENT2(ObjEvent_ControlCursorSelectMoveEnd, 19, uint16, ControlId, int16, Index);

enum ControlCursorSelectType : uint32
{
	ControlCursorSelectType_Center,
	ControlCursorSelectType_Left,
	ControlCursorSelectType_Right,
	ControlCursorSelectType_Bottom,
	ControlCursorSelectType_Top,
	ControlCursorSelectType_Fit,
};

struct ControlCursorSelectParams
{
	float MoveDuration = 0.0f;
	ui::CurveType MoveCurveType = ui::CurveType_Linear;
	const char* MoveAnimationName = nullptr;
	const char* IdleAnimationName = nullptr;
	ui::ControlCursorSelectType Type = ui::ControlCursorSelectType_Center;
	bool bDockAbsolute = false;
	bool bNoMoveX = false;
	bool bNoMoveY = false;
	mm::Vec2i16 Offset = mm::Vec2i16::Zero;
};

class ControlCursorSelect : public ui::ControlObj
{
public:
	static ui::ControlCursorSelect* Create(const mm::CallInfo& InCallInfo, ui::ObjHandle InObjHandle, const ui::ControlCursorSelectParams& InParams, ui::SelectObjList* InObjList);

	explicit ControlCursorSelect(ui::ObjHandle InObjHandle);
	virtual ~ControlCursorSelect() override;
	virtual void Update(float InDeltaTime) override;
	bool InputChange(int32 InIndex);
	void Open(int32 InIndex);
	void SetIndex(int32 InIndex);
	void UpdateSelect(bool bInMove);
	void UpdateFit(ui::ObjAcc InCursorObjAcc, ui::ObjAcc InSelectObjAcc);
	void SetDisp(bool bInEnable);
	void SetAlpha(float InAlpha);
	ui::SelectObjList* GetSelectObjList();

private:
	mm::Ref<ui::SelectObjList> SelectObjList;
	int32 SelectIndex = 0;
	bool bDisp = true;
	mm::Vec2i16 CursorPos = mm::Vec2i16::Zero;
	ui::ControlSimple<2> CursorPosControl;
	ui::ControlCursorSelectParams Params;
};

MM_NAMESPACE_END()
