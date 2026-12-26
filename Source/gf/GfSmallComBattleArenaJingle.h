#pragma once

#include "gf.h"

#include "GfSmallCom.h"

MM_NAMESPACE(gf)

class GfSmallComBattleArenaJingle : public GfSmallCom
{
public:
	static GfSmallComHandle Create(uint32 InBgmId, float InVolume, float InDelay);

	explicit GfSmallComBattleArenaJingle(uint32 InBgmId, float InVolume, float InDelay);
	virtual bool Update(const fw::UpdateInfo& InUpdateInfo) override;

private:
	uint32 BgmId = 0;
	float Volume = 1.0f;
	float Delay = 0.0f;
};

MM_NAMESPACE_END()
