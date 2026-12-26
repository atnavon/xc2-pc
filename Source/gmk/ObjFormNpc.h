#pragma once

#include "gmk.h"

#include "Obj.h"

MM_NAMESPACE(gmk)

class ObjFormNpc : public gmk::Obj
{
public:
	GMK_CHILD(gmk::Type_FormNpc, gmk::bin::ObjFormNpc);
	MM_RTTI_CHILD(gmk::ObjFormNpc, gmk::Obj);

	ObjFormNpc();
	virtual ~ObjFormNpc() override;
};

MM_NAMESPACE_END()
