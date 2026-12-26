#pragma once

#include "gf.h"

#include "GfSmallCom.h"

MM_NAMESPACE(gf)

class GfSmallComExecCurrentBlade : public GfSmallCom
{
public:
	static GfSmallComHandle Create(uint32 InBladeId);

	explicit GfSmallComExecCurrentBlade(uint32 InBladeId);
	virtual bool Update(const fw::UpdateInfo& InUpdateInfo) override;

private:
	uint32 BladeId = 0;
};

MM_NAMESPACE_END()
