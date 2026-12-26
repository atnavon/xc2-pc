#pragma once

#include "gf.h"

#include "GfSmallCom.h"

MM_NAMESPACE(gf)

class GfSmallComSetCameraType : public GfSmallCom
{
public:
	static GfSmallComHandle Create(bool bInTargetLock);

	explicit GfSmallComSetCameraType(bool bInTargetLock);
	virtual bool Update(const fw::UpdateInfo& InUpdateInfo) override;

private:
	bool bTargetLock = false;
};

MM_NAMESPACE_END()
