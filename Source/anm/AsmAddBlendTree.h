#pragma once

#include "anm.h"

#include "AsmState.h"

#include "mm/BinaryArray.h"

MM_NAMESPACE(anm)

class AsmAddBlendTree : public AsmState
{
public:
	explicit AsmAddBlendTree(const anm::AsmStateData* InStateData, anm::ResAsmAddTree* InResBlendTree, const mm::Vector<anm::AsmVariable>* InVariables, mm::MemHandle InMemHandle);
	virtual ~AsmAddBlendTree() override;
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

private:
	anm::ResAsmAddTree* ResBlendTree = nullptr;
	const mm::Vector<anm::AsmVariable>* Variables = nullptr;
	mm::BinaryArray<anm::AsmClip> Clips;
};

MM_NAMESPACE_END()
