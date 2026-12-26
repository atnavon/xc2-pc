#pragma once

#include "gf.h"

#include "GfBgmTrack.h"
#include "GfEventBgm.h"

#include "mm/InlineString.h"
#include "mm/PtrSingleton.h"

MM_NAMESPACE(gf)

class GfBgmTrackEvent : public GfBgmTrack, public mm::PtrSingleton<GfBgmTrackEvent>
{
public:
	GfBgmTrackEvent();
	virtual ~GfBgmTrackEvent() override;
	virtual void Update(const fw::UpdateInfo& InUpdateInfo) override;
	void BeginPlay();
	void UpdatePlaying(const fw::UpdateInfo& InUpdateInfo);
	void CancelOvertime();
	void CheckStopByHandOver();
	void Event_PlayEvent(GfEventType InType, uint32 InEventId);

private:
	GfEventBgmParams Params;
	mm::Str64 Path;
};

MM_NAMESPACE_END()
