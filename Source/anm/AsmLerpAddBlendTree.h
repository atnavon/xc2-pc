#pragma once

#include "anm.h"

#include "AsmState.h"

#include "mm/BinaryArray.h"

MM_NAMESPACE(anm)

class AsmLerpAddBlendTree : public AsmState
{
public:
	explicit AsmLerpAddBlendTree(const anm::AsmStateData* InStateData, anm::ResAsmLerpAddTree* InResBlendTree, mm::Vector<anm::AsmVariable>* InVariables, mm::MemHandle InMemHandle);
	virtual ~AsmLerpAddBlendTree() override;
	virtual void Attach(anm::AsmBlender* InBlender) override;
	virtual void Detach(anm::AsmBlender* InBlender) override;
	virtual void Update(float InDeltaTime, anm::IAsmListener* InListener) override;
	virtual void SetLocalTime(float InTime) override;
	virtual float GetLocalTime() override;
	virtual void OnEnter(anm::IAsmListener* InListener) override;
	virtual void OnLeave(anm::IAsmListener* InListener) override;
	virtual void OnSetSpeed() override;
	virtual void OnSetWeight() override;
	virtual anm::AsmClip* GetBaseClip() override;
	void AdjustWeight();
	uint32 SearchIndex(float InValue);

private:
	anm::ResAsmLerpAddTree* ResBlendTree = nullptr;
	const anm::AsmVariable* Variable = nullptr;
	mm::BinaryArray<anm::AsmClip> Clips;
};

MM_NAMESPACE_END()
