#pragma once

#include "gf.h"

#include "fw/Transform.h"

#include "mm/InlineString.h"

MM_NAMESPACE(gf)

class GfObjProperty : public mm::NoCopy
{
public:
	static GfObjProperty* Create(GfObjHandle InObjHandle);

	explicit GfObjProperty(GfObjHandle InObjHandle);
	~GfObjProperty();
	GfObjPropertyDriver* AsDriver();
	GfObjPropertyBlade* AsBlade();
	GfObjPropertyEnemy* AsEnemy();

	GfObjHandle ObjHandle;
	GfObjPropertyCharacter* Character = nullptr;
	GfObjPropertyPc* Pc = nullptr;
	fw::Transform WorldTransform;
	mm::Str64 Name;
};

MM_NAMESPACE_END()
