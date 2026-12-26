#pragma once

#include "tl.h"

#include "TitleStateBase.h"

#include "gf/IGfEvent.h"

MM_NAMESPACE(tl)

class TitleStatePlayGame : public tl::TitleStateBase, public IGfEvent
{
	virtual void OnEnter(tl::TitleMain* InTitleMain, tl::TitleStateBase* InPrevState) override;
	virtual void OnLeave(tl::TitleMain* InTitleMain, tl::TitleStateBase* InNextState) override;
	virtual void OnUpdate(tl::TitleMain* InTitleMain, const fw::UpdateInfo& InUpdateInfo) override;
	virtual void IGfEvent_PlayEvent(GfEventType InType, uint32 InEventId) override;

private:
	uint8 EventState = 0;
};

MM_NAMESPACE_END()
