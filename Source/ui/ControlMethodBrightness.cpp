#include "ControlMethodBrightness.h"

#include "Obj.h"

void ui::ControlMethodBrightness::Execute(ui::Obj* InObj, float InProgress, const ui::ControlMethodTimeInfo& InTimeInfo)
{
	InObj->SetColorAdd(mm::Col3(mm::Math::Lerp(StartBrightness, EndBrightness, InProgress)));
}

void ui::ControlMethodBrightness::Setup(ui::Obj* InObj, float InBrightness)
{
	StartBrightness = InObj->GetColorAdd().R;
	EndBrightness = InBrightness;
}
