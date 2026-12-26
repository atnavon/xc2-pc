#pragma once

#include "gf.h"

#include "GfSmallCom.h"

MM_NAMESPACE(gf)

class GfSmallComAddSp : public GfSmallCom
{
public:
	static GfSmallComHandle Create(int32 InAmount);
	static GfSmallComHandle Create(uint32 InDriverId, int32 InAmount);

	explicit GfSmallComAddSp(uint32 InDriverId, int32 InAmount);
	virtual bool Update(const fw::UpdateInfo& InUpdateInfo) override;

private:
	uint32 DriverId = 0;
	int32 Amount = 0;
};

MM_NAMESPACE_END()
