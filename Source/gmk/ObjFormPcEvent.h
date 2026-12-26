#pragma once

#include "gmk.h"

#include "Obj.h"

MM_NAMESPACE(gmk)

class ObjFormPcEvent : public gmk::Obj
{
public:
	GMK_CHILD(gmk::Type_FormPcEvent, gmk::bin::ObjFormPc);
	MM_RTTI_CHILD(gmk::ObjFormPcEvent, gmk::Obj);

	ObjFormPcEvent();
	virtual ~ObjFormPcEvent() override;
};

MM_NAMESPACE_END()
