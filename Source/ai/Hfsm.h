#pragma once

#include "ai.h"

#include "State.h"

#include "mm/InlineQueue.h"
#include "mm/Queue.h"
#include "mm/Vector.h"

MM_NAMESPACE(ai)

MM_FORWARD_TEMPLATE template <typename TStateType>
class Hfsm : public mm::NoCopy
{
public:
	using EnumType = TStateType::EnumType;
	using ContextType = TStateType::ContextType;
	using UpdateContextType = TStateType::UpdateContextType;
	using EventContextType = TStateType::EventContextType;

	struct StateInfo
	{
		TStateType* (*CreateFunction)(void*) = nullptr;
		EnumType ParentType = EnumType(-1);
	};

	explicit Hfsm(mm::MemHandle InMemHandle)
	{
		MemHandle = InMemHandle;
	}

	~Hfsm()
	{
		Cleanup();
	}

	void BeginSetup(ContextType InContext, uint32 InStateCount, uint32 InMaxDepth)
	{
		MM_ASSERT(not State);
		MM_ASSERT(InMaxDepth <= MAX_DEPTH);

		Context = InContext;
		StateInfos.Initialize(MemHandle);
		StateInfos.Resize(InStateCount);
		StateBufferQueue.Initialize(MemHandle, 2 * InMaxDepth);
		bSetup = true;
	}

	void EndSetup()
	{
		bSetup = false;
		WorkBuffer = mm::Malloc(MM_TAG_ALLOC(MemHandle), StateBufferQueue.GetCapacity() * StateBufferSize);

		for (uint32 i = 0; i < StateBufferQueue.GetCapacity(); ++i)
		{
			StateBufferQueue.PushBack(mm::Mem::OffsetStride(WorkBuffer, 0, StateBufferSize, i));
		}
	}

	void Cleanup()
	{
		ClearState();

		StateInfos.Clear();
		StateBufferQueue.Clear();

		mm::SafeFree(MemHandle, WorkBuffer);
	}

	void Update(UpdateContextType InUpdateContext)
	{
		if (not State)
		{
			return;
		}

		bUpdating = true;

		mm::InlineQueue<TStateType*, MAX_DEPTH> States;
		TStateType* StateIter = State;

		while (StateIter)
		{
			States.PushFront(StateIter);

			StateIter = StateIter->Parent;
		}

		for (TStateType* IterState : States)
		{
			IterState->OnUpdate(Context, InUpdateContext);

			EnumType NewStateType = IterState->SwitchType;

			if (NewStateType != EnumType(-1))
			{
				IterState->SwitchType = EnumType(-1);

				SetStateImpl(NewStateType);

				break;
			}
		}

		bUpdating = false;
	}

	bool ExecEvent(EventContextType InEventContext)
	{
		if (not State)
		{
			return false;
		}

		bUpdating = true;

		bool bResult = false;
		TStateType* StateIter = State;

		while (StateIter)
		{
			if (StateIter->OnEvent(Context, InEventContext))
			{
				EnumType NewStateType = StateIter->SwitchType;

				if (NewStateType != EnumType(-1))
				{
					StateIter->SwitchType = EnumType(-1);

					SetStateImpl(NewStateType);
				}

				bResult = true;

				break;
			}

			StateIter = StateIter->Parent;
		}

		bUpdating = false;

		return bResult;
	}

	void SetState(EnumType InType)
	{
		MM_ASSERT(not bUpdating);

		SetStateImpl(InType);
	}

	void SetStateImpl(EnumType InType)
	{
		TStateType* PrevState = State;

		if (PrevState and PrevState->Type == InType)
		{
			void* StateBuffer = StateBufferQueue.PopFront();

			State = StateInfos[InType].CreateFunction(StateBuffer);
			State->Type = InType;
			State->Parent = PrevState->Parent;

			PrevState->OnLeave(Context, State);

			State->OnEnter(Context, PrevState);

			mm::Destruct(PrevState);

			StateBufferQueue.PushBack(PrevState);

			return;
		}

		mm::InlineQueue<TStateType*, MAX_DEPTH> PrevStates;
		TStateType* StateIter = State;

		while (StateIter)
		{
			PrevStates.PushFront(StateIter);

			StateIter = StateIter->Parent;
		}

		mm::InlineQueue<EnumType, MAX_DEPTH> NewStateTypes;

		NewStateTypes.PushFront(InType);

		EnumType IterType = StateInfos[InType].ParentType;

		while (IterType != EnumType(-1))
		{
			NewStateTypes.PushFront(IterType);

			IterType = StateInfos[IterType].ParentType;
		}

		TStateType* ParentState = nullptr;

		for (auto Iter = PrevStates.Iter(); Iter; ++Iter)
		{
			if (NewStateTypes.IsEmpty())
			{
				break;
			}

			TStateType* IterState = *Iter;

			if (IterState->Type != NewStateTypes.PeekFront())
			{
				break;
			}

			ParentState = IterState;

			Iter.RemoveCurrent();
			NewStateTypes.PopFront();
		}

		mm::InlineQueue<TStateType*, MAX_DEPTH> NewStates;

		for (EnumType NewStateType : NewStateTypes)
		{
			void* StateBuffer = StateBufferQueue.PopFront();

			TStateType* NewState = StateInfos[NewStateType].CreateFunction(StateBuffer);

			NewState->Type = NewStateType;
			NewState->Parent = ParentState;

			NewStates.PushBack(NewState);

			ParentState = NewState;
		}

		for (int32 i = PrevStates.GetSize() - 1; i >= 0; --i)
		{
			PrevStates[i]->OnLeave(Context, ParentState);
		}

		for (TStateType* NewState : NewStates)
		{
			NewState->OnEnter(Context, PrevState);
		}

		for (int32 i = PrevStates.GetSize() - 1; i >= 0; --i)
		{
			mm::Destruct(PrevStates[i]);

			StateBufferQueue.PushBack(PrevStates[i]);
		}

		State = ParentState;
	}

	void ClearState()
	{
		if (not State)
		{
			return;
		}

		TStateType* StateIter = State;

		while (StateIter)
		{
			StateIter->OnLeave(Context, nullptr);
			StateIter = StateIter->Parent;
		}

		StateIter = State;

		while (StateIter)
		{
			TStateType* ParentState = StateIter->Parent;

			mm::Destruct(StateIter);

			StateBufferQueue.PushBack(StateIter);

			StateIter = ParentState;
		}

		State = nullptr;
	}

	EnumType GetState() const
	{
		if (not State)
		{
			return EnumType(-1);
		}

		return State->Type;
	}

	template <typename TState>
	static TStateType* StateCreateHelper(void* InBuffer)
	{
		return new (InBuffer) TState();
	}

	template <typename TState>
	void AddState(EnumType InType, EnumType InParentType = EnumType(-1))
	{
		MM_ASSERT(bSetup);
		MM_ASSERT(not StateInfos[InType].CreateFunction);

		StateInfos[InType].CreateFunction = &StateCreateHelper<TState>;
		StateInfos[InType].ParentType = InParentType;

		StateBufferSize = mm::Math::Max(StateBufferSize, sizeof(TState));
	}

private:
	static constexpr uint32 MAX_DEPTH = 8;

	mm::MemHandle MemHandle;
	ContextType Context = ContextType();
	TStateType* State = nullptr;
	uint32 StateBufferSize = 0;
	bool bSetup = false;
	bool bUpdating = false;
	mm::Vector<StateInfo> StateInfos;
	mm::Queue<void*> StateBufferQueue;
	void* WorkBuffer = nullptr;
};

MM_NAMESPACE_END()
