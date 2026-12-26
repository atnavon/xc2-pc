#pragma once

#include "gmk.h"

#include "Obj.h"

MM_NAMESPACE(gmk)

class ObjTargetPoint : public gmk::Obj
{
public:
	GMK_CHILD(gmk::Type_TargetPoint, gmk::bin::Obj);
	MM_RTTI_CHILD(gmk::ObjTargetPoint, gmk::Obj);

	ObjTargetPoint();
	virtual ~ObjTargetPoint() override;

private:
};

MM_NAMESPACE_END()
