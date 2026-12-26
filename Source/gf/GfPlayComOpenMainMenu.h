#pragma once

#include "gf.h"

#include "GfMenuCommon.h"
#include "GfPlayCom.h"

MM_NAMESPACE(gf)

class GfPlayComOpenMainMenu : public GfPlayCom
{
public:
	MM_RTTI_CHILD(GfPlayComOpenMainMenu, GfPlayCom);

	static GfPlayComOpenMainMenu* Create(GfMainMenuType InOpenType);

	explicit GfPlayComOpenMainMenu(GfMainMenuType InOpenType);
	virtual void Start() override;
	virtual void End() override;
	virtual bool Update(const fw::UpdateInfo& InUpdateInfo, bool bInExiting) override;

private:
	GfMainMenuType OpenType = GfMainMenuType_Root;
	int32 DelayFrameCounter = 0;
	bool bOpen = false;
};

MM_NAMESPACE_END()
