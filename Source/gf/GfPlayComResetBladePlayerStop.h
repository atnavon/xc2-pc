#pragma once

#include "gf.h"

#include "GfPlayCom.h"

MM_NAMESPACE(gf)

class GfPlayComResetBladePlayerStop : public GfPlayCom
{
public:
	MM_RTTI_CHILD(GfPlayComResetBladePlayerStop, GfPlayCom);

	static GfPlayComResetBladePlayerStop* Create(bool bInEnable);

	explicit GfPlayComResetBladePlayerStop(bool bInEnable);
	virtual void Start() override;

private:
	bool bEnable = false;
};

MM_NAMESPACE_END()
