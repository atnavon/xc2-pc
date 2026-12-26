#pragma once

#include "gf.h"

#include "GfPlayCom.h"

#include "mm/PtrSingleton.h"

MM_NAMESPACE(gf)

class GfPlayComFieldSkill : public GfPlayCom, public mm::PtrSingleton<GfPlayComFieldSkill>
{
public:
	MM_RTTI_CHILD(GfPlayComFieldSkill, GfPlayCom);

	static GfPlayComFieldSkill* Create(GfFieldSkillChallenge* InChallenge, GfObjHandle InObjHandle);

	explicit GfPlayComFieldSkill(GfFieldSkillChallenge* InChallenge, GfObjHandle InObjHandle);
	virtual void Start() override;
	virtual void End() override;
	virtual bool Update(const fw::UpdateInfo& InUpdateInfo, bool bInExiting) override;

private:
	GfFieldSkillChallenge* Challenge = nullptr;
	GfObjHandle ObjHandle;
	uint32 PlayerPauseHandle = NO_INDEX;
};

MM_NAMESPACE_END()
