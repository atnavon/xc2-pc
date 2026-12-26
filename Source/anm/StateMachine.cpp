#include "StateMachine.h"

#include "AsmAddBlendTree.h"
#include "AsmData.h"
#include "AsmFrozenState.h"
#include "AsmLerpAddBlendTree.h"
#include "AsmLerpBlendTree.h"
#include "AsmSimplexState.h"
#include "AsmSpeedLerpBlendTree.h"
#include "AsmState.h"
#include "AsmStateData.h"
#include "AsmVariable.h"
#include "ResAsmStateArray.h"
#include "Util.h"

anm::StateMachine::StateMachine()
{
}

anm::StateMachine::~StateMachine()
{
}

void anm::StateMachine::Setup(const anm::AsmData* InAsmData, uint32 InLayerIndex, anm::AsmBlender* InBlender, mm::Vector<anm::AsmVariable>* InVariables, mm::MemHandle InMemHandle)
{
	MemHandle = InMemHandle;
	Blender = InBlender;
	Variables = InVariables;

	StateMap.Initialize(InMemHandle);
	AdditiveStateMap.Initialize(InMemHandle);

	for (const anm::AsmStateData& StateData : InAsmData->GetStateDatas())
	{
		const anm::ResAsmState* ResState = StateData.GetResState();

		if (ResState->LayerIndex != InLayerIndex)
		{
			continue;
		}

		anm::AsmState* State = CreateState(&StateData);

		StateMap[ResState->Name] = State;
	}
}

void anm::StateMachine::Cleanup()
{
	if (ActiveState)
	{
		ActiveState->Detach(Blender);
		ActiveState = nullptr;
	}

	if (TransitionState)
	{
		TransitionState->Detach(Blender);
		TransitionState = nullptr;
	}

	for (auto& Pair : AdditiveStateMap)
	{
		anm::AsmAdditiveState& AdditiveState = Pair.Value;

		AdditiveState.Cleanup(Blender);
	}

	AdditiveStateMap.Clear();
	StateMap.Clear();
}

void anm::StateMachine::UpdateFirst(float InDeltaTime)
{
	if (ActiveState)
	{
		if (TransitionBlendParams)
		{
			TransitionBlendTime += InDeltaTime;

			float TransitionAlpha = TransitionBlendTime / TransitionBlendParams->Duration;

			if (TransitionAlpha >= 1.0f)
			{
				TransitionState->Detach(Blender);
				TransitionState = nullptr;

				ActiveState->SetWeight(1.0f);

				TransitionBlendTime = 0.0f;
				TransitionBlendParams = nullptr;
			}
			else
			{
				TransitionAlpha = anm::Util::CalcBlendCurve(TransitionAlpha, TransitionBlendParams->Curve);

				ActiveState->SetWeight(TransitionAlpha);
				TransitionState->SetWeight(1.0f - TransitionAlpha);
			}
		}
	}

	for (auto Iter = AdditiveStateMap.Iter(); Iter; ++Iter)
	{
		anm::AsmAdditiveState& AdditiveState = (*Iter).Value;

		AdditiveState.UpdateFirst(InDeltaTime, Blender, Listener);

		if (AdditiveState.IsEnd())
		{
			Iter.RemoveCurrent();
		}
	}
}

void anm::StateMachine::UpdateLast(float InDeltaTime)
{
	float OverrunTime = 0.0f;

	if (ActiveState)
	{
		float PrevLocalTime = ActiveState->GetLocalTime();

		ActiveState->Update(InDeltaTime, Listener);

		OverrunTime = (InDeltaTime * ActiveState->GetSpeed()) - (ActiveState->GetLocalTime() - PrevLocalTime);
	}

	if (TransitionState)
	{
		if (TransitionBlendParams->Mode == anm::AsmBlendMode_Crossfade)
		{
			TransitionState->Update(InDeltaTime, Listener);
		}
	}

	if (ActiveState)
	{
		if (ActiveState->IsEnd())
		{
			if (const anm::AsmAutoTransition* AutoTransition = ActiveState->GetStateData()->GetResState()->AutoTransition)
			{
				Transition(AutoTransition->NextState, AutoTransition->TransitionParams, AutoTransition->BlendParams, 0.0f, OverrunTime);
			}
		}
	}

	for (auto& Pair : AdditiveStateMap)
	{
		anm::AsmAdditiveState& AdditiveState = Pair.Value;

		AdditiveState.UpdateLast(InDeltaTime, Listener);
	}
}

