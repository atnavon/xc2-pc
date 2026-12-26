#pragma once

#include "gf.h"

#include "GfSmallCom.h"

MM_NAMESPACE(gf)

class GfSmallComAddWp : public GfSmallCom
{
public:
	static GfSmallComHandle Create(uint32 InDriverId, uint32 InWeaponTypeId, int32 InAmount);

	explicit GfSmallComAddWp(uint32 InDriverId, uint32 InWeaponTypeId, int32 InAmount);
	virtual bool Update(const fw::UpdateInfo& InUpdateInfo) override;

private:
	uint32 DriverId = 0;
	uint32 WeaponTypeId = 0;
	int32 Amount = 0;
};

MM_NAMESPACE_END()
