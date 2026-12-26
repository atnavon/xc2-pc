#include "GfTween.h"

void GfTween::Setup(float InStart, float InEnd, float InDuration)
{
	Start = InStart;
	End = InEnd;
	Duration = InDuration;
	Elapsed = 0.0f;
}

void GfTween::Clear()
{
	Start = 0.0f;
	End = 0.0f;
	Duration = 0.0f;
	Elapsed = 0.0f;
}

void GfTween::Update(float InDeltaTime)
{
	if (Elapsed < Duration)
	{
		Elapsed = mm::Math::Min(Elapsed + InDeltaTime, Duration);
	}
}

float GfTween::GetValue() const
{
	if (Duration == 0.0f)
	{
		return End;
	}

	return mm::Math::Lerp(Start, End, mm::Math::Sat(Elapsed / Duration));
}
