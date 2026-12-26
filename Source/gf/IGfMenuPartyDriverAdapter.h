#pragma once

#include "gf.h"

MM_NAMESPACE(gf)

class IGfMenuPartyDriverAdapter
{
public:
	virtual ~IGfMenuPartyDriverAdapter() = default;
	virtual void ChangePartyDriver(uint32 InPartyIndex) = 0;
};

MM_NAMESPACE_END()
