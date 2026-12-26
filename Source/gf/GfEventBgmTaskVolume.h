#pragma once

#include "gf.h"

#include "GfEventBgm.h"
#include "GfEventBgmTask.h"

MM_NAMESPACE(gf)

class GfEventBgmTaskVolume : public GfEventBgmTask
{
public:
	static GfEventBgmTaskVolume* Create(const GfEventBgmParams& InParams);

	virtual bool IsVolumeTask() const override;
	virtual void Start() override;
	virtual void Cancel() override;
	virtual bool Update(const fw::UpdateInfo& InUpdateInfo) override;

private:
	float Volume = 0.0f;
	float Remaining = 0.0f;
	bool bCancel = false;
};

MM_NAMESPACE_END()
