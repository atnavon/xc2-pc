#pragma once

#include "gf.h"

#include "fw/ColiUserData.h"

#include "mm/RTTI.h"

MM_NAMESPACE(gf)

class GfFieldPartsColiUserData : public fw::ColiUserData
{
public:
	MM_RTTI_CHILD(GfFieldPartsColiUserData, fw::ColiUserData);

	GfFieldPartsColiUserData();
	void SetObjHandle(GfObjHandle InObjHandle);
	GfObjHandle GetObjHandle() const;

private:
	GfObjHandle ObjHandle;
};

MM_NAMESPACE_END()
