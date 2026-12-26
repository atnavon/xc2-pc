#pragma once

#include "event.h"

MM_NAMESPACE(event)

class FormUtil : public mm::NoInstance
{
public:
	static uint32 GetReplaceCount(uint32 InFormationId);
	static bool Replace(uint32 InFormationId, uint32 InNpcId);
	static bool Replace(uint32 InFormationId, const mm::Vec3& InPosition, float InRotation);
	static bool Replace(uint32 InFormationId, const mm::Mat44& InMatrix);
};

MM_NAMESPACE_END()
