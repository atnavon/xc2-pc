#pragma once

#include "tl.h"

#include "TitleStateBase.h"

MM_NAMESPACE(tl)

class TitleStateDestroy : public tl::TitleStateBase
{
	virtual void OnEnter(tl::TitleMain* InTitleMain, tl::TitleStateBase* InPrevState) override;
	virtual void OnLeave(tl::TitleMain* InTitleMain, tl::TitleStateBase* InNextState) override;
	virtual void OnUpdate(tl::TitleMain* InTitleMain, const fw::UpdateInfo& InUpdateInfo) override;
};

MM_NAMESPACE_END()
