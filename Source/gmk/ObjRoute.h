#pragma once

#include "gmk.h"

#include "Obj.h"

MM_NAMESPACE(gmk)

class ObjRoute : public gmk::Obj
{
public:
	GMK_CHILD(gmk::Type_Route, gmk::bin::ObjRoute);
	MM_RTTI_CHILD(gmk::ObjRoute, gmk::Obj);

	ObjRoute();
	virtual ~ObjRoute() override;
	virtual bool IsValid() const override;
	virtual gmk::IObjList* GetPointList() const;
	gmk::ObjRoutePoint* GetPoint(uint32 InIndex) const;
	uint32 GetPointCount() const;
	bool GetPointPos(mm::Vec3& OutPos, uint32 InIndex) const;
	bool GetNearestPos(mm::Vec3& OutPos, const mm::Vec3& InPos) const;
	float GetMaxCurveLength() const;
	bool IsClosed() const;

private:
};

MM_NAMESPACE_END()
