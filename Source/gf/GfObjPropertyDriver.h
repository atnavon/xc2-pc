#pragma once

#include "gf.h"

#include "GfObjProperty.h"
#include "GfObjPropertyCharacter.h"
#include "GfObjPropertyPc.h"

MM_NAMESPACE(gf)

class GfObjPropertyDriver : public GfObjProperty
{
public:
	explicit GfObjPropertyDriver(GfObjHandle InObjHandle);
	~GfObjPropertyDriver();

	uint32 HateEnemyCount = 0;

private:
	GfObjPropertyCharacter CharacterStorage;
	GfObjPropertyPc PcStorage;
};

MM_NAMESPACE_END()
