#pragma once

#include "gf.h"

#include "GfComBehavior.h"

MM_NAMESPACE(gf)

class GfComBehaviorMapPart : public GfComBehavior
{
public:
	MM_RTTI_CHILD(GfComBehaviorMapPart, GfComBehavior);

	GfComBehaviorMapPart();
	virtual ~GfComBehaviorMapPart() override;
	virtual void Update(const fw::UpdateInfo& InUpdateInfo) override;
	GfFieldPartAnimInfo* GetBoundPartInfo();
};

MM_NAMESPACE_END()
