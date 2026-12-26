#pragma once

#include "event.h"

#include "FadeUpdater.h"

#include "gf/GfMenuFade.h"

#include "mm/Singleton.h"

MM_NAMESPACE(event)

enum FadeControlFlag : uint8
{
	FadeControlFlag_EventSkipFadeOut,
	FadeControlFlag_COUNT,
};

MM_ENUM_BITMAP(FadeControlFlag, FadeControlFlags);

class FadeControl : public mm::Singleton<event::FadeControl>
{
public:
	FadeControl();
	virtual ~FadeControl() override;
	void Update();
	void Clear();
	void FadeIn(uint32 InDuration);
	void FadeOut(uint32 InDuration, uint8 InPriority, const mm::Col4* InColor);
	void FadeInEventSkip(uint32 InDuration);
	void FadeOutEventSkip(uint32 InDuration);
	bool IsFading() const;
	bool IsFading(uint8 InPriority) const;

private:
	event::FadeControlFlags Flags;
	event::FadeUpdater Updaters[GF_FADE_PRIO_MAX];
};

MM_NAMESPACE_END()
