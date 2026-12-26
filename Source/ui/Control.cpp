#include "Control.h"

#include "ControlCurve.h"
#include "ControlMethod.h"
#include "Obj.h"

ui::Control::Control()
{
}

ui::Control::~Control()
{
}

void ui::Control::Start(ui::Obj* InObj, float InDuration, const mm::InlineVector<ui::ControlMethodInfo, 5>& InMethodInfos, bool bInLooping)
{
	Obj = InObj;
	Speed = 1.0f;
	ElapsedTime = 0.0f;
	Duration = InDuration;
	bLooping = bInLooping;
	LoopCount = 0;
	MethodInfos.Clear();

	for (const ui::ControlMethodInfo& MethodInfo : InMethodInfos)
	{
		MethodInfos.Add(MethodInfo);
	}
}

void ui::Control::Stop()
{
	Obj = nullptr;
	ElapsedTime = 0.0f;
	Duration = 0.0f;
	Speed = 1.0f;
	bLooping = false;
	LoopCount = 0;
	MethodInfos.Clear();
}

void ui::Control::Update(float InDeltaTime)
{
	if (InDeltaTime == 0.0f)
	{
		return;
	}

	if (not Obj)
	{
		return;
	}

	ui::ControlMethodTimeInfo TimeInfo;

	TimeInfo.DeltaTime = InDeltaTime * Speed;
	TimeInfo.ElapsedTime = ElapsedTime;
	TimeInfo.Duration = Duration;

	if (ElapsedTime == 0.0f and Duration == 0.0f)
	{
		for (const ui::ControlMethodInfo& MethodInfo : MethodInfos)
		{
			MethodInfo.Method->Execute(Obj, 1.0f, TimeInfo);
		}

		ElapsedTime = 1.0f;
	}

	if (not bLooping and ElapsedTime >= Duration)
	{
		return;
	}

	ElapsedTime += TimeInfo.DeltaTime;

	bool bEnd = false;

	if (ElapsedTime >= Duration)
	{
		if (bLooping)
		{
			ElapsedTime -= Duration;
			LoopCount++;

			if (ElapsedTime > 0.0f)
			{
				TimeInfo.DeltaTime -= ElapsedTime;

				ExecuteMethods(TimeInfo);

				TimeInfo.DeltaTime = ElapsedTime;
				TimeInfo.ElapsedTime = 0.0f;
			}
		}
		else
		{
			ElapsedTime = Duration;

			bEnd = true;
		}
	}

	ExecuteMethods(TimeInfo);

	if (bEnd)
	{
		Stop();
	}
}

void ui::Control::ExecuteMethods(const ui::ControlMethodTimeInfo& InTimeInfo)
{
	for (const ui::ControlMethodInfo& MethodInfo : MethodInfos)
	{
		float Progress;

		if (MethodInfo.Curve)
		{
			Progress = MethodInfo.Curve->Calc(ElapsedTime, 0.0f, 1.0f, Duration);
		}
		else
		{
			Progress = ElapsedTime / Duration;
		}

		MethodInfo.Method->Execute(Obj, Progress, InTimeInfo);
	}
}

void ui::Control::SetSpeed(float InSpeed)
{
	Speed = InSpeed;
}

bool ui::Control::IsBusy() const
{
	return bLooping or ElapsedTime < Duration;
}

bool ui::Control::IsLooping() const
{
	return bLooping;
}

float ui::Control::GetDuration() const
{
	return Duration;
}

float ui::Control::GetProgress() const
{
	return ElapsedTime;
}

ui::Obj* ui::Control::GetObj() const
{
	return Obj;
}
