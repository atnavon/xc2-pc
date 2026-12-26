#include "ControlMethodColorAdd.h"

#include "Obj.h"

void ui::ControlMethodColorAdd::Execute(ui::Obj* InObj, float InProgress, const ui::ControlMethodTimeInfo& InTimeInfo)
{
	InObj->SetColorAdd(mm::Col3::Lerp(StartColor, EndColor, InProgress));
}

void ui::ControlMethodColorAdd::Setup(ui::Obj* InObj, const mm::Col3& InColor)
{
	StartColor = mm::Col3(InObj->GetColorAdd());
	EndColor = InColor;
}
