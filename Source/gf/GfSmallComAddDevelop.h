#pragma once

#include "gf.h"

#include "GfSmallCom.h"

MM_NAMESPACE(gf)

class GfSmallComAddDevelop : public GfSmallCom
{
public:
	static GfSmallComHandle Create(uint32 InZoneId, uint32 InAmount);

	explicit GfSmallComAddDevelop(uint32 InZoneId, uint32 InAmount);
	virtual bool Update(const fw::UpdateInfo& InUpdateInfo) override;

private:
	uint32 ZoneId = 0;
	uint32 Amount = 0;
};

MM_NAMESPACE_END()
