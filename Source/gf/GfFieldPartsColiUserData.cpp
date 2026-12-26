#include "GfFieldPartsColiUserData.h"

GfFieldPartsColiUserData::GfFieldPartsColiUserData()
{
}

void GfFieldPartsColiUserData::SetObjHandle(GfObjHandle InObjHandle)
{
	ObjHandle = InObjHandle;
}

GfObjHandle GfFieldPartsColiUserData::GetObjHandle() const
{
	return ObjHandle;
}
