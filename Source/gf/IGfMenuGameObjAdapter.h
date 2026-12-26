#pragma once

#include "gf.h"

MM_NAMESPACE(gf)

class IGfMenuGameObjAdapter
{
public:
	virtual ~IGfMenuGameObjAdapter() = default;
	virtual void ChangeGameObj(GfObjHandle InObjHandle) = 0;
};

MM_NAMESPACE_END()
