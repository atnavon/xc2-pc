#pragma once

#include "gf.h"

#include "mm/Function.h"

MM_NAMESPACE(gf)

class GfFieldSkillChallenge
{
public:
	GfFieldSkillChallenge();
	virtual ~GfFieldSkillChallenge();
	virtual void Start(GfObjHandle InObjHandle);
	virtual void End();
	virtual bool Cancel();
	virtual bool IsEnd();
	virtual void OnFieldSkillSuccess();
	virtual void OnFieldSkillFail();
	virtual void Update(float InDeltaTime);
	void SetTargetable(bool bInEnable);
	void SeqCheckSkill(float InDeltaTime);
	void SeqWaitUIEnd(float InDeltaTime);
	void Event_MapJump(GfEventType InType, const GfMapJumpEventParams& InParams);

protected:
	GfObjHandle ObjHandle;
	bool bEnd = false;
	bool bPass = false;
	mm::MemberFunction<void(GfFieldSkillChallenge::*)(float)> UpdateFunc;
};

MM_NAMESPACE_END()
