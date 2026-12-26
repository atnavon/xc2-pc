#pragma once

#include "gf.h"

#include "GfSmallCom.h"

MM_NAMESPACE(gf)

class GfSmallComLoading : public GfSmallCom
{
public:
	static GfSmallComHandle Create(uint32 InFadeDuration, bool bInEnable);

	explicit GfSmallComLoading(uint32 InFadeDuration, bool bInEnable);
	virtual bool Update(const fw::UpdateInfo& InUpdateInfo) override;

private:
	uint32 FadeDuration = 0;
	bool bEnable = false;
};

MM_NAMESPACE_END()
