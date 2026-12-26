#pragma once

#include "event.h"

#include "AttachActor.h"

#include "mm/InlineVector.h"

MM_NAMESPACE(event)

struct AttachActorEffectMountInfo
{
	fw::EffectHandle EffectHandle;
	mm::Str32 Name;
	mm::Vec3 Offset = mm::Vec3::Zero;
	bool bBone = false;
	event::AttachType AttachType = {};
};

struct AttachActorEffectCasterInfo
{
	fw::EffectHandle EffectHandle;
};

class AttachActorCutscene : public event::AttachActor
{
public:
	explicit AttachActorCutscene(const char* InName);
	virtual ~AttachActorCutscene() override;
	virtual void SetGameObjHandle(GfObjHandle InGameObjHandle) override;
	virtual void SetEffectCaster(bool bInEnable, fw::EffectHandle InEffectHandle) override;
	virtual void SetEffectMount(bool bInEnable, fw::EffectHandle InEffectHandle, const char* InName, const mm::Vec3& InOffset, bool bInBone, event::AttachType InAttachType) override;

private:
	mm::InlineVector<event::AttachActorEffectCasterInfo*, 128> EffectCasterInfos;
	mm::InlineVector<event::AttachActorEffectMountInfo*, 128> EffectMountInfos;
};

MM_NAMESPACE_END()
