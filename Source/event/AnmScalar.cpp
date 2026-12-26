#include "AnmScalar.h"

void event::AnmScalar::Clear()
{
	event::AnmBase::Clear();

	KeyFrameValues.Clear();
	KeyFrameCurves.Clear();
	Value = 0.0f;
}

void event::AnmScalar::Update(float InDeltaTime)
{
	event::AnmBase::Update(InDeltaTime);

	if (Flags.Test(event::AnmFlag_Active))
	{
		float ValueStart = KeyFrameValues[MoveIndex(0)];
		float ValueEnd = KeyFrameValues[MoveIndex(1)];

		if (ValueStart == ValueEnd)
		{
			Value = ValueStart;
		}
		else
		{
			float Alpha = event::EvalCurve(KeyFrameCurves[MoveIndex(1)], KeyFrameAlpha);

			if (Alpha <= 0.0f)
			{
				Value = ValueStart;
			}
			else if (Alpha >= 1.0f)
			{
				Value = ValueEnd;
			}
			else
			{
				float ValueBeforeStart = KeyFrameValues[MoveIndex(-1)];
				float ValueAfterEnd = KeyFrameValues[MoveIndex(2)];

				if (ValueBeforeStart == ValueStart)
				{
					ValueBeforeStart = ValueStart + (ValueStart - ValueEnd);
				}

				if (ValueAfterEnd == ValueEnd)
				{
					ValueAfterEnd = ValueEnd + (ValueEnd - ValueStart);
				}

				Value = mm::Math::HermitePoints(ValueStart, ValueEnd, ValueBeforeStart, ValueAfterEnd, Alpha);
			}
		}
	}
}

void event::AnmScalar::Append(float InTime, float InValue, event::Curve InCurve)
{
	event::AnmBase::Append(InTime);

	KeyFrameValues.Add(InValue);
	KeyFrameCurves.Add(InCurve);
}

void event::AnmScalar::SetValue(uint32 InIndex, float InValue)
{
	KeyFrameValues[InIndex] = InValue;
}

void event::AnmScalar::SetCurve(uint32 InIndex, event::Curve InCurve)
{
	KeyFrameCurves[InIndex] = InCurve;
}

float event::AnmScalar::GetValue() const
{
	return Value;
}

float event::AnmScalar::GetValue(uint32 InIndex) const
{
	return KeyFrameValues[InIndex];
}

event::Curve event::AnmScalar::GetCurve(uint32 InIndex) const
{
	return KeyFrameCurves[InIndex];
}
