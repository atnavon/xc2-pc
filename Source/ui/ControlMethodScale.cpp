#include "ControlMethodScale.h"

#include "Obj.h"

void ui::ControlMethodScale::Execute(ui::Obj* InObj, float InProgress, const ui::ControlMethodTimeInfo& InTimeInfo)
{
	InObj->SetScale(mm::Vec2::Lerp(StartScale, EndScale, InProgress));
}

void ui::ControlMethodScale::Setup(ui::Obj* InObj, const mm::Vec2& InScale)
{
	StartScale = InObj->GetScale();
	EndScale = InScale;
}
