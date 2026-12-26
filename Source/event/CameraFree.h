#pragma once

#include "event.h"

#include "CameraBase.h"

MM_NAMESPACE(event)

class CameraFree : public event::CameraBase
{
public:
	explicit CameraFree(bool bInFocal, bool bInStream);
	virtual ~CameraFree() override;
	virtual void Update(const event::FrameInfo& InFrameInfo) override;
	void Tumble(const mm::Vec2& InMoveAmount, bool bInOrbit);
	void Track(const mm::Vec2& InMoveAmount, bool bInOrbit);
	void Dolly(const mm::Vec2& InMoveAmount, bool bInOrbit);

private:
	float Speed = 5.0f;
};

MM_NAMESPACE_END()
