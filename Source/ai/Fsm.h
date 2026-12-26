#pragma once

#include "ai.h"

#include "State.h"

#include "mm/FixedArray.h"
#include "mm/InlineQueue.h"

MM_NAMESPACE(ai)

MM_FORWARD_TEMPLATE template <typename TStateType>
class Fsm : public mm::NoCopy
{
public:
	using EnumType = TStateType::EnumType;
	using ContextType = TStateType::ContextType;
	using UpdateContextType = TStateType::UpdateContextType;
	using EventContextType = TStateType::EventContextType;

	struct StateInfo
	{
		TStateType* (*CreateFunction)(void*) = nullptr;
	};

	explicit Fsm(mm::MemHandle InMemHandle)
	{
		MemHandle = InMemHandle;
	}

	~Fsm()
	{
		Cleanup();
	}

	void BeginSetup(ContextType InContext, uint32 InStateCount)
	{
		MM_ASSERT(not State);

		Context = InContext;
		StateInfos.Initialize(MemHandle, InStateCount);
		bSetup = true;
	}

	void EndSetup()
	{
		bSetup = false;
		WorkBuffer = mm::Malloc(MM_TAG_ALLOC(MemHandle), 2 * StateBufferSize);
		StateBufferQueue.PushBack(WorkBuffer);
		StateBufferQueue.PushBack(mm::Mem::Offset(WorkBuffer, StateBufferSize));
	}

	void Cleanup()
	{
		ClearState();

		StateInfos.Finalize();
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

		State->OnUpdate(Context, InUpdateContext);

		if (State->SwitchType != EnumType(-1))
		{
			SetStateImpl(State->SwitchType);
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

		bool bResult = State->OnEvent(Context, InEventContext);

		if (bResult)
		{
			if (State->SwitchType != EnumType(-1))
			{
				SetStateImpl(State->SwitchType);
			}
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

		MM_ASSERT(StateInfos[InType].CreateFunction);

		void* StateBuffer = StateBufferQueue.PopFront();

		State = StateInfos[InType].CreateFunction(StateBuffer);
		State->Type = InType;

		if (PrevState)
		{
			PrevState->OnLeave(Context, State);

			State->OnEnter(Context, PrevState);

			mm::Destruct(PrevState);

			StateBufferQueue.PushBack(PrevState);
		}
		else
		{
			State->OnEnter(Context, nullptr);
		}
	}

	void ClearState()
	{
		if (not State)
		{
			return;
		}

		State->OnLeave(Context, nullptr);

		mm::Destruct(State);

		StateBufferQueue.PushBack(State);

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
	void AddState(EnumType InType)
	{
		MM_ASSERT(bSetup);
		MM_ASSERT(not StateInfos[InType].CreateFunction);

		StateInfos[InType].CreateFunction = &StateCreateHelper<TState>;

		StateBufferSize = mm::Math::Max(StateBufferSize, sizeof(TState));
	}

private:
	mm::MemHandle MemHandle;
	ContextType Context = ContextType();
	TStateType* State = nullptr;
	uint32 StateBufferSize = 0;
	bool bSetup = false;
	bool bUpdating = false;
	mm::FixedArray<StateInfo> StateInfos;
	mm::InlineQueue<void*, 2> StateBufferQueue;
	void* WorkBuffer = nullptr;
};

MM_NAMESPACE_END()
