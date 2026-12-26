#pragma once

#include "gf.h"

#include "GfPlayCom.h"

#include "mm/PtrSingleton.h"

MM_NAMESPACE(gf)

class GfPlayComBattleStart : public GfPlayCom, public mm::PtrSingleton<GfPlayComBattleStart>
{
public:
	MM_RTTI_CHILD(GfPlayComBattleStart, GfPlayCom);

	static GfPlayComBattleStart* Create(bool bInIdle);

	explicit GfPlayComBattleStart(bool bInIdle);
	virtual bool Update(const fw::UpdateInfo& InUpdateInfo, bool bInExiting) override;

private:
	bool bIdle = false;
	float Elapsed = 0.0f;
	uint32 State = 0;
};

MM_NAMESPACE_END()
