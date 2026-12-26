#pragma once

#include "anm.h"

#include "AsmCommon.h"

MM_NAMESPACE(anm)

enum AsmEaseMode : uint32
{
	AsmEaseMode_None,
	AsmEaseMode_EaseIn,
	AsmEaseMode_EaseOut,
};

class AsmAdditiveState
{
public:
	AsmAdditiveState();
	~AsmAdditiveState();
	void Cleanup(anm::AsmBlender* InBlender);
	void UpdateFirst(float InDeltaTime, anm::AsmBlender* InBlender, anm::IAsmListener* InListener);
	void UpdateLast(float InDeltaTime, anm::IAsmListener* InListener);
	void EaseIn(anm::AsmBlender* InBlender, anm::IAsmListener* InListener, anm::AsmState* InState, float InDuration, float InWeight, anm::AsmBlendMode InBlendMode, anm::AsmBlendCurve InBlendCurve);
	void EaseOut(anm::AsmBlender* InBlender, anm::IAsmListener* InListener, float InDuration, anm::AsmBlendMode InBlendMode, anm::AsmBlendCurve InBlendCurve);
	void SetWeight(float InWeight);
	void SetSpeed(float InSpeed);
	bool IsEnd() const;

private:
	mm::Ref<anm::AsmState> State;
	anm::AsmBlendParams EaseBlendParams;
	anm::AsmEaseMode EaseMode = anm::AsmEaseMode_None;
	float EaseTime = 0.0f;
	float EaseWeight = 1.0f;
	float Weight = 1.0f;
};

MM_NAMESPACE_END()
