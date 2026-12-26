#pragma once

#include "gmk.h"

#include "Obj.h"

MM_NAMESPACE(gmk)

class ObjSquadMember : public gmk::Obj
{
public:
	GMK_CHILD(gmk::Type_SquadMember, gmk::bin::ObjSquadMember);
	MM_RTTI_CHILD(gmk::ObjSquadMember, gmk::Obj);

	ObjSquadMember();
	virtual ~ObjSquadMember() override;
};

MM_NAMESPACE_END()
