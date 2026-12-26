#pragma once

#include "ui.h"

#include "ControlMethod.h"

MM_NAMESPACE(ui)

class ControlMethodColorAdd : public ui::ControlMethod
{
public:
	virtual void Execute(ui::Obj* InObj, float InProgress, const ui::ControlMethodTimeInfo& InTimeInfo) override;
	void Setup(ui::Obj* InObj, const mm::Col3& InColor);

private:
	mm::Col3 StartColor = mm::Col3::Black;
	mm::Col3 EndColor = mm::Col3::Black;
};

MM_NAMESPACE_END()
