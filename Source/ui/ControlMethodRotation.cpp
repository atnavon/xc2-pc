#include "ControlMethodRotation.h"

#include "Obj.h"

void ui::ControlMethodRotation::Execute(ui::Obj* InObj, float InProgress, const ui::ControlMethodTimeInfo& InTimeInfo)
{
	InObj->SetRotation(mm::Math::Lerp(StartRotation, EndRotation, InProgress));
}

void ui::ControlMethodRotation::Setup(ui::Obj* InObj, float InRotation)
{
	StartRotation = InObj->GetRotation();
	EndRotation = InRotation;
}
