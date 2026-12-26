#pragma once

#include "gmk.h"

#include "Obj.h"

MM_NAMESPACE(gmk)

class ObjSquadLeader : public gmk::Obj
{
public:
	GMK_CHILD(gmk::Type_SquadLeader, gmk::bin::ObjSquadLeader);
	MM_RTTI_CHILD(gmk::ObjSquadLeader, gmk::Obj);

	ObjSquadLeader();
	virtual ~ObjSquadLeader() override;
	gmk::ListSquadMember* GetMemberList() const;
	bool IsFormation() const;
};

MM_NAMESPACE_END()
