#pragma once

#include "anm.h"

#include "AsmAdditiveState.h"

#include "mm/Map.h"

MM_NAMESPACE(anm)

class StateMachine : public mm::NoCopy
{
public:
	StateMachine();
	~StateMachine();
	void Setup(const anm::AsmData* InAsmData, uint32 InLayerIndex, anm::AsmBlender* InBlender, mm::Vector<anm::AsmVariable>* InVariables, mm::MemHandle InMemHandle);
	void Cleanup();
	void UpdateFirst(float InDeltaTime);
	void UpdateLast(float InDeltaTime);
	void SetListener(anm::IAsmListener* InListener);
	anm::AsmState* CreateState(const anm::AsmStateData* InStateData);
	bool SetState(const char* InState, bool bInRandomStart);
	void SetLocalTime(float InTime);
	void SetSpeed(float InSpeed);
	void ClearState();
	void ClearAdditiveState();
	bool ExecCommand(const char* InCommand);
	bool CanDoTransition(const anm::AsmCmdTransition& InTransition);
	bool Transition(const anm::AsmCmdTransition& InTransition);
	bool Transition(const char* InState, const anm::AsmTransitionParams& InTransitionParams, const anm::AsmBlendParams& InBlendParams, float InStartTime, float InOverrunTime);
	bool EaseInAdditiveState(const char* InState, float InDuration, float InWeight, anm::AsmBlendMode InBlendMode, anm::AsmBlendCurve InBlendCurve);
	bool EaseOutAdditiveState(const char* InState, float InDuration, anm::AsmBlendMode InBlendMode, anm::AsmBlendCurve InBlendCurve);
	bool SetAdditiveStateWeight(const char* InState, float InWeight);
	bool SetAdditiveStateSpeed(const char* InState, float InSpeed);
	bool IsActiveAdditiveState(const char* InState) const;
	const char* GetState() const;
	float GetLocalTime() const;
	float GetSpeed() const;
	uint64 GetAttribute() const;
	bool IsEnd() const;
	bool IsLoop() const;
	bool IsBlend() const;

private:
	mm::Ref<anm::AsmState> ActiveState;
	mm::Ref<anm::AsmState> TransitionState;
	anm::AsmBlendParams TransitionBlendParams;
	float TransitionBlendTime = 0.0f;
	bool bTransitionBlend = false;
	mm::MemHandle MemHandle;
	mm::Map<const char*, mm::Ref<anm::AsmState>> StateMap;
	mm::Map<const char*, anm::AsmAdditiveState> AdditiveStateMap;
	anm::IAsmListener* Listener = nullptr;
	anm::AsmBlender* Blender = nullptr;
	mm::Vector<anm::AsmVariable>* Variables = nullptr;
};

MM_NAMESPACE_END()