void anm::StateMachine::SetListener(anm::IAsmListener* InListener)
{
	Listener = InListener;
}

anm::AsmState* anm::StateMachine::CreateState(const anm::AsmStateData* InStateData)
{
	const anm::ResAsmState* ResState = InStateData->GetResState();

	if (ResState->Type == anm::ResAsmStateType_Simplex)
	{
		return mm::New<anm::AsmSimplexState>(MM_TAG_ALLOC(MemHandle), InStateData, MemHandle);
	}
	else if (ResState->Type == anm::ResAsmStateType_Frozen)
	{
		return mm::New<anm::AsmFrozenState>(MM_TAG_ALLOC(MemHandle), InStateData, MemHandle);
	}
	else if (ResState->Type == anm::ResAsmStateType_Complex)
	{
		const anm::ResAsmComplexState* ResComplexState = mm::BaseCast<anm::ResAsmComplexState>(ResState);

		switch (ResComplexState->BlendTree->Type)
		{
			case anm::ResAsmBlendTreeType_Lerp:
				return mm::New<anm::AsmLerpBlendTree>(MM_TAG_ALLOC(MemHandle), InStateData, mm::BaseCast<anm::ResAsmLerpTree>(ResComplexState->BlendTree), Variables, MemHandle);
			case anm::ResAsmBlendTreeType_SpeedLerp:
				return mm::New<anm::AsmSpeedLerpBlendTree>(MM_TAG_ALLOC(MemHandle), InStateData, mm::BaseCast<anm::ResAsmLerpTree>(ResComplexState->BlendTree), Variables, MemHandle);
			case anm::ResAsmBlendTreeType_Add:
				return mm::New<anm::AsmAddBlendTree>(MM_TAG_ALLOC(MemHandle), InStateData, mm::BaseCast<anm::ResAsmAddTree>(ResComplexState->BlendTree), Variables, MemHandle);
			case anm::ResAsmBlendTreeType_LerpAdd:
				return mm::New<anm::AsmLerpAddBlendTree>(MM_TAG_ALLOC(MemHandle), InStateData, mm::BaseCast<anm::ResAsmLerpAddTree>(ResComplexState->BlendTree), Variables, MemHandle);
		}
	}

	MM_UNREACHABLE();
}

bool anm::StateMachine::SetState(const char* InState, bool bInRandomStart)
{
	anm::AsmState* State = StateMap.FindRef(InState);

	if (not State)
	{
		return false;
	}

	ClearState();

	ActiveState = State;

	float StartTime = 0.0f;
	anm::AsmClip* BaseClip = ActiveState->GetBaseClip();

	if (BaseClip)
	{
		const anm::AsmClipData* ResBaseClipData = BaseClip->GetClipData();

		if (bInRandomStart)
		{
			StartTime = ResBaseClipData->GetStartTime() + mm::ThreadRand::Float(ResBaseClipData->GetDuration());
		}
		else
		{
			StartTime = ResBaseClipData->GetStartTime();
		}
	}

	ActiveState->SetLocalTime(StartTime);
	ActiveState->SetWeight(1.0f);
	ActiveState->Attach(Blender);
	ActiveState->OnEnter(Listener);

	return true;
}

void anm::StateMachine::SetLocalTime(float InTime)
{
	if (ActiveState)
	{
		ActiveState->SetLocalTime(InTime);
	}
}

void anm::StateMachine::SetSpeed(float InSpeed)
{
	if (ActiveState)
	{
		ActiveState->SetSpeed(InSpeed);
	}

	if (TransitionState)
	{
		TransitionState->SetSpeed(InSpeed);
	}
}

void anm::StateMachine::ClearState()
{
	if (TransitionState)
	{
		TransitionState->OnLeave(Listener);
		TransitionState->Detach(Blender);
		TransitionState = nullptr;
	}

	if (ActiveState)
	{
		ActiveState->OnLeave(Listener);
		ActiveState->Detach(Blender);
		ActiveState = nullptr;
	}

	TransitionBlendParams = nullptr;
	TransitionBlendTime = 0.0f;
}

