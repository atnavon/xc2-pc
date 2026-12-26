#include "AnmVector.h"

void event::AnmVector::Clear()
{
	event::AnmBase::Clear();

	KeyFrameValues.Clear();
	KeyFrameCurves.Clear();
	Value = mm::Vec3::Zero;
}

void event::AnmVector::Update(float InDeltaTime)
{
	event::AnmBase::Update(InDeltaTime);

	if (Flags.Test(event::AnmFlag_Active))
	{
		mm::Vec3 ValueStart = KeyFrameValues[MoveIndex(0)];
		mm::Vec3 ValueEnd = KeyFrameValues[MoveIndex(1)];

		if (mm::Vec3::IsNearlyEqual(ValueStart, ValueEnd))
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
				mm::Vec3 ValueBeforeStart = KeyFrameValues[MoveIndex(-1)];
				mm::Vec3 ValueAfterEnd = KeyFrameValues[MoveIndex(2)];

				if (mm::Vec3::IsNearlyEqual(ValueBeforeStart, ValueStart))
				{
					ValueBeforeStart = ValueStart + (ValueStart - ValueEnd);
				}

				if (mm::Vec3::IsNearlyEqual(ValueAfterEnd, ValueEnd))
				{
					ValueAfterEnd = ValueEnd + (ValueEnd - ValueStart);
				}

				Value.X = mm::Math::HermitePoints(ValueStart.X, ValueEnd.X, ValueBeforeStart.X, ValueAfterEnd.X, Alpha);
				Value.Y = mm::Math::HermitePoints(ValueStart.Y, ValueEnd.Y, ValueBeforeStart.Y, ValueAfterEnd.Y, Alpha);
				Value.Z = mm::Math::HermitePoints(ValueStart.Z, ValueEnd.Z, ValueBeforeStart.Z, ValueAfterEnd.Z, Alpha);
			}
		}
	}
}

void event::AnmVector::Append(float InTime, const mm::Vec3& InValue, event::Curve InCurve)
{
	event::AnmBase::Append(InTime);

	KeyFrameValues.Add(InValue);
	KeyFrameCurves.Add(InCurve);
}

void event::AnmVector::SetValue(uint32 InIndex, const mm::Vec3& InValue)
{
	KeyFrameValues[InIndex] = InValue;
}

void event::AnmVector::SetCurve(uint32 InIndex, event::Curve InCurve)
{
	KeyFrameCurves[InIndex] = InCurve;
}

const mm::Vec3& event::AnmVector::GetValue() const
{
	return Value;
}

const mm::Vec3& event::AnmVector::GetValue(uint32 InIndex) const
{
	return KeyFrameValues[InIndex];
}

event::Curve event::AnmVector::GetCurve(uint32 InIndex) const
{
	return KeyFrameCurves[InIndex];
}
