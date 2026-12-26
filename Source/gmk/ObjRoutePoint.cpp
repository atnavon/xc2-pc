#include "ObjRoutePoint.h"

#include "Binary.h"

gmk::ObjRoutePoint::ObjRoutePoint()
{
}

gmk::ObjRoutePoint::~ObjRoutePoint()
{
}

mm::Vec3 gmk::ObjRoutePoint::GetPointPos() const
{
	const gmk::bin::ObjRoutePoint& BinPoint = GetBinData();

	return BinPoint.Position;
}

mm::Vec3 gmk::ObjRoutePoint::GetPointPos(float InSideFactor) const
{
	return GetPointPos() + (GetPointSide() * InSideFactor);
}

mm::Vec3 gmk::ObjRoutePoint::GetPointSide() const
{
	const gmk::bin::ObjRoutePoint& BinPoint = GetBinData();

	return BinPoint.Width;
}
