#pragma once

#include "gf.h"

#include "GfSmallCom.h"

MM_NAMESPACE(gf)

class GfSmallComSoloRex : public GfSmallCom
{
public:
	static GfSmallComHandle Create(bool bInEnable);

	explicit GfSmallComSoloRex(bool bInEnable);
	virtual bool Update(const fw::UpdateInfo& InUpdateInfo) override;

private:
	bool bEnable = false;
};

MM_NAMESPACE_END()
