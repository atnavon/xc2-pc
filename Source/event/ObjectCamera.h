#pragma once

#include "event.h"

#include "Object.h"
#include "PosAxis.h"
#include "TarAxis.h"

MM_NAMESPACE(event)

class ObjectCamera : public event::Object
{
public:
	explicit ObjectCamera(const char* InName, uint32 InViewIndex);
	virtual ~ObjectCamera() override;
	virtual void Start() override;
	virtual void End() override;
	virtual void Update() override;
	virtual void Tail() override;
	void SetPosition(const event::PosAxis& InPosAxis, event::Curve InCurve);
	void MovePosition(const event::PosAxis& InPosAxis, float InDuration, event::Curve InCurve);
	void SetFollowPosition(bool bInEnable);
	void SetTarget(const event::TarAxis& InTarAxis, event::Curve InCurve);
	void MoveTarget(const event::TarAxis& InTarAxis, float InDuration, event::Curve InCurve);
	void SetFollowTarget(bool bInEnable);
	void SetRoll(float InRoll, event::Curve InCurve);
	void MoveRoll(float InRoll, float InDuration, event::Curve InCurve);
	void SetFov(float InFov, event::Curve InCurve);
	void MoveFov(float InFov, float InDuration, event::Curve InCurve);
	void SetCutName(const char* InName);
	void PlayMotion(const char* InPath, const mm::Vec3& InOffset);
	void StopMotion();
	event::PosAxis GetPosAxis() const;
	event::TarAxis GetTarAxis() const;
	float GetRoll() const;
	float GetFov() const;
	const char* GetCutName() const;
	event::Camera* GetCamera() const;

private:
	uint32 ViewIndex = 0;
	event::Camera* Camera = nullptr;
	event::PosAxis PosAxis;
	event::TarAxis TarAxis;
	mm::Str64 CutName;
};

MM_NAMESPACE_END()
