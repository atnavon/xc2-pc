#pragma once

#include "ui.h"

MM_NAMESPACE(ui)

struct ControlMethodTimeInfo
{
	float ElapsedTime = 0.0f;
	float DeltaTime = 0.0f;
	float Duration = 0.0f;
};

class ControlMethod : public mm::NoCopy
{
public:
	explicit ControlMethod() = default;
	virtual ~ControlMethod() = default;
	virtual void Execute(ui::Obj* InObj, float InProgress, const ui::ControlMethodTimeInfo& InTimeInfo) = 0;

private:
};

MM_NAMESPACE_END()
