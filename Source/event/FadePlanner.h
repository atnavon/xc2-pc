#pragma once

#include "event.h"

MM_NAMESPACE(event)

enum FadePlannerType : uint32
{
	FadePlannerType_StartFadeOut,
	FadePlannerType_StartFadeIn,
	FadePlannerType_EndFadeOut,
	FadePlannerType_EndFadeIn,
	FadePlannerType_COUNT,
};

enum FadePlannerFlag : uint8
{
	FadePlannerFlag_Enable,
	FadePlannerFlag_Play,
	FadePlannerFlag_Delay,
	FadePlannerFlag_COUNT,
};

MM_ENUM_BITMAP(FadePlannerFlag, FadePlannerFlags);

struct FadePlannerInfo
{
	event::FadePlannerFlags Flags;
	uint32 Duration = 0;
	uint32 Delay = 0;
	uint8 Priority = 0;
	mm::Col4 Color = mm::Col4::Black;
	float RemainingDelayTime = 0.0f;
};

class FadePlanner : public mm::NoCopy
{
public:
	FadePlanner();
	~FadePlanner();
	void Update(float InDeltaTime);
	void Clear();
	void Plan(event::FadePlannerType InType, bool bInEnable, uint32 InDuration, uint32 InDelay, uint8 InPriority, const mm::Col4& InColor);
	void Request(event::FadePlannerType InType);
	void Play(event::FadePlannerType InType);

private:
	event::FadePlannerInfo FadeInfos[event::FadePlannerType_COUNT];
};

MM_NAMESPACE_END()
