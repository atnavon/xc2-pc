#pragma once

#include "gf.h"

#include "GfSingleton.h"

MM_NAMESPACE(gf)

UI_EVENT1(GfMenuGameEvent_FadeStart, 10, uint8, Priority);
UI_EVENT1(GfMenuGameEvent_FadeEnd, 11, uint8, Priority);

inline constexpr uint32 GF_FADE_PRIO_MAX = 3;

class GfMenuFade : public GfSingleton<GfMenuFade>
{
public:
	static void ReceiveUIEvent(const ui::GameEvent& InEvent, ui::ObjHandle InObjHandle);
	static bool IsFading(uint8 InPriority);
	static void SetFade(uint8 InPriority, uint32 InDuration, const mm::Col4& InColor);
	static void SetLoading(uint32 InDuration, bool bInEnable);
	static bool IsInitialized();
	static mm::Col4 GetFadeColor(uint8 InPriority);

	GfMenuFade();
	virtual ~GfMenuFade() override;

private:
	bool bInitialized = false;
	bool bFadeActive[GF_FADE_PRIO_MAX] = {};
};

MM_NAMESPACE_END()
