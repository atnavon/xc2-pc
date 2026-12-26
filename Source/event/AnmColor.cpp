#include "AnmColor.h"

void event::AnmColor::Clear()
{
	event::AnmBase::Clear();

	KeyFrameValues.Clear();
	KeyFrameCurves.Clear();
	Value = mm::Col4::Black;
}

void event::AnmColor::Update(float InDeltaTime)
{
	event::AnmBase::Update(InDeltaTime);

	if (Flags.Test(event::AnmFlag_Active))
	{
		mm::Col4 ValueStart = KeyFrameValues[MoveIndex(0)];
		mm::Col4 ValueEnd = KeyFrameValues[MoveIndex(1)];

		if (mm::Col4::IsNearlyEqual(ValueStart, ValueEnd))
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
				mm::Col4 ValueBeforeStart = KeyFrameValues[MoveIndex(-1)];
				mm::Col4 ValueAfterEnd = KeyFrameValues[MoveIndex(2)];

				if (mm::Col4::IsNearlyEqual(ValueBeforeStart, ValueStart))
				{
					ValueBeforeStart = ValueStart + (ValueStart - ValueEnd);
				}

				if (mm::Col4::IsNearlyEqual(ValueAfterEnd, ValueEnd))
				{
					ValueAfterEnd = ValueEnd + (ValueEnd - ValueStart);
				}

				Value.R = mm::Math::HermitePoints(ValueStart.R, ValueEnd.R, ValueBeforeStart.R, ValueAfterEnd.R, Alpha);
				Value.G = mm::Math::HermitePoints(ValueStart.G, ValueEnd.G, ValueBeforeStart.G, ValueAfterEnd.G, Alpha);
				Value.B = mm::Math::HermitePoints(ValueStart.B, ValueEnd.B, ValueBeforeStart.B, ValueAfterEnd.B, Alpha);
				Value.A = mm::Math::HermitePoints(ValueStart.A, ValueEnd.A, ValueBeforeStart.A, ValueAfterEnd.A, Alpha);
			}
		}
	}
}

void event::AnmColor::Append(float InTime, const mm::Col4& InValue, event::Curve InCurve)
{
	event::AnmBase::Append(InTime);

	KeyFrameValues.Add(InValue);
	KeyFrameCurves.Add(InCurve);
}

void event::AnmColor::SetValue(uint32 InIndex, const mm::Col4& InValue)
{
	KeyFrameValues[InIndex] = InValue;
}

void event::AnmColor::SetCurve(uint32 InIndex, event::Curve InCurve)
{
	KeyFrameCurves[InIndex] = InCurve;
}

const mm::Col4& event::AnmColor::GetValue() const
{
	return Value;
}

const mm::Col4& event::AnmColor::GetValue(uint32 InIndex) const
{
	return KeyFrameValues[InIndex];
}

event::Curve event::AnmColor::GetCurve(uint32 InIndex) const
{
	return KeyFrameCurves[InIndex];
}
