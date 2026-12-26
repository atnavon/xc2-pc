#pragma once

#include "fw.h"

MM_NAMESPACE(fw)

class IGroundIKInterface
{
public:
	virtual ~IGroundIKInterface() = default;
	virtual const mm::Plane* IGroundIKInterface_GetPlane() const = 0;
	virtual const mm::Plane* IGroundIKInterface_GetPlane(uint32 InGroundIndex) const = 0;
	virtual const mm::Vec3* IGroundIKInterface_GetPos() const = 0;
	virtual const mm::Vec3* IGroundIKInterface_GetPos(uint32 InGroundIndex) const = 0;
};

MM_NAMESPACE_END()
