#pragma once

#include "event.h"

#include "mm/InlineString.h"

MM_NAMESPACE(event)

class AttachActor : public mm::NoCopy
{
public:
	explicit AttachActor(const char* InName);
	explicit AttachActor(const char* InName, GfObjHandle InGameObjHandle);
	virtual ~AttachActor();
	virtual void SetGameObjHandle(GfObjHandle InGameObjHandle);
	virtual void SetEffectCaster(bool bInEnable, fw::EffectHandle InEffectHandle) = 0;
	virtual void SetEffectMount(bool bInEnable, fw::EffectHandle InEffectHandle, const char* InName, const mm::Vec3& InOffset, bool bInBone, event::AttachType InAttachType) = 0;
	virtual bool GetBoneMatrixGlobal(mm::Mat44& OutMatrix, const char* InBoneName) const;
	virtual bool GetBoneMatrix(mm::Mat44& OutMatrix, const char* InBoneName) const;
	void SetWorldMatrix(const mm::Mat44& InMatrix);
	bool HasBone(const char* InBoneName) const;

protected:
	mm::Str64 Name;
	GfObjHandle GameObjHandle;
	mm::Mat44 WorldMatrix = mm::Mat44::Identity;
};

MM_NAMESPACE_END()
