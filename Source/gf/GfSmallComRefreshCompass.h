#pragma once

#include "gf.h"

#include "GfSmallCom.h"

#include "mm/PtrSingleton.h"

MM_NAMESPACE(gf)

class GfSmallComRefreshCompass : public GfSmallCom, public mm::PtrSingleton<GfSmallComRefreshCompass>
{
public:
	static GfSmallComHandle Create();

	GfSmallComRefreshCompass();
	virtual ~GfSmallComRefreshCompass() override;
	virtual bool Update(const fw::UpdateInfo& InUpdateInfo) override;

private:
	int32 DelayFrameCounter = 3;
};

MM_NAMESPACE_END()
