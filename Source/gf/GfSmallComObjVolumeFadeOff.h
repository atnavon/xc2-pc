#pragma once

#include "gf.h"

#include "GfSmallCom.h"

MM_NAMESPACE(gf)

class GfSmallComObjVolumeFadeOff : public GfSmallCom
{
public:
	static GfSmallComHandle Create(GfObjHandle InObjHandle);

	explicit GfSmallComObjVolumeFadeOff(GfObjHandle InObjHandle);
	virtual bool Update(const fw::UpdateInfo& InUpdateInfo) override;

private:
	GfObjHandle ObjHandle;
};

MM_NAMESPACE_END()
