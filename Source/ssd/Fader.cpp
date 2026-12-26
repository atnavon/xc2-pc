#include "Fader.h"

ssd::Fader::Fader()
{
}

ssd::Fader::Fader(float InValue)
{
	SetValue(InValue);
}

void ssd::Fader::SetValue(float InValue, float InDuration)
{
	Duration = InDuration;

	if (InDuration == 0.0f)
	{
		StartValue = InValue;
		EndValue = InValue;
		Value = InValue;
	}
	else
	{
		StartValue = Value;
		EndValue = InValue;
	}

	Elapsed = 0.0f;
}

void ssd::Fader::Update(float InDeltaTime)
{
	if (Elapsed >= Duration)
	{
		return;
	}

	Elapsed = mm::Math::Min(Elapsed + InDeltaTime, Duration);
	Value = StartValue + ((Elapsed * (EndValue - StartValue)) / Duration);
}

float ssd::Fader::GetValue() const
{
	return Value;
}
