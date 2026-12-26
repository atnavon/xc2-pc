#pragma once

#include "gmk.h"

#include "Obj.h"

MM_NAMESPACE(gmk)

class ObjFormPc : public gmk::Obj
{
public:
	GMK_CHILD(gmk::Type_FormPc, gmk::bin::ObjFormPc);
	MM_RTTI_CHILD(gmk::ObjFormPc, gmk::Obj);

	ObjFormPc();
	virtual ~ObjFormPc() override;
};

MM_NAMESPACE_END()
