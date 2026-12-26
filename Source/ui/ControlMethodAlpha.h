#pragma once

#include "ui.h"

#include "ControlMethod.h"

MM_NAMESPACE(ui)

class ControlMethodAlpha : public ui::ControlMethod
{
public:
	virtual void Execute(ui::Obj* InObj, float InProgress, const ui::ControlMethodTimeInfo& InTimeInfo) override;
	void Setup(ui::Obj* InObj, float InAlpha);

private:
	float StartAlpha = 0.0f;
	float EndAlpha = 0.0f;
};

MM_NAMESPACE_END()
