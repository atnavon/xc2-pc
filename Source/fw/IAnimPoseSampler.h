#pragma once

#include "fw.h"

#include "mm/IntrusiveList.h"

MM_NAMESPACE(fw)

class IAnimPoseSampler
{
public:
	virtual ~IAnimPoseSampler() = default;
	virtual void IAnimPoseSampler_Sample() = 0;

protected:
	MM_INTRUSIVE_LIST_OBJ(IAnimPoseSampler);
};

MM_NAMESPACE_END()
