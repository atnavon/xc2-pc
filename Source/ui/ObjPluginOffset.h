#pragma once

#include "ui.h"

#include "ObjPluginDisp.h"

MM_NAMESPACE(ui)

class ObjPluginOffset : public ui::ObjPluginDisp
{
public:
	MM_RTTI_CHILD(ui::ObjPluginOffset, ui::ObjPluginDisp);

	static ui::ObjPluginOffset* Create(ui::ObjHandle InObjHandle);

	ObjPluginOffset();
	virtual ~ObjPluginOffset() override;
	virtual void Update(ui::ObjAcc InObjAcc) override;
	virtual bool IsUpdate(ui::ObjAcc InObjAcc) const override;
	void SetTargetPosition(const mm::Vec2i16& InPosition);
	void SetTargetPositionFrac(const mm::Vec2& InPosition);
	void SetLimit(const mm::Vec2i16& InLimit);

private:
	mm::Vec2i16 TargetPosition = mm::Vec2i16::Zero;
	mm::Vec2 TargetPositionFrac = mm::Vec2::Zero;
	mm::Vec2i16 Limit = mm::Vec2i16::Zero;
	bool bFractional = false;
};

MM_NAMESPACE_END()
