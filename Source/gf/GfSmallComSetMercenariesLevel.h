#pragma once

#include "gf.h"

#include "GfSmallCom.h"

MM_NAMESPACE(gf)

class GfSmallComSetMercenariesLevel : public GfSmallCom
{
public:
	static GfSmallComHandle Create(uint32 InLevel);

	explicit GfSmallComSetMercenariesLevel(uint32 InLevel);
	virtual bool Update(const fw::UpdateInfo& InUpdateInfo) override;

private:
	uint32 Level = 0;
};

MM_NAMESPACE_END()
