#pragma once

#include "gf.h"

#include "GfSmallCom.h"

MM_NAMESPACE(gf)

class GfSmallComLevelUpDevelop : public GfSmallCom
{
public:
	static GfSmallComHandle Create();

	GfSmallComLevelUpDevelop();
	virtual bool Update(const fw::UpdateInfo& InUpdateInfo) override;
};

MM_NAMESPACE_END()
