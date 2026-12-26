#pragma once

#include "gmk.h"

#include "ObjRoutePoint.h"

MM_NAMESPACE(gmk)

class ObjRoutedEnemyPoint : public gmk::ObjRoutePoint
{
public:
	GMK_CHILD(gmk::Type_RoutedEnemyPoint, gmk::bin::ObjRoutedEnemyPoint);
	MM_RTTI_CHILD(gmk::ObjRoutedEnemyPoint, gmk::ObjRoutePoint);

	ObjRoutedEnemyPoint();
	virtual ~ObjRoutedEnemyPoint() override;
	bool IsWaitIdle() const;
	bool IsIdleTurn() const;
	float GetIdleTurnAngle() const;
	uint8 GetIdleType() const;
	float GetIdleDuration() const;

private:
};

MM_NAMESPACE_END()
