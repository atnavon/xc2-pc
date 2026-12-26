#pragma once

#include "gf.h"

MM_NAMESPACE(gf)

class IGfMenuCharDataAdapter
{
public:
	virtual ~IGfMenuCharDataAdapter() = default;
	virtual void ChangeCharData(GfObjType InObjType, uint32 InObjId) = 0;
};

MM_NAMESPACE_END()
