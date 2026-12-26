#pragma once

#include "anm.h"

#include "mm/BinaryRefObj.h"

MM_NAMESPACE(anm)

class AsmState : public mm::BinaryRefObj
{
public:
	explicit AsmState(const anm::AsmStateData* InStateData, mm::MemHandle InMemHandle);
	virtual ~AsmState() override;
	virtual void Attach(anm::AsmBlender* InBlender) = 0;
	virtual void Detach(anm::AsmBlender* InBlender) = 0;
	virtual void Update(float InDeltaTime, anm::IAsmListener* InListener) = 0;
	virtual void SetLocalTime(float InTime) = 0;
	virtual float GetLocalTime() = 0;
	virtual void OnEnter(anm::IAsmListener* InListener) = 0;
	virtual void OnLeave(anm::IAsmListener* InListener) = 0;
	virtual void OnSetSpeed() = 0;
	virtual void OnSetWeight() = 0;
	virtual anm::AsmClip* GetBaseClip() = 0;
	void IterInit();
	void IterAdd();
	void NotifyEnter(anm::IAsmListener* InListener);
	void NotifyLeave(anm::IAsmListener* InListener);
	bool IsEnd() const;
	bool IsLoop() const;
	void SetSpeed(float InSpeed);
	float GetSpeed() const;
	void SetWeight(float InWeight);
	float GetWeight() const;
	const anm::AsmStateData* GetStateData() const;

protected:
	const anm::AsmStateData* StateData = nullptr;
	float Speed = 1.0f;
	float Weight = 1.0f;
	uint32 IterCount = 0;
	uint32 IterIndex = 0;
};

MM_NAMESPACE_END()
