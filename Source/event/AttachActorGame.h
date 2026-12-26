#pragma once

#include "event.h"

#include "AttachActor.h"

MM_NAMESPACE(event)

class AttachActorGame : public event::AttachActor
{
public:
	explicit AttachActorGame(const char* InName, GfObjHandle InGameObjHandle);
	virtual ~AttachActorGame() override;
	virtual void SetEffectCaster(bool bInEnable, fw::EffectHandle InEffectHandle) override;
	virtual void SetEffectMount(bool bInEnable, fw::EffectHandle InEffectHandle, const char* InName, const mm::Vec3& InOffset, bool bInBone, event::AttachType InAttachType) override;
};

MM_NAMESPACE_END()
