#pragma once

#include "gf.h"

#include "GfPlayCom.h"

MM_NAMESPACE(gf)

class GfPlayComSalvage : public GfPlayCom
{
public:
	MM_RTTI_CHILD(GfPlayComSalvage, GfPlayCom);

	static GfPlayComSalvage* Create(GfObjHandle InObjHandle);

	explicit GfPlayComSalvage(GfObjHandle InObjHandle);
	virtual void End() override;
	virtual bool Update(const fw::UpdateInfo& InUpdateInfo, bool bInExiting) override;
	bool UpdateForWait(const fw::UpdateInfo& InUpdateInfo);
	bool UpdateForObjWait(const fw::UpdateInfo& InUpdateInfo);
	bool UpdateForSalvage(const fw::UpdateInfo& InUpdateInfo, bool bInExiting);

private:
	GfObjHandle ObjHandle;
	uint32 PlayerPauseHandle = NO_INDEX;
	uint32 State = 0;
	float WaitRemaining = 3.0f;
};

MM_NAMESPACE_END()
