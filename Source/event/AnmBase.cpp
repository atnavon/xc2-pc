#include "AnmBase.h"

event::AnmBase::AnmBase()
{
	Flags.Set(event::AnmFlag_Clear);
}

void event::AnmBase::Clear()
{
	KeyFrameTimes.Clear();
	Flags.Clear();
	Flags.Set(event::AnmFlag_Clear);
	TimeCurve = event::Curve_Linear;
	ElapsedTime = 0.0f;
	Duration = 0.0f;
	KeyFrameIndex = 0;
	KeyFrameAlpha = 0.0f;
}

void event::AnmBase::Replay()
{
	if (KeyFrameTimes.IsEmpty())
	{
		return;
	}

	Flags.Clear();
	Flags.Set(event::AnmFlag_Clear);
	Flags.Set(event::AnmFlag_Active);
	ElapsedTime = 0.0f;
	KeyFrameIndex = 0;
	KeyFrameAlpha = 0.0f;
}

void event::AnmBase::Update(float InDeltaTime)
{
	if (InDeltaTime < 0.0f)
	{
		return;
	}

	uint32 PrevKeyFrameIndex = KeyFrameIndex;

	Flags.Clear(event::AnmFlag_KeyFrameChanged);

	if (Flags.Test(event::AnmFlag_Clear))
	{
		if (InDeltaTime != 0.0f)
		{
			Flags.Clear(event::AnmFlag_Clear);
		}

		Flags.Set(event::AnmFlag_KeyFrameChanged);
	}

	if (InDeltaTime != 0.0f and not KeyFrameTimes.IsEmpty())
	{
		ElapsedTime = mm::Math::Clamp(ElapsedTime + InDeltaTime, 0.0f, Duration);

		float Time = ElapsedTime;

		if (TimeCurve != event::Curve_Linear and Duration > 0.0f)
		{
			Time = mm::Math::Clamp(event::EvalCurve(TimeCurve, ElapsedTime / Duration) * Duration, 0.0f, Duration);
		}

		if (Time < KeyFrameTimes[0])
		{
			KeyFrameIndex = 0;
			KeyFrameAlpha = 0.0f;
		}
		else if (Time >= KeyFrameTimes[KeyFrameTimes.GetSize() - 1])
		{
			KeyFrameIndex = KeyFrameTimes.GetSize() - 1;
			KeyFrameAlpha = 0.0f;
		}
		else
		{
			float StartTime;
			float EndTime;

			while (true)
			{
				StartTime = KeyFrameTimes[KeyFrameIndex];
				EndTime = KeyFrameTimes[KeyFrameIndex + 1];

				if (Time >= StartTime and Time < EndTime)
				{
					break;
				}

				KeyFrameIndex++;
			}

			float Interval = EndTime - StartTime;

			if (Interval == 0.0f)
			{
				KeyFrameAlpha = 0.0f;
			}
			else
			{
				KeyFrameAlpha = (Time - StartTime) / Interval;
			}
		}
	}

	if (PrevKeyFrameIndex < KeyFrameIndex)
	{
		Flags.Set(event::AnmFlag_KeyFrameChanged);
	}
}

void event::AnmBase::Append(float InTime)
{
	InTime = mm::Math::Max(InTime, 0.0f);

	if (not KeyFrameTimes.IsEmpty())
	{
		InTime = mm::Math::Max(InTime, KeyFrameTimes[KeyFrameTimes.GetSize() - 1]);
	}

	Flags.Set(event::AnmFlag_Active);
	KeyFrameTimes.Add(InTime);
	Duration = InTime;
}

void event::AnmBase::SetTimeCurve(event::Curve InCurve)
{
	TimeCurve = InCurve;
}

bool event::AnmBase::IsActive() const
{
	return Flags.Test(event::AnmFlag_Active);
}

bool event::AnmBase::IsEnd() const
{
	return ElapsedTime >= Duration;
}

uint32 event::AnmBase::GetCount() const
{
	return KeyFrameTimes.GetSize();
}

float event::AnmBase::GetTime() const
{
	return ElapsedTime;
}

float event::AnmBase::GetTime(uint32 InIndex) const
{
	return KeyFrameTimes[InIndex];
}

event::Curve event::AnmBase::GetTimeCurve() const
{
	return TimeCurve;
}

uint32 event::AnmBase::MoveIndex(int32 InDir)
{
	return mm::Math::Clamp<int32>((int32)KeyFrameIndex + InDir, 0, KeyFrameTimes.GetSize() - 1);
}
