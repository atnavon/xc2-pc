#pragma once

#include "gf.h"

#include "GfSmallCom.h"

MM_NAMESPACE(gf)

class GfSmallComPneumaParts : public GfSmallCom
{
public:
	static GfSmallComHandle Create(uint32 InPartyIndex, bool bInEnable, float InFadeDuration);

	explicit GfSmallComPneumaParts(uint32 InPartyIndex, bool bInEnable, float InFadeDuration);
	virtual bool Update(const fw::UpdateInfo& InUpdateInfo) override;

private:
	uint32 PartyIndex = NO_INDEX;
	float FadeElapsed = 0.0f;
	float FadeDuration = 0.0f;
	bool bEnable = false;
};

MM_NAMESPACE_END()
