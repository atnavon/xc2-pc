#pragma once

#include "gf.h"

#include "GfSmallCom.h"

MM_NAMESPACE(gf)

struct GfSetBladeParams
{
	uint16 DriverId = 0;
	uint16 ActiveBladeId = 0;
	uint16 BladeIds[GF_DRIVER_BLADE_SLOT_MAX_WITH_RULE] = {};
};

class GfSmallComSetBlade : public GfSmallCom
{
public:
	static GfSmallComHandle Create(const GfSetBladeParams& InParams);

	explicit GfSmallComSetBlade(const GfSetBladeParams& InParams);
	virtual bool Update(const fw::UpdateInfo& InUpdateInfo) override;

private:
	GfSetBladeParams Params;
};

MM_NAMESPACE_END()
