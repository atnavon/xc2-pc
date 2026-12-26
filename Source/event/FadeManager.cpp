#include "FadeManager.h"

#include "FadeControl.h"
#include "FrameManager.h"
#include "SkipManager.h"
#include "UIManager.h"

event::FadeManager::FadeManager()
{
}

event::FadeManager::~FadeManager()
{
}

void event::FadeManager::IManager_OnMessage(event::MessageType InType)
{
	switch (InType)
	{
		case event::MessageType_UpdateAlways:
		{
			Update();

			break;
		}
		case event::MessageType_Login:
		{
			Clear();

			break;
		}
	}
}

void event::FadeManager::Update()
{
	Planner.Update(event::FrameManager::Get().GetFrameInfo().DeltaFrame);

	event::FadeControl::Get().Update();
}

void event::FadeManager::Clear()
{
	Planner.Clear();

	event::FadeControl::Get().Clear();

	bEventSkipFadeOut = false;
}

void event::FadeManager::Play(bool bInOut, uint32 InDuration, uint8 InPriority, const mm::Col4* InColor)
{
	if (Flags.Test(event::FadeManagerFlag_FadeDisable))
	{
		return;
	}

	if (event::SkipManager::Get().IsSkipFast())
	{
		InDuration = 0;
	}

	if (bInOut)
	{
		event::FadeControl::Get().FadeOut(InDuration, InPriority, InColor);
	}
	else
	{
		event::FadeControl::Get().FadeIn(InDuration);
	}
}

void event::FadeManager::PlayEventSkip(bool bInOut, uint32 InDuration)
{
	if (Flags.Test(event::FadeManagerFlag_FadeDisable))
	{
		return;
	}

	if (event::SkipManager::Get().IsSkip())
	{
		InDuration = 0;
	}

	if (bInOut)
	{
		if (bEventSkipFadeOut)
		{
			return;
		}

		event::FadeControl::Get().FadeOutEventSkip(InDuration);
		event::UIManager::Get().SetInputDisable(true);

		bEventSkipFadeOut = true;
	}
	else
	{
		if (not bEventSkipFadeOut)
		{
			return;
		}

		event::FadeControl::Get().FadeInEventSkip(InDuration);
		event::UIManager::Get().SetInputDisable(false);

		bEventSkipFadeOut = false;
	}
}

void event::FadeManager::Plan(event::FadePlannerType InType, bool bInEnable, uint32 InDuration, uint32 InDelay, uint8 InPriority, const mm::Col4& InColor)
{
	if (Flags.Test(event::FadeManagerFlag_FadeDisable))
	{
		return;
	}

	Planner.Plan(InType, bInEnable, InDuration, InDelay, InPriority, InColor);
}

void event::FadeManager::Request(event::FadePlannerType InType)
{
	if (Flags.Test(event::FadeManagerFlag_FadeDisable))
	{
		return;
	}

	Planner.Request(InType);
}

bool event::FadeManager::IsFadeDisable() const
{
	return Flags.Test(event::FadeManagerFlag_FadeDisable);
}

bool event::FadeManager::IsFading() const
{
	return event::FadeControl::Get().IsFading();
}

bool event::FadeManager::IsFadingEventSkip() const
{
	return event::FadeControl::Get().IsFading(2);
}
