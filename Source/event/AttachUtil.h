#pragma once

#include "event.h"

MM_NAMESPACE(event)

enum AttachType : uint32
{
	AttachType_PosRot,
	AttachType_Pos,
};

class AttachUtil : public mm::NoInstance
{
public:
	static void SetEffectCaster(bool bInEnable, GfObjHandle InGameObjHandle, fw::EffectHandle InEffectHandle);
	static void SetEffectMount(bool bInEnable, GfObjHandle InGameObjHandle, fw::EffectHandle InEffectHandle, const char* InName, const mm::Vec3& InOffset, bool bInBone, event::AttachType InAttachType);
};

MM_NAMESPACE_END()
