#pragma once

#include "gf.h"

#include "GfSmallCom.h"

MM_NAMESPACE(gf)

class GfSmallComAddTrust : public GfSmallCom
{
public:
	static GfSmallComHandle Create(uint32 InBladeId, int32 InAmount);

	explicit GfSmallComAddTrust(uint32 InBladeId, int32 InAmount);
	virtual bool Update(const fw::UpdateInfo& InUpdateInfo) override;

private:
	uint32 BladeId = 0;
	int32 Amount = 0;
};

MM_NAMESPACE_END()
