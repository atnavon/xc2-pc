#pragma once

#include "gf.h"

#include "GfPlayCom.h"

MM_NAMESPACE(gf)

class GfPlayComEventFade : public GfPlayCom
{
public:
	MM_RTTI_CHILD(GfPlayComEventFade, GfPlayCom);

	static GfPlayComEventFade* Create();
	static bool IsDisp();

	GfPlayComEventFade();
	virtual void Start() override;
	virtual void End() override;
	virtual bool Update(const fw::UpdateInfo& InUpdateInfo, bool bInExiting) override;

private:
	static inline uint32 DispCount = 0;

	uint32 State = 0;
	float FadeDuration = 0.0f;
	float MapReadWaitElapsed = 0.0f;
	float FadeWaitRemaining = 0.0f;
	float PartyReadyWaitRemaining = 0.0f;
	uint32 MapId = 0;
};

MM_NAMESPACE_END()
