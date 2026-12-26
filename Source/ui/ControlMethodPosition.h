#pragma once

#include "ui.h"

#include "ControlMethod.h"

MM_NAMESPACE(ui)

class ControlMethodPosition : public ui::ControlMethod
{
public:
	virtual void Execute(ui::Obj* InObj, float InProgress, const ui::ControlMethodTimeInfo& InTimeInfo) override;
	void Setup(ui::Obj* InObj, const mm::Vec2i16& InPosition);

private:
	mm::Vec2i16 StartPos = mm::Vec2i16::Zero;
	mm::Vec2i16 EndPos = mm::Vec2i16::Zero;
};

MM_NAMESPACE_END()
