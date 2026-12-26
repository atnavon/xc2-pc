#pragma once

#include "gf.h"

#include "GfSmallCom.h"

MM_NAMESPACE(gf)

class GfSmallComDestroyFieldObj : public GfSmallCom
{
public:
	static GfSmallComHandle Create();

	GfSmallComDestroyFieldObj();
	virtual bool Update(const fw::UpdateInfo& InUpdateInfo) override;
};

MM_NAMESPACE_END()
