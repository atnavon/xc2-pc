#pragma once

#include "fw.h"

#include "mm/RTTI.h"

MM_NAMESPACE(fw)

class ColiUserData
{
public:
	MM_RTTI(fw::ColiUserData);

	virtual ~ColiUserData() = default;
};

MM_NAMESPACE_END()
