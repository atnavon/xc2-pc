#include "MotionData.h"

#include "MotionBinary.h"

ui::MotionData::MotionData()
{
}

ui::MotionData::~MotionData()
{
	Finalize();
}

void ui::MotionData::Initialize(const void* InBinData)
{
	if (not InBinData)
	{
		return;
	}

	const ui::bin::MotionData* BinData = mm::Cast<ui::bin::MotionData>(InBinData);

	if (BinData->Magic != ui::bin::UIM_MAGIC)
	{
		return;
	}

	if (BinData->Version != 0x10000)
	{
		return;
	}

	Finalize();

	Motions.Initialize(ui::Mem_Proc, BinData->MotionCount);

	const void* MotionPtr = mm::Mem::Offset<uint8>(BinData, BinData->MotionsOffset);

	for (uint32 i = 0; i < BinData->MotionCount; ++i)
	{
		const ui::bin::Motion* BinMotion = mm::Cast<ui::bin::Motion>(MotionPtr);

		ui::Motion& Motion = Motions.Add();

		Motion.NameIndex = BinMotion->NameIndex;
		Motion.Frames.Initialize(ui::Mem_Proc, BinMotion->FrameCount);

		MotionPtr = mm::Mem::Offset(MotionPtr, sizeof(ui::bin::Motion));

		for (uint32 j = 0; j < BinMotion->FrameCount; ++j)
		{
			const ui::bin::MotionFrame* BinFrame = mm::Cast<ui::bin::MotionFrame>(MotionPtr);

			ui::MotionFrame& Frame = Motion.Frames.Add();

			MotionPtr = mm::Mem::Offset(MotionPtr, sizeof(ui::bin::MotionFrame));

			for (uint32 k = 0; k < BinFrame->ParamCount; ++k)
			{
				const ui::bin::MotionParam* BinParam = mm::Cast<ui::bin::MotionParam>(MotionPtr);

				switch (BinParam->Type)
				{
					case ui::bin::MotionParamType_Delta:
						Frame.bDelta = BinParam->Value.Integer != 0;
						break;
					case ui::bin::MotionParamType_PosX:
						Frame.Position.X = BinParam->Value.Scalar;
						Frame.Flags.Set(ui::MotionFrameFlag_PosX);
						break;
					case ui::bin::MotionParamType_PosY:
						Frame.Position.Y = BinParam->Value.Scalar;
						Frame.Flags.Set(ui::MotionFrameFlag_PosY);
						break;
					case ui::bin::MotionParamType_ScaleX:
						Frame.Scale.X = BinParam->Value.Scalar;
						Frame.Flags.Set(ui::MotionFrameFlag_ScaleX);
						break;
					case ui::bin::MotionParamType_ScaleY:
						Frame.Scale.Y = BinParam->Value.Scalar;
						Frame.Flags.Set(ui::MotionFrameFlag_ScaleY);
						break;
					case ui::bin::MotionParamType_Rotation:
						Frame.Rotation = mm::Math::DegToRad(BinParam->Value.Scalar);
						Frame.Flags.Set(ui::MotionFrameFlag_Rotation);
						break;
					case ui::bin::MotionParamType_Alpha:
						Frame.Alpha = BinParam->Value.Scalar / 100.0f;
						Frame.Flags.Set(ui::MotionFrameFlag_Alpha);
						break;
				}

				MotionPtr = mm::Mem::Offset(MotionPtr, sizeof(ui::bin::MotionParam));
			}
		}
	}

	Strings.Initialize(ui::Mem_Proc, BinData->StringCount);

	const void* StringPtr = mm::Mem::Offset<uint8>(BinData, BinData->StringsOffset);

	for (uint32 i = 0; i < BinData->StringCount; ++i)
	{
		const char* String = mm::Cast<char>(StringPtr);

		Strings.Add(String);

		StringPtr = mm::Mem::Offset(StringPtr, mm::String::Length(String) + 1);
	}
}

