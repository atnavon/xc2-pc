#pragma once

#include "fw.h"

#include "mm/IntrusiveList.h"

MM_NAMESPACE(fw)

class IAnimAfterModifier
{
public:
	virtual ~IAnimAfterModifier() = default;
	virtual void IAnimAfterModifier_Apply() = 0;

protected:
	MM_INTRUSIVE_LIST_OBJ(IAnimAfterModifier);
};

MM_NAMESPACE_END()
