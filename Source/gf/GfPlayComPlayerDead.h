#pragma once

#include "gf.h"

#include "GfPlayCom.h"
#include "IGfEvent.h"

#include "mm/PtrSingleton.h"

MM_NAMESPACE(gf)

class GfPlayComPlayerDead : public GfPlayCom, public mm::PtrSingleton<GfPlayComPlayerDead>, public IGfEvent
{
public:
	MM_RTTI_CHILD(GfPlayComPlayerDead, GfPlayCom);

	static GfPlayComPlayerDead* Create(GfDeadType InDeadType);
	static void SetEventCancel();
	static bool ReplaceDeadType(GfDeadType InDeadType);
	static bool IsDead();

	explicit GfPlayComPlayerDead(GfDeadType InDeadType);
	virtual void Start() override;
	virtual void End() override;
	virtual bool Update(const fw::UpdateInfo& InUpdateInfo, bool bInExiting) override;
	virtual void IGfEvent_MapJump(GfEventType InType, const GfMapJumpEventParams& InParams) override;
	void SetupForFallOut();

private:
	GfDeadType DeadType = GfDeadType_None;
	float WaitDuration = 0.0f;
	float WaitElapsed = 0.0f;
	float VoiceWaitRemaining = 15.0f;
	bool bMapJumpStarted = false;
	bool bMapJumpCompleted = false;
	bool bDead = true;
	bool bEventCancel = false;
	mm::Ref<GfGameFallDeadCamera> FallDeadCamera;
};

MM_NAMESPACE_END()
