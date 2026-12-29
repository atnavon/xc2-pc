#pragma once

#include "ui.h"

#include "ObjPlugin.h"

MM_NAMESPACE(ui)

enum ObjFitFlags : uint8
{
	ObjFitFlag_None = 0x0,
	ObjFitFlag_Additive = 0x1,
	ObjFitFlag_KeepWidth = 0x2,
	ObjFitFlag_KeepHeight = 0x4,
	ObjFitFlag_LargeHeight = 0x8,
};

class ObjPluginFit : public ui::ObjPlugin
{
public:
	MM_RTTI_CHILD(ui::ObjPluginFit, ui::ObjPlugin);

	static ui::ObjPluginFit* Create(ui::ObjHandle InObjHandle);

	ObjPluginFit();
	virtual ~ObjPluginFit() override;
	virtual void Update(ui::ObjAcc InObjAcc) override;
	virtual bool IsUpdate(ui::ObjAcc InObjAcc) const override;
	void SetTargetObj(ui::ObjHandle InObjHandle);
	void SetBorder(const mm::Vec2i16 InBorder);
	void SetSizeMin(const mm::Vec2i16 InSize);
	void SetSizeAdd(const mm::Vec2i16 InSize);
	void SetBorderReduction(uint16 InReduction);
	void SetFlags(ui::ObjFitFlags InFlags);

private:
	ui::ObjHandle TargetObjHandle;
	mm::Vec2i16 Border = mm::Vec2i16::Zero;
	mm::Vec2i16 SizeMin = mm::Vec2i16::Zero;
	mm::Vec2i16 SizeAdd = mm::Vec2i16::Zero;
	uint16 BorderReduction = 0;
	ui::ObjFitFlags FitFlags = ui::ObjFitFlag_None;
};

MM_NAMESPACE_END()
