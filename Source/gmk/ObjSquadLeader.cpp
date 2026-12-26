#include "ObjSquadLeader.h"

#include "ListSquadMember.h"
#include "Set.h"

gmk::ObjSquadLeader::ObjSquadLeader()
{
}

gmk::ObjSquadLeader::~ObjSquadLeader()
{
}

gmk::ListSquadMember* gmk::ObjSquadLeader::GetMemberList() const
{
	return mm::BaseCast<gmk::ListSquadMember>(GetSet()->GetList(gmk::Type_SquadMember));
}

bool gmk::ObjSquadLeader::IsFormation() const
{
	return GetBinData().Type == gmk::bin::SquadType_Formation;
}
