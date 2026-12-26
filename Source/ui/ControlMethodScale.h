#pragma once

#include "ui.h"

#include "ControlMethod.h"

MM_NAMESPACE(ui)

class ControlMethodScale : public ui::ControlMethod
{
public:
	virtual void Execute(ui::Obj* InObj, float InProgress, const ui::ControlMethodTimeInfo& InTimeInfo) override;
	void Setup(ui::Obj* InObj, const mm::Vec2& InScale);

private:
	mm::Vec2 StartScale = mm::Vec2::Zero;
	mm::Vec2 EndScale = mm::Vec2::Zero;
};

MM_NAMESPACE_END()
