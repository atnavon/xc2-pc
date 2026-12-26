#pragma once

#include "event.h"

MM_NAMESPACE(event)

class CharaEffEvaPlayer : public mm::NoCopy
{
public:
	CharaEffEvaPlayer();
	~CharaEffEvaPlayer();
	void Update(float InDeltaFrame);
	void Play(GfEventModel* InGameModel, event::CharaEffectPlayer* InEffectPlayer, const void* InBinData);
	void Stop();

private:
	event::RchaCharaEff* Animation = nullptr;
	GfEventModel* GameModel = nullptr;
	event::CharaEffectPlayer* EffectPlayer = nullptr;
	float ElapsedFrame = 0.0f;
};

MM_NAMESPACE_END()
