#pragma once

#include "gf.h"

#include "GfComBehavior.h"

MM_NAMESPACE(gf)

struct GfComBehaviorUIParams
{
	bool bEyeBlink = false;
};

class GfComBehaviorUI : public GfComBehavior
{
public:
	MM_RTTI_CHILD(GfComBehaviorUI, GfComBehavior);

	GfComBehaviorUI();
	virtual ~GfComBehaviorUI() override;
	virtual void Update(const fw::UpdateInfo& InUpdateInfo) override;
	virtual void Cleanup() override;
	void Setup(const GfComBehaviorUIParams& InParams);

private:
};

MM_NAMESPACE_END()
