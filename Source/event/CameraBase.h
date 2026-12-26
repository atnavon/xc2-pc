#pragma once

#include "event.h"

MM_NAMESPACE(event)

class CameraBase : public mm::NoCopy
{
public:
	static float FocalToFov(float InFov);
	static float FovToFocal(float InFocal);

	explicit CameraBase(bool bInFocal);
	virtual ~CameraBase();
	virtual void Update(const event::FrameInfo& InFrameInfo);
	virtual void Tail();
	void SetPosition(const mm::Vec3& InPosition);
	void SetTarget(const mm::Vec3& InTarget);
	void SetRoll(float InRoll);
	void SetFov(float InFov);
	void SetNear(float InNear);
	void SetFar(float InFar);
	void SetFocal(bool bInFocal);
	mm::Vec3 GetPosition() const;
	mm::Vec3 GetTarget() const;
	float GetRoll() const;
	float GetFov() const;
	float GetNear() const;
	float GetFar() const;
	bool IsFocal() const;

protected:
	mm::Vec3 Position = mm::Vec3(0.0f, 1.0f, 2.0f);
	mm::Vec3 Target = mm::Vec3(0.0f, 1.0f, 1.0f);
	float Roll = 0.0f;
	float Fov = 40.0f;
	float Near = 0.5f;
	float Far = 40000.0f;
	bool bFocal = false;
};

MM_NAMESPACE_END()
