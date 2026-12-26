#pragma once

#include "gmk.h"

#include "Obj.h"

MM_NAMESPACE(gmk)

class ObjFieldVolume : public gmk::Obj
{
public:
	GMK_CHILD(gmk::Type_FieldVolume, gmk::bin::Obj);
	MM_RTTI_CHILD(gmk::ObjFieldVolume, gmk::Obj);

	ObjFieldVolume();
	virtual ~ObjFieldVolume() override;
};

MM_NAMESPACE_END()
