#pragma once

#include "gf.h"

#include "GfFieldSkillChallenge.h"
#include "GfSingleton.h"

#include "mm/Function.h"

MM_NAMESPACE(gf)

class GfFieldGrave : public GfFieldSkillChallenge, public GfSingleton<GfFieldGrave>
{
public:
	GfFieldGrave();
	virtual ~GfFieldGrave() override;
	virtual void Start(GfObjHandle InObjHandle) override;
	virtual void End() override;
	virtual void Update(float InDeltaTime) override;
	void SeqWaitSelect(float InDeltaTime);

private:
	mm::MemberFunction<void(GfFieldGrave::*)(float)> UpdateFunc;
};

MM_NAMESPACE_END()
