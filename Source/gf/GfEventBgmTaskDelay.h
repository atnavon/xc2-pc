#pragma once

#include "gf.h"

#include "GfEventBgm.h"
#include "GfEventBgmTask.h"

MM_NAMESPACE(gf)

class GfEventBgmTaskDelay : public GfEventBgmTask
{
public:
	static GfEventBgmTaskDelay* Create(const GfEventBgmParams& InParams);

	virtual bool IsPlayTask() const override;
	virtual void Start() override;
	virtual void Cancel() override;
	virtual bool Update(const fw::UpdateInfo& InUpdateInfo) override;

private:
	GfEventBgmParams Params;
	bool bCancel = false;
};

MM_NAMESPACE_END()
