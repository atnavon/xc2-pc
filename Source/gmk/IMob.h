#pragma once

#include "gmk.h"

MM_NAMESPACE(gmk)

class IMob
{
public:
	virtual ~IMob() = default;
	virtual bool IMob_GetCheckPos(mm::Vec3& OutPosition) = 0;
	virtual bool IMob_FindPopPosRot(mm::Vec3& OutPosition, mm::Vec3& OutRotation) = 0;
	virtual void IMob_OnPopGameObj(GfObjHandle InGameObjHandle) = 0;
	virtual void IMob_OnCreateGameObjs(uint32 InCount) = 0;
};

MM_NAMESPACE_END()
