#pragma once

#include "tl.h"

#include "TitleStateBase.h"

MM_NAMESPACE(tl)

class TitleStateSelectOption : public tl::TitleStateBase
{
	virtual void OnUpdate(tl::TitleMain* InTitleMain, const fw::UpdateInfo& InUpdateInfo) override;
	bool DisplayMenu(tl::TitleMain* InTitleMain);
	bool CheckMenuResult(tl::TitleMain* InTitleMain);
	bool WaitFadeOutMenu(tl::TitleMain* InTitleMain);
};

MM_NAMESPACE_END()
