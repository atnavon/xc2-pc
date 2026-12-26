#pragma once

#include "gf.h"

#include "GfSmallCom.h"

MM_NAMESPACE(gf)

class GfSmallComAddEtherCube : public GfSmallCom
{
public:
	static GfSmallComHandle Create(uint32 InCount);

	explicit GfSmallComAddEtherCube(uint32 InCount);
	virtual bool Update(const fw::UpdateInfo& InUpdateInfo) override;

private:
	uint32 Count = 0;
};

MM_NAMESPACE_END()
