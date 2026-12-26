#pragma once

#include "event.h"

#include "CmdQueue.h"
#include "EffectCmdLinearColor.h"
#include "EffectCmdLinearPos.h"
#include "EffectCmdLinearRot.h"
#include "EffectCmdPlay.h"
#include "EffectCmdPlayEva.h"
#include "EffectControl.h"
#include "FrameManager.h"

MM_NAMESPACE(event)

class Effect : public mm::NoCopy
{
public:
	explicit Effect(const char* InName);
	virtual ~Effect();
	void Update(const event::FrameInfo& InFrameInfo);
	void Tail();
	void Start();
	void End();
	void Kill();
	void Play(const char* InName, float InDuration, float InSpeed, uint32 InSkip, uint32 InPriority, uint32 InViewIndex);
	void Stop();
	void PlayAnim(const char* InPath, float InDuration);
	void SetCaster(event::AttachActor* InActor);
	void SetMount(event::AttachActor* InActor, const char* InName, const mm::Vec3& InOffset, event::AttachType InAttachType);
	void SetPosition(const mm::Vec3& InPosition);
	void LinearPosition(const mm::Vec3& InPosition, float InDuration, event::Curve InCurve);
	void SetRotation(const mm::Vec3& InRotation);
	void LinearRotation(const mm::Vec3& InRotation, float InDuration, event::Curve InCurve);
	void SetScale(const mm::Vec3& InScale);
	void SetColor(const mm::Col4& InColor);
	void LinearColor(const mm::Col4& InColor, float InDuration, event::Curve InCurve);
	const mm::Vec3& GetPosition() const;
	const mm::Vec3& GetRotation() const;
	const mm::Vec3& GetScale() const;
	const mm::Col4& GetColor() const;
	const event::FrameInfo& GetFrameInfo() const;
	bool IsPlay() const;

private:
	event::EffectControl Control;
	event::FrameInfo FrameInfo;
	event::CmdQueue<6> CmdQueue;
	mm::Str64 Name;
	event::EffectCmdPlay CmdPlay;
	event::EffectCmdPlayEva CmdPlayEva;
	event::EffectCmdLinearPos CmdLinearPos;
	event::EffectCmdLinearRot CmdLinearRot;
	event::EffectCmdLinearColor CmdLinearColor;
};

MM_NAMESPACE_END()
