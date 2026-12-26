#include "FadePlanner.h"

#include "FadeControl.h"
#include "SkipManager.h"

event::FadePlanner::FadePlanner()
{
}

event::FadePlanner::~FadePlanner()
{
}

void event::FadePlanner::Update(float InDeltaTime)
{
	for (uint32 i = 0; i < event::FadePlannerType_COUNT; ++i)
	{
		event::FadePlannerInfo& Info = FadeInfos[i];

		if (Info.Flags.Test(event::FadePlannerFlag_Delay))
		{
			Info.RemainingDelayTime -= InDeltaTime;

			if (Info.RemainingDelayTime < 0.0f)
			{
				Play(event::FadePlannerType(i));

				Info.Flags.Clear(event::FadePlannerFlag_Delay);
			}
		}
	}
}

void event::FadePlanner::Clear()
{
	for (uint32 i = 0; i < event::FadePlannerType_COUNT; ++i)
	{
		FadeInfos[i] = event::FadePlannerInfo();
	}
}

void event::FadePlanner::Plan(event::FadePlannerType InType, bool bInEnable, uint32 InDuration, uint32 InDelay, uint8 InPriority, const mm::Col4& InColor)
{
	event::FadePlannerInfo& Info = FadeInfos[InType];

	Info.Flags.Clear();
	Info.Flags.Set(event::FadePlannerFlag_Enable, bInEnable);
	Info.RemainingDelayTime = 0.0f;
	Info.Duration = InDuration;
	Info.Delay = InDelay;
	Info.Priority = InPriority;
	Info.Color = InColor;
}

void event::FadePlanner::Request(event::FadePlannerType InType)
{
	event::FadePlannerInfo& Info = FadeInfos[InType];

	if (not Info.Flags.Test(event::FadePlannerFlag_Enable))
	{
		return;
	}

	Info.Flags.Set(event::FadePlannerFlag_Play);

	if (Info.Delay)
	{
		Info.Flags.Set(event::FadePlannerFlag_Delay);
		Info.RemainingDelayTime = Info.Delay;
	}
	else
	{
		Play(InType);
	}
}

void event::FadePlanner::Play(event::FadePlannerType InType)
{
	event::FadePlannerInfo& Info = FadeInfos[InType];

	uint32 Duration = Info.Duration;

	if (event::SkipManager::Get().IsSkip())
	{
		Duration = 0;
	}

	if (mm::OneOf(InType, event::FadePlannerType_StartFadeIn, event::FadePlannerType_EndFadeIn))
	{
		event::FadeControl::Get().FadeIn(Duration);
	}
	else
	{
		event::FadeControl::Get().FadeOut(Duration, Info.Priority, &Info.Color);
	}
}
