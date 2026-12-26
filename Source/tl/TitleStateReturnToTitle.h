#pragma once

#include "tl.h"

#include "TitleStateBase.h"

MM_NAMESPACE(tl)

class TitleStateReturnToTitle : public tl::TitleStateBase
{
	virtual void OnUpdate(tl::TitleMain* InTitleMain, const fw::UpdateInfo& InUpdateInfo) override;
};

MM_NAMESPACE_END()
