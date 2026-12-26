#include "ControlMethodAlpha.h"

#include "Obj.h"

void ui::ControlMethodAlpha::Execute(ui::Obj* InObj, float InProgress, const ui::ControlMethodTimeInfo& InTimeInfo)
{
	InObj->SetAlpha(mm::Math::Lerp(StartAlpha, EndAlpha, InProgress));
}

void ui::ControlMethodAlpha::Setup(ui::Obj* InObj, float InAlpha)
{
	StartAlpha = InObj->GetAlpha();
	EndAlpha = InAlpha;
}
