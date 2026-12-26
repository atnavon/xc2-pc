#pragma once

#include "event.h"

#include "Object.h"
#include "PosAxis.h"
#include "RotAxis.h"

MM_NAMESPACE(event)

class ObjectEffect : public event::Object
{
public:
	explicit ObjectEffect(const char* InName);
	virtual ~ObjectEffect() override;
	virtual void Start() override;
	virtual void End() override;
	virtual void Update() override;
	virtual void Tail() override;
	void Play(const char* InName, float InDuration, float InSpeed, uint32 InSkip, uint32 InPriority, uint32 InViewIndex);
	void Stop();
	void SetCaster(event::AttachActor* InActor);
	void SetMount(event::AttachActor* InActor, const char* InName, const mm::Vec3& InOffset, event::AttachType InAttachType);
	void SetPosition(const event::PosAxis& InPosAxis);
	void LinearPosition(const event::PosAxis& InPosAxis, float InDuration, event::Curve InCurve);
	void SetRotation(const event::RotAxis& InRotAxis);
	void LinearRotation(const event::RotAxis& InRotAxis, float InDuration, event::Curve InCurve);
	void SetScale(const mm::Vec3& InScale);
	void SetColor(const mm::Col4& InColor);
	void LinearColor(const mm::Col4& InColor, float InDuration, event::Curve InCurve);
	event::PosAxis GetPosAxis() const;
	event::RotAxis GetRotAxis() const;
	event::Effect* GetEffect() const;
	bool IsPlay() const;

private:
	event::Effect* Effect = nullptr;
	event::PosAxis PosAxis;
	event::RotAxis RotAxis;
};

MM_NAMESPACE_END()
