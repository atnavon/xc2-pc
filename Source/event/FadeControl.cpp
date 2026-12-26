#include "FadeControl.h"

event::FadeControl::FadeControl()
{
	for (uint32 i = 0; i < GF_FADE_PRIO_MAX; ++i)
	{
		Updaters[i].Setup(i);
	}
}

event::FadeControl::~FadeControl()
{
}

void event::FadeControl::Update()
{
	for (uint32 i = 0; i < GF_FADE_PRIO_MAX; ++i)
	{
		Updaters[i].Update();
	}
}

void event::FadeControl::Clear()
{
	for (uint32 i = 0; i < GF_FADE_PRIO_MAX; ++i)
	{
		Updaters[i].Clear();
	}

	Flags.Clear();
}

void event::FadeControl::FadeIn(uint32 InDuration)
{
	Updaters[0].Request(false, InDuration, nullptr);
	Updaters[1].Request(false, InDuration, nullptr);

	if (not Flags.Test(event::FadeControlFlag_EventSkipFadeOut))
	{
		Updaters[2].Request(false, InDuration, nullptr);
	}
}

void event::FadeControl::FadeOut(uint32 InDuration, uint8 InPriority, const mm::Col4* InColor)
{
	Updaters[InPriority].Request(true, InDuration, InColor);
}

void event::FadeControl::FadeInEventSkip(uint32 InDuration)
{
	Updaters[2].Request(false, InDuration, &mm::Col4::Black);

	Flags.Clear(event::FadeControlFlag_EventSkipFadeOut);
}

void event::FadeControl::FadeOutEventSkip(uint32 InDuration)
{
	Updaters[2].Request(true, InDuration, &mm::Col4::Black);

	Flags.Set(event::FadeControlFlag_EventSkipFadeOut);
}

bool event::FadeControl::IsFading() const
{
	for (uint32 i = 0; i < GF_FADE_PRIO_MAX; ++i)
	{
		if (Updaters[i].IsFading())
		{
			return true;
		}
	}

	return false;
}

bool event::FadeControl::IsFading(uint8 InPriority) const
{
	return Updaters[InPriority].IsFading();
}
