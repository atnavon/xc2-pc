#pragma once

#include "event.h"

#include "FadePlanner.h"
#include "IManager.h"

#include "mm/Singleton.h"

MM_NAMESPACE(event)

enum FadeManagerFlag : uint8
{
	FadeManagerFlag_FadeDisable,
	FadeManagerFlag_COUNT,
};

MM_ENUM_BITMAP(FadeManagerFlag, FadeManagerFlags);

class FadeManager : public event::IManager, public mm::Singleton<event::FadeManager>
{
public:
	FadeManager();
	virtual ~FadeManager() override;
	virtual void IManager_OnMessage(event::MessageType InType) override;
	void Update();
	void Clear();
	void Play(bool bInOut, uint32 InDuration, uint8 InPriority, const mm::Col4* InColor);
	void PlayEventSkip(bool bInOut, uint32 InDuration);
	void Plan(event::FadePlannerType InType, bool bInEnable, uint32 InDuration, uint32 InDelay, uint8 InPriority, const mm::Col4& InColor);
	void Request(event::FadePlannerType InType);
	bool IsFadeDisable() const;
	bool IsFading() const;
	bool IsFadingEventSkip() const;

private:
	event::FadeManagerFlags Flags;
	event::FadePlanner Planner;
	bool bEventSkipFadeOut = false;
};

MM_NAMESPACE_END()
