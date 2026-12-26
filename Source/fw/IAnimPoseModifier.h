#pragma once

#include "fw.h"

#include "mm/IntrusiveList.h"

MM_NAMESPACE(fw)

class IAnimPoseModifier
{
public:
	virtual ~IAnimPoseModifier() = default;
	virtual void IAnimPoseModifier_Apply() = 0;

protected:
	MM_INTRUSIVE_LIST_OBJ(IAnimPoseModifier);
};

MM_NAMESPACE_END()
