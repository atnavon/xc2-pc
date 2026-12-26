#pragma once

#include "ui.h"

#include "ControlObj.h"
#include "ControlSimple.h"

MM_NAMESPACE(ui)

UI_EVENT4(ObjEvent_ControlRevolveSelectRollStart, 14, uint16, ControlId, float, Duration, float, TargetAngle, float, AngleDelta);
UI_EVENT1(ObjEvent_ControlRevolveSelectRollEnd, 15, uint16, ControlId);
UI_EVENT4(ObjEvent_ControlRevolveSelectMoveStart, 16, uint16, ControlId, float, Duration, mm::Vec2i16, Position, mm::Vec2i16, TargetPosition);
UI_EVENT1(ObjEvent_ControlRevolveSelectMoveEnd, 17, uint16, ControlId);

enum ControlRevolveSelectType : uint8
{
	ControlRevolveSelectType_Circular,
	ControlRevolveSelectType_Vertical,
	ControlRevolveSelectType_Horizontal,
};

struct ControlRevolveSelectParams
{
	ui::ControlRevolveSelectType Type = ui::ControlRevolveSelectType_Circular;
	uint32 AngleRange = 0;
	uint32 StartAngle = 0;
	uint32 Radius = 0;
	int32 DepthOffset = 0;
	int32 PriorityOffset = 0;
	bool bClockwise = false;
	mm::Vec2i16 CenterPos = mm::Vec2i16::Zero;
	float MoveDuration = 0.0f;
	float CenterMoveDuration = 0.0f;
	float ScaleRatio = 0.5f;
	float Brightness = 0.5f;
	ui::CurveType MoveCurveType = ui::CurveType_Linear;
	ui::CurveType CenterMoveCurveType = ui::CurveType_Linear;
};

class ControlRevolveSelect : public ui::ControlObj
{
public:
	static ui::ControlRevolveSelect* Create(const mm::CallInfo& InCallInfo, ui::ObjHandle InObjHandle, const ui::ControlRevolveSelectParams& InParams, ui::SelectObjList* InObjList);

	explicit ControlRevolveSelect(ui::ObjHandle InObjHandle);
	virtual ~ControlRevolveSelect() override;
	virtual void Update(float InDeltaTime) override;
	void Reset();
	void SetIndex(int32 InIndex, bool bInAnimate);
	void ResetAngleRange(uint16 InAngleRange);
	void MoveCenterOffset(const mm::Vec2i16& InOffset, bool bInAnimate);
	bool IsMoving() const;
	void UpdateObject(float InAngle, const mm::Vec2i16& InCenterOffset);
	float GetAngleStep() const;

private:
	ui::ControlRevolveSelectParams Params;
	int32 StartAngle = 0;
	mm::Ref<ui::SelectObjList> SelectObjList;
	int32 SelectIndex = 0;
	float TargetAngle = 0.0f;
	float Angle = 0.0f;
	ui::ControlSimple<1> AngleControl;
	mm::Vec2i16 CenterOffset = mm::Vec2i16::Zero;
	ui::ControlSimple<2> CenterControl;
	ui::ObjHandle RotateObjHandle;
};

MM_NAMESPACE_END()
