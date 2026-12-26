#pragma once

#include "gf.h"

MM_NAMESPACE(gf)

class IGfMenuPartyBladeAdapter
{
public:
	virtual ~IGfMenuPartyBladeAdapter() = default;
	virtual void ChangePartyBlade(uint32 InPartyIndex, uint32 InBladeSlot) = 0;
};

MM_NAMESPACE_END()
