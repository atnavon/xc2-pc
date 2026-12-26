#pragma once

#include "fw.h"

#include "mm/RefObj.h"
#include "mm/RTTI.h"

#include "skd/IForceInterface.h"

MM_NAMESPACE(fw)

class DynamicsForceCalculator : public mm::RefObj, public skd::IForceInterface
{
public:
	MM_RTTI(fw::DynamicsForceCalculator);

	explicit DynamicsForceCalculator(mm::MemHandle InMemHandle)
		: mm::RefObj(InMemHandle)
	{
	}
};

MM_NAMESPACE_END()
