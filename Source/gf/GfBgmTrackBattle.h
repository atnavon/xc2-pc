#pragma once

#include "gf.h"

#include "GfBgmTrack.h"

#include "mm/PtrSingleton.h"

MM_NAMESPACE(gf)

class GfBgmTrackBattle : public GfBgmTrack, public mm::PtrSingleton<GfBgmTrackBattle>
{
public:
	GfBgmTrackBattle();
	virtual ~GfBgmTrackBattle() override;
	virtual void Update(const fw::UpdateInfo& InUpdateInfo) override;
};

MM_NAMESPACE_END()
