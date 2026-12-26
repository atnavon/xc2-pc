#include "ObjRoute.h"

#include "Binary.h"
#include "IObjList.h"
#include "ObjRoutePoint.h"
#include "Set.h"

gmk::ObjRoute::ObjRoute()
{
}

gmk::ObjRoute::~ObjRoute()
{
}

bool gmk::ObjRoute::IsValid() const
{
	if (not gmk::Obj::IsValid())
	{
		return false;
	}

	gmk::IObjList* PointList = GetPointList();

	if (not PointList)
	{
		return false;
	}

	if (PointList->GetObjCount() == 0)
	{
		return false;
	}

	return true;
}

gmk::IObjList* gmk::ObjRoute::GetPointList() const
{
	return GetSet()->GetList(gmk::Type_RoutePoint);
}

gmk::ObjRoutePoint* gmk::ObjRoute::GetPoint(uint32 InIndex) const
{
	gmk::IObjList* PointList = GetPointList();

	if (not PointList)
	{
		return nullptr;
	}

	uint32 ObjIndex = GetBinData().PointIndexStart + InIndex;

	if (ObjIndex >= PointList->GetObjCount())
	{
		return nullptr;
	}

	return PointList->GetObj(ObjIndex)->As<gmk::ObjRoutePoint>();
}

uint32 gmk::ObjRoute::GetPointCount() const
{
	const gmk::bin::ObjRoute& BinRoute = GetBinData();

	return BinRoute.PointIndexEnd - BinRoute.PointIndexStart;
}

bool gmk::ObjRoute::GetPointPos(mm::Vec3& OutPos, uint32 InIndex) const
{
	gmk::ObjRoutePoint* Point = GetPoint(InIndex);

	if (not Point)
	{
		return false;
	}

	if (not Point->IsValid())
	{
		return false;
	}

	OutPos = Point->GetPointPos();

	return true;
}

bool gmk::ObjRoute::GetNearestPos(mm::Vec3& OutPos, const mm::Vec3& InPos) const
{
	uint32 PointCount = GetPointCount();

	if (PointCount <= 1)
	{
		return false;
	}

	mm::Vec3 LineStart;

	if (not GetPointPos(LineStart, 0))
	{
		return false;
	}

	float BestDistanceSqr = MM_LARGE_FLOAT;

	for (uint32 i = 1; i < PointCount; ++i)
	{
		mm::Vec3 LineEnd;

		if (not GetPointPos(LineEnd, i))
		{
			return false;
		}

		mm::Vec3 NearestPos;

		mm::Math::ClosestPointLinePoint(NearestPos, LineStart, LineEnd, InPos);

		float DistanceSqr = mm::Vec3::DistanceSqr(InPos, NearestPos);

		if (DistanceSqr < BestDistanceSqr)
		{
			OutPos = NearestPos;

			BestDistanceSqr = DistanceSqr;
		}

		LineStart = LineEnd;
	}

	return true;
}

float gmk::ObjRoute::GetMaxCurveLength() const
{
	const gmk::bin::ObjRoute& BinRoute = GetBinData();

	return BinRoute.MaxCurveLength;
}

bool gmk::ObjRoute::IsClosed() const
{
	const gmk::bin::ObjRoute& BinRoute = GetBinData();

	return BinRoute.Flags & gmk::bin::RouteFlag_Closed;
}
