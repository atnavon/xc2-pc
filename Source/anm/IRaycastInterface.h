#pragma once

#include "anm.h"

MM_NAMESPACE(anm)

class IRaycastInterface
{
public:
	virtual ~IRaycastInterface() = default;
	virtual bool CastRay(const mm::Vec3& InStartPos, const mm::Vec3& InEndPos, mm::Vec3& OutPosition, mm::Vec3& OutNormal) = 0;
};

MM_NAMESPACE_END()
