#pragma once

#include "gmk.h"

#include "Obj.h"

MM_NAMESPACE(gmk)

class ObjRoutePoint : public gmk::Obj
{
public:
	GMK_CHILD(gmk::Type_RoutePoint, gmk::bin::ObjRoutePoint);
	MM_RTTI_CHILD(gmk::ObjRoutePoint, gmk::Obj);

	ObjRoutePoint();
	virtual ~ObjRoutePoint() override;
	mm::Vec3 GetPointPos() const;
	mm::Vec3 GetPointPos(float InSideFactor) const;
	mm::Vec3 GetPointSide() const;

private:
};

MM_NAMESPACE_END()
