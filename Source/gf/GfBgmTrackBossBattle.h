#pragma once

#include "gf.h"

#include "GfBgmTrack.h"

#include "mm/PtrSingleton.h"

MM_NAMESPACE(gf)

class GfBgmTrackBossBattle : public GfBgmTrack, public mm::PtrSingleton<GfBgmTrackBossBattle>
{
public:
	GfBgmTrackBossBattle();
	virtual ~GfBgmTrackBossBattle() override;
	virtual void Update(const fw::UpdateInfo& InUpdateInfo) override;
};

MM_NAMESPACE_END()
