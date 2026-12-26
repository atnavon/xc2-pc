#include "GfMenuFade.h"

#include "GfMenuCommon.h"
#include "GfMenuObjFade.h"

#include "ui/Manager.h"

void GfMenuFade::ReceiveUIEvent(const ui::GameEvent& InEvent, ui::ObjHandle InObjHandle)
{
	switch (InEvent.Type)
	{
		case ui::GameEvent_RootLayoutInit::EventType:
		{
			const ui::GameEvent_RootLayoutInit& Event = InEvent.As<ui::GameEvent_RootLayoutInit>();

			if (Event.LayerId == GfMenuLayerId_Fade)
			{
				This->bInitialized = true;
			}

			break;
		};
		case GfMenuGameEvent_FadeStart::EventType:
		{
			const GfMenuGameEvent_FadeStart& Event = InEvent.As<GfMenuGameEvent_FadeStart>();

			if (Event.Priority < GF_FADE_PRIO_MAX)
			{
				This->bFadeActive[Event.Priority] = true;
			}

			break;
		};
		case GfMenuGameEvent_FadeEnd::EventType:
		{
			const GfMenuGameEvent_FadeEnd& Event = InEvent.As<GfMenuGameEvent_FadeEnd>();

			if (Event.Priority < GF_FADE_PRIO_MAX)
			{
				This->bFadeActive[Event.Priority] = false;
			}

			break;
		};
	}
}

bool GfMenuFade::IsFading(uint8 InPriority)
{
	if (InPriority >= GF_FADE_PRIO_MAX)
	{
		return false;
	}

	return This->bFadeActive[InPriority];
}

void GfMenuFade::SetFade(uint8 InPriority, uint32 InDuration, const mm::Col4& InColor)
{
	GfMenuFadeParams Params;

	Params.Priority = InPriority;
	Params.Duration = InDuration;

	if (InColor.A == 0.0f)
	{
		Params.Color = GetFadeColor(InPriority);
		Params.Color.A = 0.0f;
	}
	else
	{
		Params.Color = InColor;
	}

	GfMenuObjFade::Start(Params);

	This->bFadeActive[InPriority] = true;
}

void GfMenuFade::SetLoading(uint32 InDuration, bool bInEnable)
{
	GfMenuObjFade::DispLoading(bInEnable, InDuration);
}

bool GfMenuFade::IsInitialized()
{
	return This->bInitialized;
}

mm::Col4 GfMenuFade::GetFadeColor(uint8 InPriority)
{
	return GfMenuObjFade::GetFadeColor(InPriority);
}

GfMenuFade::GfMenuFade()
{
	for (uint32 i = 0; i < GF_FADE_PRIO_MAX; ++i)
	{
		bFadeActive[i] = false;
	}

	ui::Manager::Get().CreateLayer(GfMenuLayerId_Fade);
}

GfMenuFade::~GfMenuFade()
{
	This->bInitialized = false;
}
