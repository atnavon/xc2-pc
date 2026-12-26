#pragma once

#include "gf.h"

#include "GfComponent.h"

MM_NAMESPACE(gf)

struct GfComWindParams
{
	uint32 LocalWindHitCapacity = 0;
	float Radius = 0.0f;
	bool bGlobal = false;
};

class GfComWind : public GfComponent
{
public:
	MM_RTTI_CHILD(GfComWind, GfComponent);

	GfComWind();
	virtual ~GfComWind() override;
	virtual void Cleanup() override;
	void Setup(const GfComWindParams& InParams);
	fw::WindProbe* GetProbe() const;

private:
	mm::Ref<fw::WindProbe> Probe;
};

MM_NAMESPACE_END()