void anm::StateMachine::ClearAdditiveState()
{
	for (auto& Pair : AdditiveStateMap)
	{
		anm::AsmAdditiveState& AdditiveState = Pair.Value;

		AdditiveState.EaseOut(Blender, Listener, 0.0f, anm::AsmBlendMode_Fade, anm::AsmBlendCurve_Linear);
	}

	AdditiveStateMap.Clear();
}

bool anm::StateMachine::ExecCommand(const char* InCommand)
{
	if (not ActiveState)
	{
		return false;
	}

	const mm::BinaryArray<anm::ResAsmCmd*>& Commands = ActiveState->GetStateData()->GetResState()->Commands;

	uint32 CommandIndex = Commands.BinarySearch([InCommand](const anm::ResAsmCmd* IterCommand)
	{
		return mm::String::Compare(IterCommand->Name, InCommand);
	});

	if (CommandIndex == NO_INDEX)
	{
		return false;
	}

	const anm::ResAsmCmd* Command = Commands[CommandIndex];

	switch (Command->Type)
	{
		case anm::AsmCmdType_Single:
		{
			const anm::ResAsmCmdSingle* CommandSingle = mm::BaseCast<anm::ResAsmCmdSingle>(Command);

			if (not CanDoTransition(CommandSingle->Transition))
			{
				break;
			}

			return Transition(CommandSingle->Transition);
		}
		case anm::AsmCmdType_Multi:
		{
			const anm::ResAsmCmdList* CommandList = mm::BaseCast<anm::ResAsmCmdList>(Command);

			for (const anm::ResAsmCmdListNode& Node : CommandList->Nodes)
			{
				if (CanDoTransition(Node.Transition))
				{
					return Transition(Node.Transition);
				}
			}

			break;
		}
		case anm::AsmCmdType_Select:
		{
			const anm::ResAsmCmdSelect* CommandSelect = mm::BaseCast<anm::ResAsmCmdSelect>(Command);

			int32 VariableValue;

			if (not (*Variables)[CommandSelect->VariableIndex].GetValueInt(VariableValue))
			{
				break;
			}

			const anm::ResAsmCmdSelectNode* CommandNode = CommandSelect->Nodes.TryBinarySearch([VariableValue](const anm::ResAsmCmdSelectNode& IterNode)
			{
				return mm::Math::Compare(IterNode.VariableValue, VariableValue);
			});

			if (not CommandNode)
			{
				break;
			}

			if (not CanDoTransition(CommandNode->Transition))
			{
				break;
			}

			return Transition(CommandNode->Transition);
		}
	}

	return false;
}

bool anm::StateMachine::CanDoTransition(const anm::AsmCmdTransition& InTransition)
{
	float Time = ActiveState->GetLocalTime();

	if (InTransition.TimeMin >= 0.0f and Time < InTransition.TimeMin)
	{
		return false;
	}

	if (InTransition.TimeMax >= 0.0f and Time > InTransition.TimeMax)
	{
		return false;
	}

	return true;
}

bool anm::StateMachine::Transition(const anm::AsmCmdTransition& InTransition)
{
	return Transition(InTransition.State, InTransition.TransitionParams, InTransition.BlendParams, InTransition.TimeMin, 0.0f);
}

