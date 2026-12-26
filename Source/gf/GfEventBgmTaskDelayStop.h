#pragma once

#include "gf.h"

#include "GfEventBgm.h"
#include "GfEventBgmTask.h"

MM_NAMESPACE(gf)

class GfEventBgmTaskDelayStop : public GfEventBgmTask
{
public:
	static GfEventBgmTaskDelayStop* Create(const GfEventBgmParams& InParams);

	virtual void Start() override;
	virtual void Cancel() override;
	virtual bool Update(const fw::UpdateInfo& InUpdateInfo) override;

private:
	GfEventBgmParams Params;
	float Duration = 0.0f;
	bool bCancel = false;
};

MM_NAMESPACE_END()
