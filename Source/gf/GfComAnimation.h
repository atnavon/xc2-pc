#pragma once

#include "gf.h"

#include "GfComponent.h"

MM_NAMESPACE(gf)

class GfComAnimation : public GfComponent
{
public:
	MM_RTTI_CHILD(GfComAnimation, GfComponent);

	GfComAnimation();
	virtual ~GfComAnimation() override;
};

MM_NAMESPACE_END()
