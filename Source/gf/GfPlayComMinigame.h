#pragma once

#include "gf.h"

#include "GfPlayCom.h"

MM_NAMESPACE(gf)

class GfPlayComMinigame : public GfPlayCom
{
public:
	MM_RTTI_CHILD(GfPlayComMinigame, GfPlayCom);

	static GfPlayComMinigame* Create();

	GfPlayComMinigame();
	virtual void Start() override;
	virtual bool Update(const fw::UpdateInfo& InUpdateInfo, bool bInExiting) override;
};

MM_NAMESPACE_END()
