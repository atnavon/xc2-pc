#pragma once

#include "fw.h"

#include "mm/IntrusiveList.h"

MM_NAMESPACE(fw)

class IAnimControlUpdater
{
public:
	virtual ~IAnimControlUpdater() = default;
	virtual void IAnimControlUpdater_Update(const fw::UpdateInfo& InUpdateInfo) = 0;

protected:
	MM_INTRUSIVE_LIST_OBJ(IAnimControlUpdater);
};

MM_NAMESPACE_END()
