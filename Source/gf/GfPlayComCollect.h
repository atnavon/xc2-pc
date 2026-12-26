#pragma once

#include "gf.h"

#include "GfPlayCom.h"

#include "mm/PtrSingleton.h"

MM_NAMESPACE(gf)

class GfPlayComCollect : public GfPlayCom, public mm::PtrSingleton<GfPlayComCollect>
{
public:
	MM_RTTI_CHILD(GfPlayComCollect, GfPlayCom);

	static GfPlayComCollect* Create(GfObjHandle InObjHandle);

	explicit GfPlayComCollect(GfObjHandle InObjHandle);
	virtual void Start() override;
	virtual void End() override;
	virtual bool Update(const fw::UpdateInfo& InUpdateInfo, bool bInExiting) override;

private:
	GfObjHandle ObjHandle;
	uint32 PlayerPauseHandle = NO_INDEX;
};

MM_NAMESPACE_END()
