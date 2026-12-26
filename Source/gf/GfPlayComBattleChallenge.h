#pragma once

#include "gf.h"

#include "GfArenaCommon.h"
#include "GfPlayCom.h"
#include "IGfEvent.h"

#include "mm/PtrSingleton.h"

MM_NAMESPACE(gf)

class GfPlayComBattleChallenge : public GfPlayCom, public IGfEvent, public mm::PtrSingleton<GfPlayComBattleChallenge>
{
public:
	MM_RTTI_CHILD(GfPlayComBattleChallenge, GfPlayCom);

	static GfPlayComBattleChallenge* Create(const GfArenaStartInfo& InStartInfo);

	explicit GfPlayComBattleChallenge(const GfArenaStartInfo& InStartInfo);
	virtual void Start() override;
	virtual void End() override;
	virtual bool Update(const fw::UpdateInfo& InUpdateInfo, bool bInExiting) override;
	virtual void IGfEvent_MapJump(GfEventType InType, const GfMapJumpEventParams& InParams) override;

private:
	GfArenaStartInfo StartInfo;
	bool bExit = false;
};

MM_NAMESPACE_END()
