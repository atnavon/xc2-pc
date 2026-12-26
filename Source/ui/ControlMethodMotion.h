#pragma once

#include "ui.h"

#include "ControlMethod.h"

MM_NAMESPACE(ui)

class ControlMethodMotion : public ui::ControlMethod
{
public:
	virtual void Execute(ui::Obj* InObj, float InProgress, const ui::ControlMethodTimeInfo& InTimeInfo) override;
	void Setup(ui::Obj* InObj, ui::MotionData* InMotionData, const char* InMotionName);

private:
	ui::MotionData* MotionData = nullptr;
	uint32 MotionIndex = 0;
	mm::Vec2 Position = mm::Vec2::Zero;
	mm::Vec2 StartScale = mm::Vec2::Zero;
};

MM_NAMESPACE_END()
