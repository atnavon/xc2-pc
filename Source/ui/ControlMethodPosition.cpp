#include "ControlMethodPosition.h"

#include "Obj.h"

void ui::ControlMethodPosition::Execute(ui::Obj* InObj, float InProgress, const ui::ControlMethodTimeInfo& InTimeInfo)
{
	mm::Vec2i16 DisplayOffset = InObj->GetDisplayOffset(false);

	InObj->SetPosition(mm::Vec2i16(mm::Vec2::Lerp(StartPos, EndPos, InProgress)) + DisplayOffset);
}

void ui::ControlMethodPosition::Setup(ui::Obj* InObj, const mm::Vec2i16& InPosition)
{
	mm::Vec2i16 DisplayOffset = InObj->GetDisplayOffset(false);

	StartPos = InObj->GetPosition() - DisplayOffset;
	EndPos = InPosition - DisplayOffset;
}
