#pragma once

#include "gf.h"

#include "GfSmallCom.h"

MM_NAMESPACE(gf)

class GfSmallComNiaBlade : public GfSmallCom
{
public:
	static GfSmallComHandle Create(bool bInEnable);

	explicit GfSmallComNiaBlade(bool bInEnable);
	virtual bool Update(const fw::UpdateInfo& InUpdateInfo) override;

private:
	bool bEnable = false;
};

MM_NAMESPACE_END()
