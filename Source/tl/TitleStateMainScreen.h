#pragma once

#include "tl.h"

#include "TitleStateBase.h"

#include "gf/IGfEvent.h"

MM_NAMESPACE(tl)

class TitleStateMainScreen : public tl::TitleStateBase, public IGfEvent
{
	virtual void OnEnter(tl::TitleMain* InTitleMain, tl::TitleStateBase* InPrevState) override;
	virtual void OnLeave(tl::TitleMain* InTitleMain, tl::TitleStateBase* InNextState) override;
	virtual void OnUpdate(tl::TitleMain* InTitleMain, const fw::UpdateInfo& InUpdateInfo) override;
	virtual void IGfEvent_PlayEvent(GfEventType InType, uint32 InEventId) override;
	void LoadSaveDataForTitle(tl::TitleMain* InTitleMain);
	void PlayTitleEvent(tl::TitleMain* InTitleMain);
	bool DisplayMenu(tl::TitleMain* InTitleMain, bool bInFadeOut);
	bool CheckMenuResult(tl::TitleMain* InTitleMain);
	bool CheckReturnEvent(tl::TitleMain* InTitleMain);
	bool WaitCloseMenu(tl::TitleMain* InTitleMain);

private:
	bool bEventStarted = false;
};

MM_NAMESPACE_END()
