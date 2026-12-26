#pragma once

#include "gf.h"

#include "GfSmallCom.h"

MM_NAMESPACE(gf)

class GfSmallComDestroyMapObj : public GfSmallCom
{
public:
	static GfSmallComHandle Create();

	GfSmallComDestroyMapObj();
	virtual bool Update(const fw::UpdateInfo& InUpdateInfo) override;
};

MM_NAMESPACE_END()
