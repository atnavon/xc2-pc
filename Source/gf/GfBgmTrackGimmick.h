#pragma once

#include "gf.h"

#include "GfBgmTrack.h"

#include "mm/PtrSingleton.h"

MM_NAMESPACE(gf)

class GfBgmTrackGimmick : public GfBgmTrack, public mm::PtrSingleton<GfBgmTrackGimmick>
{
public:
	GfBgmTrackGimmick();
	virtual ~GfBgmTrackGimmick() override;
	virtual void Update(const fw::UpdateInfo& InUpdateInfo) override;
};

MM_NAMESPACE_END()
