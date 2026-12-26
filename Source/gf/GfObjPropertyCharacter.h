#pragma once

#include "gf.h"

MM_NAMESPACE(gf)

class GfObjPropertyCharacter : public mm::NoCopy
{
public:
	uint32 HpMax = 0;
	uint32 Hp = 0;
	uint16 Level = 0;
	GfObjHandle TargetObjHandle;
	bool bBattle = false;
};

MM_NAMESPACE_END()