void ui::MotionData::Finalize()
{
	Motions.Finalize();
	Strings.Finalize();
}

uint32 ui::MotionData::SearchMotion(const char* InName) const
{
	for (uint32 i = 0; i < Motions.GetSize(); ++i)
	{
		const ui::Motion& Motion = Motions[i];

		if (Motion.NameIndex >= Strings.GetSize())
		{
			continue;
		}

		if (mm::String::Equals(InName, Strings[Motion.NameIndex]))
		{
			return i;
		}
	}

	return NO_INDEX;
}

float ui::MotionData::GetMotionDuration(uint32 InIndex) const
{
	if (InIndex >= Motions.GetSize())
	{
		return 0.0f;
	}

	return Motions[InIndex].Frames.GetSize() / FRAMES_PER_SECOND;
}

bool ui::MotionData::GetMotionFrame(uint32 InIndex, uint32 InFrameIndex, ui::MotionFrame& OutFrame) const
{
	if (InIndex >= Motions.GetSize())
	{
		return false;
	}

	const ui::Motion& Motion = Motions[InIndex];

	if (InFrameIndex >= Motion.Frames.GetSize())
	{
		return false;
	}

	OutFrame = Motion.Frames[InFrameIndex];

	return true;
}

bool ui::MotionData::GetMotionFrameDefault(uint32 InIndex, ui::MotionFrame& OutFrame) const
{
	if (not GetMotionFrame(InIndex, 0, OutFrame))
	{
		return false;
	}

	return not OutFrame.bDelta;
}

bool ui::MotionData::GetMotionFrameDelta(uint32 InIndex, float InStartTime, float InDeltaTime, ui::MotionFrame& OutFrame) const
{
	if (InDeltaTime == 0.0f)
	{
		return false;
	}

	if (InIndex >= Motions.GetSize())
	{
		return false;
	}

	OutFrame = ui::MotionFrame();

	if (InDeltaTime <= MM_SMALL_FLOAT)
	{
		return true;
	}

	float FrameTime = 1.0f / FRAMES_PER_SECOND;
	float RemainingTime = InDeltaTime;
	uint32 StartFrame = mm::Math::Trunc(InStartTime * FRAMES_PER_SECOND);
	float StartDelta = InStartTime - (StartFrame / FRAMES_PER_SECOND);

	if (StartDelta < MM_SMALL_FLOAT)
	{
		StartDelta = 0.0f;
	}
	else if ((StartDelta + MM_SMALL_FLOAT) >= FrameTime)
	{
		StartFrame++;
		StartDelta = 0.0f;
	}

	for (uint32 i = StartFrame + 1; RemainingTime > MM_SMALL_FLOAT; ++i)
	{
		float FrameAlpha;
		float RemainingFrameTime;

		if (StartDelta == 0.0f and RemainingTime >= FrameTime)
		{
			FrameAlpha = 1.0f;
			RemainingFrameTime = FrameTime;
		}
		else if (StartDelta != 0.0f and (RemainingTime + StartDelta) > FrameTime)
		{
			FrameAlpha = 1.0f - (StartDelta / FrameTime);
			RemainingFrameTime = FrameTime - StartDelta;
		}
		else
		{
			FrameAlpha = RemainingTime / FrameTime;
			RemainingFrameTime = RemainingTime;
		}

		StartDelta = 0.0f;

		ui::MotionFrame DeltaFrame;

		if (not GetMotionFrame(InIndex, i, DeltaFrame))
		{
			return false;
		}

		if (DeltaFrame.bDelta)
		{
			OutFrame.Position += DeltaFrame.Position * FrameAlpha;
			OutFrame.Scale += DeltaFrame.Scale * FrameAlpha;
			OutFrame.Rotation += DeltaFrame.Rotation * FrameAlpha;
			OutFrame.Alpha += DeltaFrame.Alpha * FrameAlpha;
		}

		RemainingTime -= RemainingFrameTime;
	}

	return true;
}
