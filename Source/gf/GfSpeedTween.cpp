#include "GfSpeedTween.h"

void GfSpeedTween::Setup(float InStart, float InEnd, float InAcceleration)
{
	Acceleration = InAcceleration;
	Start = InStart;
	End = InEnd;

	if (InAcceleration != 0.0f)
	{
		Value = InStart;
	}
	else
	{
		Value = InEnd;
	}
}

void GfSpeedTween::Update(float InDeltaTime)
{
	if (Start < End)
	{
		Value = mm::Math::Min(Value + (Acceleration * InDeltaTime), End);
	}
	else
	{
		Value = mm::Math::Max(Value - (Acceleration * InDeltaTime), End);
	}
}

float GfSpeedTween::GetValue() const
{
	return Value;
}
