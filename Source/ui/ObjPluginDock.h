#pragma once

#include "ui.h"

#include "ObjPlugin.h"

MM_NAMESPACE(ui)

enum ObjDockMode : uint32
{
	ObjDockMode_Left,
	ObjDockMode_Right,
	ObjDockMode_Top,
	ObjDockMode_Bottom,
	ObjDockMode_LeftTop,
	ObjDockMode_LeftBottom,
	ObjDockMode_RightTop,
	ObjDockMode_RightBottom,
	ObjDockMode_Center,
};

enum ObjDockOffsetMode : uint32
{
	ObjDockOffsetMode_Center,
	ObjDockOffsetMode_Top,
	ObjDockOffsetMode_Bottom,
	ObjDockOffsetMode_Left,
	ObjDockOffsetMode_Right,
};

class ObjPluginDock : public ui::ObjPlugin
{
public:
	MM_RTTI_CHILD(ui::ObjPluginDock, ui::ObjPlugin);

	static ui::ObjPluginDock* Create(ui::ObjHandle InObjHandle);

	ObjPluginDock();
	virtual ~ObjPluginDock() override;
	virtual void Update(ui::ObjAcc InObjAcc) override;
	virtual bool IsUpdate(ui::ObjAcc InObjAcc) const override;
	void SetTargetObj(ui::ObjHandle InObjHandle);
	void SetDockMode(ui::ObjDockMode InMode);
	void SetOffsetMode(ui::ObjDockOffsetMode InMode);
	void SetInner(bool bInInner);
	void SetOffset(const mm::Vec2i16& InOffset);
	void SetClampRect(const mm::Recti16& InRect);

private:
	ui::ObjHandle TargetObjHandle;
	ui::ObjDockMode DockMode = ui::ObjDockMode_Left;
	ui::ObjDockOffsetMode OffsetMode = ui::ObjDockOffsetMode_Center;
	mm::Vec2i16 Offset = mm::Vec2i16::Zero;
	mm::Recti16 Clamp = mm::Recti16::Zero;
	bool bInner = false;
};

MM_NAMESPACE_END()
