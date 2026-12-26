#pragma once

#include "gf.h"

#include "GfPlayCom.h"

MM_NAMESPACE(gf)

class GfPlayComChainAttack : public GfPlayCom
{
public:
	MM_RTTI_CHILD(GfPlayComChainAttack, GfPlayCom);

	static GfPlayComChainAttack* Create();

	GfPlayComChainAttack();
	virtual void Start() override;
	virtual void End() override;
	virtual bool Update(const fw::UpdateInfo& InUpdateInfo, bool bInExiting) override;

private:
	uint8 State = 0;
	uint8 FrameCounter = 0;
};

MM_NAMESPACE_END()
