#pragma once

#include "gf.h"

#include "GfFieldObjEmitter.h"
#include "GfSingleton.h"

#include "mm/Function.h"
#include "mm/InlineVector.h"

MM_NAMESPACE(gf)

class GfFieldCollect : public GfSingleton<GfFieldCollect>
{
public:
	GfFieldCollect();
	virtual ~GfFieldCollect() override;
	void Start(GfObjHandle InObjHandle);
	void End();
	void Update(float InDeltaTime);
	void SeqWaitDo(float InDeltaTime);
	void SeqWaitUIEnd(float InDeltaTime);
	void SeqDo(float InDeltaTime);
	void SeqWaitDrop(float InDeltaTime);
	void SeqEnd(float InDeltaTime);
	void Event_MapJump(GfEventType InType, const GfMapJumpEventParams& InParams);
	bool IsUIEnd() const;
	bool IsDropItemsEmitted() const;

private:
	GfObjHandle ObjHandle;
	float WaitElapsed = 0.0f;
	float WaitDuration = 0.0f;
	uint16 FieldSkillId = 0;
	bool bUIEnd = false;
	mm::InlineVector<uint16, 3> CollectBladeIds;
	mm::InlineVector<GfFieldObjEmitter, 4> DropItemEmitters;
	mm::MemberFunction<void(GfFieldCollect::*)(float)> UpdateFunc;
};

MM_NAMESPACE_END()
