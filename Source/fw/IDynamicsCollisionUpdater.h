#pragma once

#include "fw.h"

#include "mm/IntrusiveList.h"

MM_NAMESPACE(fw)

class IDynamicsCollisionUpdater
{
public:
	virtual ~IDynamicsCollisionUpdater() = default;
	virtual void IDynamicsCollisionUpdater_Update() = 0;

protected:
	MM_INTRUSIVE_LIST_OBJ(IDynamicsCollisionUpdater);
};

MM_NAMESPACE_END()