bool anm::StateMachine::Transition(const char* InState, const anm::AsmTransitionParams& InTransitionParams, const anm::AsmBlendParams& InBlendParams, float InStartTime, float InOverrunTime)
{
	anm::AsmState* State = StateMap.FindRef(InState);

	if (not State)
	{
		return false;
	}

	if (TransitionState)
	{
		if (TransitionState->GetWeight() > 0.5f)
		{
			ActiveState->OnLeave(Listener);
			ActiveState->Detach(Blender);
		}
		else
		{
			TransitionState->Detach(Blender);

			ActiveState->OnLeave(Listener);

			TransitionState = ActiveState;
		}
	}
	else
	{
		ActiveState->OnLeave(Listener);

		TransitionState = ActiveState;
	}

	if (State->GetRefCount() > 1)
	{
		State = CreateState(State->GetStateData());
	}

	ActiveState = State;

	float StartTime = 0.0f;

	switch (InTransitionParams.Type)
	{
		case anm::AsmTransitionType_Continue:
			StartTime = InTransitionParams.StartTime + InOverrunTime;
			break;
		case anm::AsmTransitionType_Match:
			StartTime = TransitionState->GetLocalTime();
			break;
		case anm::AsmTransitionType_Random:
			StartTime = InTransitionParams.StartTime + mm::ThreadRand::Float(InTransitionParams.Duration);
			break;
		case anm::AsmTransitionType_Overlap:
			StartTime = TransitionState->GetLocalTime() - InStartTime;
			break;
	}

	ActiveState->SetLocalTime(StartTime);

	if (InBlendParams.Duration <= FLT_EPSILON)
	{
		TransitionState->Detach(Blender);
		TransitionState = nullptr;

		ActiveState->SetWeight(1.0f);

		TransitionBlendParams = nullptr;
	}
	else
	{
		ActiveState->SetWeight(0.0f);
		TransitionState->SetWeight(1.0f);

		TransitionBlendParams = &InBlendParams;
	}

	TransitionBlendTime = 0.0f;

	ActiveState->Attach(Blender);
	ActiveState->OnEnter(Listener);

	return true;
}

bool anm::StateMachine::EaseInAdditiveState(const char* InState, float InDuration, float InWeight, anm::AsmBlendMode InBlendMode, anm::AsmBlendCurve InBlendCurve)
{
	anm::AsmState* State = StateMap.FindRef(InState);

	if (not State)
	{
		return false;
	}

	if (State->GetRefCount() > 1)
	{
		State = CreateState(State->GetStateData());
	}

	anm::AsmAdditiveState& AdditiveState = AdditiveStateMap.FindOrAdd(InState);

	AdditiveState.EaseIn(Blender, Listener, State, InDuration, InWeight, InBlendMode, InBlendCurve);

	return true;
}

bool anm::StateMachine::EaseOutAdditiveState(const char* InState, float InDuration, anm::AsmBlendMode InBlendMode, anm::AsmBlendCurve InBlendCurve)
{
	anm::AsmAdditiveState* AdditiveState = AdditiveStateMap.Find(InState);

	if (not AdditiveState)
	{
		return false;
	}

	AdditiveState->EaseOut(Blender, Listener, InDuration, InBlendMode, InBlendCurve);

	return true;
}

bool anm::StateMachine::SetAdditiveStateWeight(const char* InState, float InWeight)
{
	anm::AsmAdditiveState* AdditiveState = AdditiveStateMap.Find(InState);

	if (not AdditiveState)
	{
		return false;
	}

	AdditiveState->SetWeight(InWeight);

	return true;
}

bool anm::StateMachine::SetAdditiveStateSpeed(const char* InState, float InSpeed)
{
	anm::AsmAdditiveState* AdditiveState = AdditiveStateMap.Find(InState);

	if (not AdditiveState)
	{
		return false;
	}

	AdditiveState->SetSpeed(InSpeed);

	return true;
}

bool anm::StateMachine::IsActiveAdditiveState(const char* InState) const
{
	return AdditiveStateMap.Find(InState);
}

const char* anm::StateMachine::GetState() const
{
	if (not ActiveState)
	{
		return nullptr;
	}

	return ActiveState->GetStateData()->GetResState()->Name;
}

float anm::StateMachine::GetLocalTime() const
{
	if (not ActiveState)
	{
		return 0.0f;
	}

	return ActiveState->GetLocalTime();
}

float anm::StateMachine::GetSpeed() const
{
	if (not ActiveState)
	{
		return 0.0f;
	}

	return ActiveState->GetSpeed();
}

uint64 anm::StateMachine::GetAttribute() const
{
	if (not ActiveState)
	{
		return 0;
	}

	return ActiveState->GetStateData()->GetResState()->Attribute;
}

bool anm::StateMachine::IsEnd() const
{
	if (not ActiveState)
	{
		return false;
	}

	return ActiveState->IsEnd();
}

bool anm::StateMachine::IsLoop() const
{
	if (not ActiveState)
	{
		return false;
	}

	return ActiveState->IsLoop();
}

bool anm::StateMachine::IsBlend() const
{
	return TransitionBlendParams != nullptr;
}
