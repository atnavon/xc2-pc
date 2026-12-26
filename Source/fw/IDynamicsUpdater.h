#pragma once

#include "fw.h"

#include "mm/IntrusiveList.h"

MM_NAMESPACE(fw)

class IDynamicsUpdater
{
public:
	virtual ~IDynamicsUpdater() = default;
	virtual void IDynamicsUpdater_Update(const fw::UpdateInfo& InUpdateInfo) = 0;

protected:
	MM_INTRUSIVE_LIST_OBJ(IDynamicsUpdater);
};

MM_NAMESPACE_END()
