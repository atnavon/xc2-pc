#pragma once

#include "ui.h"

#include "ObjPluginDisp.h"

MM_NAMESPACE(ui)

enum ObjPositionOffsetMode : uint32
{
	ObjPositionOffsetMode_None,
	ObjPositionOffsetMode_Bottom,
	ObjPositionOffsetMode_Top,
	ObjPositionOffsetMode_Left,
	ObjPositionOffsetMode_Right,
};

class ObjPluginPosition : public ui::ObjPluginDisp
{
public:
	MM_RTTI_CHILD(ui::ObjPluginPosition, ui::ObjPluginDisp);

	static ui::ObjPluginPosition* Create(ui::ObjHandle InObjHandle, int16 InX, int16 InY);

	ObjPluginPosition();
	virtual ~ObjPluginPosition() override;
	virtual void Update(ui::ObjAcc InObjAcc) override;
	virtual bool IsUpdate(ui::ObjAcc InObjAcc) const override;
	void SetPosition(const mm::Vec2i16& InPosition);
	void SetPositionFrac(const mm::Vec2& InPosition);
	void SetOffsetMode(ui::ObjPositionOffsetMode InMode);
	void SetScreenAdjust(bool bInEnable);
	void SetScreenAdjustSize(const mm::Vec2i16& InSize);
	void SetScreenAdjustSizeOffset(const mm::Vec2i16& InOffset);
	void SetRenderWorld(bool bInEnable);
	bool IsScreenAdjust() const;
	bool IsScreenAdjusting() const;

private:
	mm::Vec2i16 Position = mm::Vec2i16::Zero;
	mm::Vec2 PositionFrac = mm::Vec2::Zero;
	mm::Vec2i16 ScreedAdjustSize = mm::Vec2i16::Zero;
	mm::Vec2i16 ScreedAdjustSizeOffset = mm::Vec2i16::Zero;
	ui::ObjPositionOffsetMode OffsetMode = ui::ObjPositionOffsetMode_None;
	bool bScreenAdjust = false;
	bool bScreenAdjusting = false;
	bool bRenderWorld = true;
	bool bFractional = false;
};

MM_NAMESPACE_END()
