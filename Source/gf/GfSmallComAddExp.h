#pragma once

#include "gf.h"

#include "GfSmallCom.h"

MM_NAMESPACE(gf)

class GfSmallComAddExp : public GfSmallCom
{
public:
	static GfSmallComHandle CreateBattleExp(uint32 InAmount, uint32 InDriverId);
	static GfSmallComHandle CreateInnExp(uint32 InAmount);

	explicit GfSmallComAddExp(uint32 InAmount, uint32 InDriverId, bool bInInn);
	virtual bool Update(const fw::UpdateInfo& InUpdateInfo) override;

private:
	uint32 DriverId = 0;
	uint32 Amount = 0;
	bool bInn = false;
};

MM_NAMESPACE_END()
