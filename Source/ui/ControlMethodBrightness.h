#pragma once

#include "ui.h"

#include "ControlMethod.h"

MM_NAMESPACE(ui)

class ControlMethodBrightness : public ui::ControlMethod
{
public:
	virtual void Execute(ui::Obj* InObj, float InProgress, const ui::ControlMethodTimeInfo& InTimeInfo) override;
	void Setup(ui::Obj* InObj, float InBrightness);

private:
	float StartBrightness = 0.0f;
	float EndBrightness = 0.0f;
};

MM_NAMESPACE_END()
