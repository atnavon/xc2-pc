#pragma once

#include "ui.h"

#include "ControlObj.h"
#include "ControlSimple.h"

#include "mm/Vector.h"

MM_NAMESPACE(ui)

UI_EVENT3(ObjEvent_ControlFrameMoveStart, 20, uint16, ControlId, mm::Vec2i16, Position, mm::Vec2i16, TargetPosition);
UI_EVENT1(ObjEvent_ControlFrameMoveEnd, 21, uint16, ControlId);
UI_EVENT3(ObjEvent_ControlFrameScaleStart, 22, uint16, ControlId, float, Scale, float, TargetScale);
UI_EVENT1(ObjEvent_ControlFrameScaleEnd, 23, uint16, ControlId);

struct ControlFrameParams
{
	ui::Name FrameObjName;
	ui::Name BackgroundObjName;
	ui::Name PointerObjName;
	ui::Name ContentsObjName;
	ui::SelectObjList* ObjList = nullptr;
	float PointerAnimDuration = 0.0f;
	float ScaleAnimDuration = 0.0f;
};

struct ControlFrameObjInfo
{
	ui::ObjHandle ObjHandle;
	mm::Vec2i16 Offset;
};

class ControlFrame : public ui::ControlObj
{
public:
	static ui::ControlFrame* Create(ui::ObjHandle InObjHandle, const ui::ControlFrameParams& InParams);

	explicit ControlFrame(ui::ObjHandle InObjHandle);
	virtual ~ControlFrame() override;
	virtual void Update(float InDeltaTime) override;
	void MovePointer(const mm::Vec2i16& InPosition, bool bInAnimate);
	void SetScale(float InScale, bool bInAnimate);
	float GetScale() const;

private:
	mm::Ref<ui::SelectObjList> SelectObjList;
	ui::ObjHandle FrameObjHandle;
	ui::ObjHandle BackgroundObjHandle;
	ui::ObjHandle PointerObjHandle;
	ui::ObjHandle ContentsObjHandle;
	float Scale = 1.0f;
	mm::Vec2i16 PointerPosition = mm::Vec2i16::Zero;
	mm::Vec2i16 ScaledPointerPosition = mm::Vec2i16::Zero;
	mm::Vec2 BackgroundScale = mm::Vec2::Zero;
	mm::Recti16 BackgroundRect = mm::Recti16::Zero;
	mm::Vec2 ContentsOffset = mm::Vec2::Zero;
	float PointerAnimDuration = 0.0f;
	float ScaleAnimDuration = 0.0f;
	ui::CurveType PointerAnimCurve = ui::CurveType_Linear;
	ui::CurveType ScaleAnimCurve = ui::CurveType_Linear;
	ui::ControlSimple<2> PointerAnim;
	ui::ControlSimple<1> ScaleAnim;
	mm::Vector<ui::ControlFrameObjInfo> ObjInfos;
};

MM_NAMESPACE_END()
