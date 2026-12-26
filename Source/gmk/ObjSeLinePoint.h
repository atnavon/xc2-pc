#pragma once

#include "gmk.h"

#include "Obj.h"

MM_NAMESPACE(gmk)

class ObjSeLinePoint : public gmk::Obj
{
public:
	GMK_CHILD(gmk::Type_SeLinePoint, gmk::bin::ObjSeLinePoint);
	MM_RTTI_CHILD(gmk::ObjSeLinePoint, gmk::Obj);

	ObjSeLinePoint();
	virtual ~ObjSeLinePoint() override;
};

MM_NAMESPACE_END()
