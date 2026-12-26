#pragma once

#include "gf.h"

MM_NAMESPACE(gf)

class GfEventBgmTask : public mm::NoCopy
{
public:
	virtual ~GfEventBgmTask();
	virtual bool IsVolumeTask() const;
	virtual bool IsPlayTask() const;
	virtual void Start() = 0;
	virtual void Cancel() = 0;
	virtual bool Update(const fw::UpdateInfo& InUpdateInfo) = 0;
};

MM_NAMESPACE_END()
