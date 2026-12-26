#pragma once

#include "gf.h"

#include "GfSmallCom.h"

MM_NAMESPACE(gf)

class GfSmallComMount : public GfSmallCom
{
public:
	static GfSmallComHandle Create(GfObjHandle InObjHandle, GfObjMountType InMountType);

	explicit GfSmallComMount(GfObjHandle InObjHandle, GfObjMountType InMountType);
	virtual bool Update(const fw::UpdateInfo& InUpdateInfo) override;

private:
	GfObjHandle ObjHandle;
	GfObjMountType MountType;
};

MM_NAMESPACE_END()
