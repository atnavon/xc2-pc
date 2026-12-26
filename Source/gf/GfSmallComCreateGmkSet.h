#pragma once

#include "gf.h"

#include "GfSmallCom.h"

MM_NAMESPACE(gf)

class GfSmallComCreateGmkSet : public GfSmallCom
{
public:
	static GfSmallComHandle Create(uint32 InMapId);

	explicit GfSmallComCreateGmkSet(uint32 InMapId);
	virtual bool Update(const fw::UpdateInfo& InUpdateInfo) override;

private:
	uint32 MapId = 0;
};

MM_NAMESPACE_END()
