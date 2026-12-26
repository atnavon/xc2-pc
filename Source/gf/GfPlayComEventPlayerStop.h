#pragma once

#include "gf.h"

#include "GfPlayCom.h"

MM_NAMESPACE(gf)

class GfPlayComEventPlayerStop : public GfPlayCom
{
public:
	MM_RTTI_CHILD(GfPlayComEventPlayerStop, GfPlayCom);

	static GfPlayComEventPlayerStop* Create(bool bInEnable);

	explicit GfPlayComEventPlayerStop(bool bInEnable);
	virtual void Start() override;

private:
	static inline uint32 ActiveCount = 0;

	bool bEnable = false;
};

MM_NAMESPACE_END()
