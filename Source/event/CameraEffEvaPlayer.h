#pragma once

#include "event.h"

MM_NAMESPACE(event)

class CameraEffEvaPlayer : public mm::NoCopy
{
public:
	CameraEffEvaPlayer();
	~CameraEffEvaPlayer();
	void Update(float InDeltaFrame);
	void Play(const void* InBinData);
	void Stop();

private:
	event::RchaCameraEff* Animation = nullptr;
	float ElapsedFrame = 0.0f;
};

MM_NAMESPACE_END()
