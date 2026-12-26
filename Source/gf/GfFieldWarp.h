#pragma once

#include "gf.h"

#include "GfFieldSkillChallenge.h"
#include "GfSingleton.h"

MM_NAMESPACE(gf)

class GfFieldWarp : public GfFieldSkillChallenge, public GfSingleton<GfFieldWarp>
{
public:
	GfFieldWarp();
	virtual ~GfFieldWarp() override;
	virtual void OnFieldSkillSuccess() override;
};

MM_NAMESPACE_END()
