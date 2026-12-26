#pragma once

#include "event.h"

#include "mm/Function.h"

MM_NAMESPACE(event)

enum CharaWinkPlayerFlag : uint8
{
	CharaWinkPlayerFlag_DisableWink,
	CharaWinkPlayerFlag_COUNT,
};

MM_ENUM_BITMAP(CharaWinkPlayerFlag, CharaWinkPlayerFlags);

class CharaWinkPlayer : public mm::NoCopy
{
public:
	CharaWinkPlayer();
	~CharaWinkPlayer();
	void Setup(event::CharaWeightPlayer* InWeightPlayer);
	void Cleanup();
	void Update(float InDeltaFrame);
	void SetIdleWink(bool bInEnable);
	void Idle(bool bInNoBlend);
	void Open(bool bInNoBlend);
	void Close(bool bInNoBlend);
	void IdleStart(float InDeltaFrame);
	void IdleWaiting(float InDeltaFrame);
	void IdleWink(float InDeltaFrame);

private:
	event::CharaWeightPlayer* WeightPlayer = nullptr;
	event::CharaWinkPlayerFlags Flags;
	mm::MemberFunction<void(event::CharaWinkPlayer::*)(float)> IdleFunc;
	float IdleRemaining = 0.0f;
};

MM_NAMESPACE_END()
