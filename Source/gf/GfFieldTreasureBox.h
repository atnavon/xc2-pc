#pragma once

#include "gf.h"

#include "GfFieldObjEmitter.h"
#include "GfSingleton.h"

#include "mm/Function.h"

MM_NAMESPACE(gf)

class GfFieldTreasureBox : public GfSingleton<GfFieldTreasureBox>
{
public:
	GfFieldTreasureBox();
	virtual ~GfFieldTreasureBox() override;
	void Start(GfObjHandle InObjHandle);
	void End();
	void Update(float InDeltaTime);
	void SeqWaitCheckFieldSkill(float InDeltaTime);
	void SeqCheckFieldSkill(float InDeltaTime);
	void SeqWaitUIEnd(float InDeltaTime);
	void SeqWaitOpen(float InDeltaTime);
	void SeqWaitDropBegin(float InDeltaTime);
	void SeqWaitDigEnd(float InDeltaTime);
	void Event_MapJump(GfEventType InType, const GfMapJumpEventParams& InParams);
	bool IsEnd() const;
	bool IsSkillPass() const;
	bool IsUIEnd() const;
	bool IsDropItemsEmitted() const;

protected:
	GfObjHandle ObjHandle;
	float WaitElapsed = 0.0f;
	float FieldSkillWaitDuration = 0.0f;
	float OpenWaitDuration = 0.0f;
	uint32 ResourceId = 0;
	bool bFieldSkillPass = false;
	bool bUIEnd = false;
	bool bDig = false;
	mm::MemberFunction<void(GfFieldTreasureBox::*)(float)> UpdateFunc;
	GfFieldObjEmitter DropItemEmitter;
};

MM_NAMESPACE_END()
