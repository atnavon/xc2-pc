#include "GfSmallCom.h"

#include "GfReqSmallComManager.h"

GfSmallCom::GfSmallCom(GfSmallComType InType, GfSmallComGroup InGroup)
	: Type(InType)
	, Group(InGroup)
{
	Handle = GfReqSmallComManager::AllocateHandle();
}

GfObjHandle GfSmallCom::GetObjHandle() const
{
	return GfObjHandle();
}

GfSmallComHandle GfSmallCom::GetHandle() const
{
	return Handle;
}

GfSmallComType GfSmallCom::GetType() const
{
	return Type;
}

GfSmallComGroup GfSmallCom::GetGroup() const
{
	return Group;
}
