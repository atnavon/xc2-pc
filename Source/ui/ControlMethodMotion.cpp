#include "ControlMethodMotion.h"

#include "MotionData.h"
#include "Obj.h"

void ui::ControlMethodMotion::Execute(ui::Obj* InObj, float InProgress, const ui::ControlMethodTimeInfo& InTimeInfo)
{
	if (MotionIndex == NO_INDEX)
	{
		return;
	}

	ui::MotionFrame Frame;

	if (InTimeInfo.ElapsedTime == 0.0f)
	{
		MotionData->GetMotionFrameDefault(MotionIndex, Frame);

		if (Frame.Flags.Test(ui::MotionFrameFlag_Alpha))
		{
			InObj->SetAlpha(Frame.Alpha);
		}

		mm::Vec2 Scale;

		if (Frame.Flags.Test(ui::MotionFrameFlag_ScaleX))
		{
			Scale.X = Frame.Scale.X;
		}
		else
		{
			Scale.X = 1.0f;
		}

		if (Frame.Flags.Test(ui::MotionFrameFlag_ScaleY))
		{
			Scale.Y = Frame.Scale.Y;
		}
		else
		{
			Scale.Y = 1.0f;
		}

		InObj->SetScale(StartScale * Scale);
	}

	float MotionDuration = MotionData->GetMotionDuration(MotionIndex);

	MotionData->GetMotionFrameDelta(MotionIndex, (MotionDuration / InTimeInfo.Duration) * InTimeInfo.ElapsedTime, (MotionDuration / InTimeInfo.Duration) * InTimeInfo.DeltaTime, Frame);

	Position += Frame.Position;

	InObj->SetScale(InObj->GetScale() + (StartScale * Frame.Scale));
	InObj->SetRotation(InObj->GetRotation() + Frame.Rotation);
	InObj->SetPosition(mm::Vec2i16(Position) + InObj->GetDisplayOffset(false));
	InObj->SetAlpha(mm::Math::Sat(InObj->GetAlpha() + Frame.Alpha));
}

void ui::ControlMethodMotion::Setup(ui::Obj* InObj, ui::MotionData* InMotionData, const char* InMotionName)
{
	MotionData = InMotionData;
	MotionIndex = InMotionData->SearchMotion(InMotionName);
	Position = mm::Vec2(InObj->GetPosition() - InObj->GetDisplayOffset(false));
	StartScale = InObj->GetScale();
}
