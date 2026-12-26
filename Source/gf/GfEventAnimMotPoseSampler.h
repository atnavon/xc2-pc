#pragma once

#include "gf.h"

#include "fw/AnimPoseSampler.h"

MM_NAMESPACE(gf)

class GfEventAnimMotPoseSampler : public fw::AnimPoseSampler
{
public:
	void Reset();
};

MM_NAMESPACE_END()
