#include "ControlMethodColorMul.h"

#include "Obj.h"

void ui::ControlMethodColorMul::Execute(ui::Obj* InObj, float InProgress, const ui::ControlMethodTimeInfo& InTimeInfo)
{
	InObj->SetColorMul(mm::Col4(mm::Col3::Lerp(StartColor, EndColor, InProgress), InObj->GetAlpha()));
}

void ui::ControlMethodColorMul::Setup(ui::Obj* InObj, const mm::Col3& InColor)
{
	StartColor = mm::Col3(InObj->GetColorMul());
	EndColor = InColor;
}
