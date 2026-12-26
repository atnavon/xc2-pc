#pragma once

#include "event.h"

MM_NAMESPACE(event)

class EffectEvaPlayer : public mm::NoCopy
{
public:
	EffectEvaPlayer();
	~EffectEvaPlayer();
	void Update(float InDeltaFrame);
	void Play(event::EffectControl* InControl, const void* InBinData);
	void Stop();

private:
	event::EffectControl* Control = nullptr;
	event::RchaEffect* Animation = nullptr;
	float ElapsedFrame = 0.0f;
	uint32 TriggerFrame = 0;
};

MM_NAMESPACE_END()
