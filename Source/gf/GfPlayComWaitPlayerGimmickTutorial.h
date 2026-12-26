#pragma once

#include "gf.h"

#include "GfPlayCom.h"

MM_NAMESPACE(gf)

class GfPlayComWaitPlayerGimmickTutorial : public GfPlayCom
{
public:
	MM_RTTI_CHILD(GfPlayComWaitPlayerGimmickTutorial, GfPlayCom);

	static GfPlayComWaitPlayerGimmickTutorial* Create();

	GfPlayComWaitPlayerGimmickTutorial();
	virtual void Start() override;
	virtual bool Update(const fw::UpdateInfo& InUpdateInfo, bool bInExiting) override;

private:
	float Elapsed = 0.0f;
};

MM_NAMESPACE_END()
