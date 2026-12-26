#pragma once

#include "anm.h"

#include "AsmClip.h"
#include "AsmState.h"

MM_NAMESPACE(anm)

class AsmSimplexState : public AsmState
{
public:
	explicit AsmSimplexState(const anm::AsmStateData* InStateData, mm::MemHandle InMemHandle);
	virtual ~AsmSimplexState() override;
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

private:
	anm::AsmClip Clip;
};

MM_NAMESPACE_END()
