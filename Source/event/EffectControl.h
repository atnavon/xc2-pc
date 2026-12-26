#pragma once

#include "event.h"

#include "AttachUtil.h"

#include "mm/InlineString.h"
#include "mm/InlineVector.h"

MM_NAMESPACE(event)

class EffectControl : public mm::NoCopy
{
public:
	EffectControl();
	~EffectControl();
	void Create(const char* InName, uint32 InViewIndex);
	void Destroy();
	void Update();
	void Generate();
	void Kill();
	void Dead();
	void SetCaster(event::AttachActor* InActor);
	void SetMount(event::AttachActor* InActor, const char* InName, const mm::Vec3& InOffset, event::AttachType InAttachType);
	void SetPosition(const mm::Vec3& InPosition);
	void SetRotation(const mm::Vec3& InRotation);
	void SetScale(const mm::Vec3& InScale);
	void SetColor(const mm::Col4& InColor);
	void SetSpeed(float InSpeed);
	void SetSkip(uint32 InSkip);
	void SetPriority(uint32 InPriority);
	const char* GetName() const;
	const mm::Vec3& GetPosition() const;
	const mm::Vec3& GetRotation() const;
	const mm::Vec3& GetScale() const;
	const mm::Col4& GetColor() const;
	bool IsPlay() const;

private:
	mm::Str64 Name;
	fw::EffectHandle PendingAddEffectHandle;
	mm::InlineVector<fw::EffectHandle, 64> EffectHandles;
	uint32 ViewIndex = 0;
	float Speed = 0.0f;
	uint32 Skip = 0;
	uint32 Priority = 0;
	mm::Vec3 Position = mm::Vec3::Zero;
	mm::Vec3 Rotation = mm::Vec3::Zero;
	mm::Vec3 Scale = mm::Vec3::One;
	mm::Col4 Color = mm::Col4::White;
	event::AttachActor* CasterActor = nullptr;
	event::AttachActor* MountActor = nullptr;
	mm::Str32 MountName;
	mm::Vec3 MountOffset = mm::Vec3::Zero;
	bool bMountBone = false;
	event::AttachType MountAttachType = event::AttachType_PosRot;
};

MM_NAMESPACE_END()
