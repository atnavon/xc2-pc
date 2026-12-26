#pragma once

#include "gf.h"

#include "GfSmallCom.h"

MM_NAMESPACE(gf)

class GfSmallComUseItem : public GfSmallCom
{
public:
	static GfSmallComHandle Create(uint32 InItemId, uint32 InDriverId);

	explicit GfSmallComUseItem(uint32 InItemId, uint32 InDriverId);
	virtual bool Update(const fw::UpdateInfo& InUpdateInfo) override;

private:
	uint32 ItemId = 0;
	uint32 DriverId = 0;
};

MM_NAMESPACE_END()
