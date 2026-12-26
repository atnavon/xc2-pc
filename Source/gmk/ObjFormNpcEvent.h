#pragma once

#include "gmk.h"

#include "Obj.h"

MM_NAMESPACE(gmk)

class ObjFormNpcEvent : public gmk::Obj
{
public:
	GMK_CHILD(gmk::Type_FormNpcEvent, gmk::bin::ObjFormNpc);
	MM_RTTI_CHILD(gmk::ObjFormNpcEvent, gmk::Obj);

	ObjFormNpcEvent();
	virtual ~ObjFormNpcEvent() override;
};

MM_NAMESPACE_END()
