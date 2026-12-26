#pragma once

#include "ui.h"

#include "ControlMethod.h"

MM_NAMESPACE(ui)

class ControlMethodRotation : public ui::ControlMethod
{
public:
	virtual void Execute(ui::Obj* InObj, float InProgress, const ui::ControlMethodTimeInfo& InTimeInfo) override;
	void Setup(ui::Obj* InObj, float InRotation);

private:
	float StartRotation = 0.0f;
	float EndRotation = 0.0f;
};

MM_NAMESPACE_END()
