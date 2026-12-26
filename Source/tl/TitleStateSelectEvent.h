#pragma once

#include "tl.h"

#include "TitleStateBase.h"

MM_NAMESPACE(tl)

class TitleStateSelectEvent : public tl::TitleStateBase
{
	virtual void OnEnter(tl::TitleMain* InTitleMain, tl::TitleStateBase* InPrevState) override;
	virtual void OnUpdate(tl::TitleMain* InTitleMain, const fw::UpdateInfo& InUpdateInfo) override;
	bool DisplayMenu(tl::TitleMain* InTitleMain);
	bool CheckMenuResult(tl::TitleMain* InTitleMain);
	bool WaitFadeOutMenu(tl::TitleMain* InTitleMain);
};

MM_NAMESPACE_END()
