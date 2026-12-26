#pragma once

#include "gf.h"

#include "GfSmallCom.h"

MM_NAMESPACE(gf)

class GfSmallComAccessTarget : public GfSmallCom
{
public:
	static GfSmallComHandle Create(GfObjHandle InObjHandle);

	explicit GfSmallComAccessTarget(GfObjHandle InObjHandle);
	virtual bool Update(const fw::UpdateInfo& InUpdateInfo) override;

private:
	GfObjHandle ObjHandle;
};

MM_NAMESPACE_END()
