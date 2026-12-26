#pragma once

#include "gf.h"

#include "GfBgmTrack.h"

#include "mm/PtrSingleton.h"

MM_NAMESPACE(gf)

class GfBgmTrackField : public GfBgmTrack, public mm::PtrSingleton<GfBgmTrackField>
{
public:
	GfBgmTrackField();
	virtual ~GfBgmTrackField() override;
	virtual void Update(const fw::UpdateInfo& InUpdateInfo) override;
};

MM_NAMESPACE_END()
