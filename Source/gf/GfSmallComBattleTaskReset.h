#pragma once

#include "gf.h"

#include "GfSmallCom.h"

#include "mm/PtrSingleton.h"

MM_NAMESPACE(gf)

class GfSmallComBattleTaskReset : public GfSmallCom, public mm::PtrSingleton<GfSmallComBattleTaskReset>
{
public:
	static GfSmallComHandle Create();

	GfSmallComBattleTaskReset();
	virtual bool Update(const fw::UpdateInfo& InUpdateInfo) override;

private:
	int32 WaitFrameCount = 3;
};

MM_NAMESPACE_END()
