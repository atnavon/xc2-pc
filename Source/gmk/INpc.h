#pragma once

#include "gmk.h"

MM_NAMESPACE(gmk)

class INpc
{
public:
	virtual ~INpc() = default;
	virtual bool INpc_GetCheckPos(mm::Vec3& OutPosition) = 0;
	virtual bool INpc_FindPopPosRot(mm::Vec3& OutPosition, mm::Vec3& OutRotation) = 0;
	virtual void INpc_OnPopGameObj(GfObjHandle InGameObjHandle) = 0;
	virtual void INpc_OnDepopGameObj(GfObjHandle InGameObjHandle) = 0;
};

MM_NAMESPACE_END()
