#pragma once

#include "gf.h"

#include "GfSmallCom.h"

MM_NAMESPACE(gf)

class GfSmallComMaximumHeal : public GfSmallCom
{
public:
	static GfSmallComHandle Create(GfObjHandle InObjHandle);

	explicit GfSmallComMaximumHeal(GfObjHandle InObjHandle);
	virtual bool Update(const fw::UpdateInfo& InUpdateInfo) override;

private:
	GfObjHandle ObjHandle;
};

MM_NAMESPACE_END()
