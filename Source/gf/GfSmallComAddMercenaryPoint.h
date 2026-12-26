#pragma once

#include "gf.h"

#include "GfSmallCom.h"

MM_NAMESPACE(gf)

class GfSmallComAddMercenaryPoint : public GfSmallCom
{
public:
	static GfSmallComHandle Create(uint32 InAmount);

	explicit GfSmallComAddMercenaryPoint(uint32 InAmount);
	virtual bool Update(const fw::UpdateInfo& InUpdateInfo) override;

private:
	uint32 Amount = 0;
};

MM_NAMESPACE_END()
