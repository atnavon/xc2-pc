#include "FadeUpdater.h"

#include "gf/GfGameManager.h"
#include "gf/GfSmallComFade.h"

event::FadeUpdater::FadeUpdater()
{
}

event::FadeUpdater::~FadeUpdater()
{
}

void event::FadeUpdater::Update()
{
	if (not bRequest)
	{
		return;
	}

	mm::Col4 Color;

	if (bOut)
	{
		if (bCustomColor)
		{
			Color = CustomColor;
		}
		else
		{
			Color = mm::Col4::Black;
		}
	}
	else
	{
		Color = mm::Col4::Transparent;
	}

	GfSmallComFade::CreateForEvent(Priority, Duration, Color);

	bRequest = false;
	bCustomColor = false;
}

void event::FadeUpdater::Clear()
{
	Update();

	bRequest = false;
	bCustomColor = false;
}

void event::FadeUpdater::Setup(uint8 InPriority)
{
	Priority = InPriority;
}

void event::FadeUpdater::Request(bool bInOut, uint32 InDuration, const mm::Col4* InColor)
{
	bRequest = true;
	bOut = bInOut;
	Duration = InDuration;

	if (InColor)
	{
		bCustomColor = true;
		CustomColor = *InColor;
	}
	else
	{
		bCustomColor = false;
	}
}

bool event::FadeUpdater::IsFading() const
{
	if (bRequest)
	{
		return true;
	}

	return GfGameManager::IsFading(Priority);
}
