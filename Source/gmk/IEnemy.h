#pragma once

#include "gmk.h"

MM_NAMESPACE(gmk)

class IEnemy
{
public:
	virtual ~IEnemy() = default;
	virtual bool IEnemy_GetCheckPos(mm::Vec3& OutPosition) = 0;
	virtual bool IEnemy_FindPopPosRot(mm::Vec3& OutPosition, mm::Vec3& OutRotation, GfObjHandle InGameObjHandle, const gmk::EnemyPopTypeInfo& InTypeInfo) = 0;
	virtual bool IEnemy_IsYSnap() = 0;
	virtual bool IEnemy_OnPopGameObj(GfObjHandle InGameObjHandle) = 0;
	virtual void IEnemy_OnCreateGameObjs(uint32 InCount) = 0;
};

MM_NAMESPACE_END()
