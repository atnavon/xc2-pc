#pragma once

#include "event.h"

MM_NAMESPACE(event)

class CameraEvaPlayer : public mm::NoCopy
{
public:
	CameraEvaPlayer();
	~CameraEvaPlayer();
	void Update(float InDeltaFrame);
	void Play(event::CameraBase* InCamera, const void* InBinData, const mm::Vec3& InOffset);
	void Stop();

private:
	event::CameraBase* Camera = nullptr;
	event::RchaCamera* Animation = nullptr;
	float ElapsedFrame = 0.0f;
	mm::Vec3 Offset = mm::Vec3::Zero;
	uint32 CurNearFarId = 0;
};

MM_NAMESPACE_END()
