#pragma once

#include "gf.h"

#include "GfFieldSkillChallenge.h"
#include "GfSingleton.h"

MM_NAMESPACE(gf)

class GfFieldJump : public GfFieldSkillChallenge, public GfSingleton<GfFieldJump>
{
public:
	GfFieldJump();
	virtual ~GfFieldJump() override;
	virtual void OnFieldSkillSuccess() override;
};

MM_NAMESPACE_END()
