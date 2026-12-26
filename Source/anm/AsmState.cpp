#include "AsmState.h"

#include "Animation.h"
#include "AsmCallbackDetector.h"
#include "AsmStateData.h"
#include "Binding.h"
#include "IAsmListener.h"
#include "ResAsmStateArray.h"
#include "Util.h"

anm::AsmState::AsmState(const anm::AsmStateData* InStateData, mm::MemHandle InMemHandle)
	: mm::BinaryRefObj(InMemHandle)
{
	StateData = InStateData;
}

anm::AsmState::~AsmState()
{
}

void anm::AsmState::IterInit()
{
	IterIndex = 0;
	IterCount = 0;

	if (anm::AsmAutoTransition* AutoTransition = StateData->GetResState()->AutoTransition)
	{
		IterCount = mm::ThreadRand::Int(AutoTransition->LoopCountMin, AutoTransition->LoopCountMax);
	}
	else if (const anm::Binding* Binding = StateData->GetClips()[0].GetBinding())
	{
		if (anm::Util::GetPlayMode(Binding) == anm::AnimationPlayMode_Single)
		{
			IterCount = 1;
		}
	}
}

void anm::AsmState::IterAdd()
{
	if (IterCount)
	{
		IterIndex++;
	}
	else if (IterIndex == 0)
	{
		IterIndex++;
	}
}

void anm::AsmState::NotifyEnter(anm::IAsmListener* InListener)
{
	if (not InListener)
	{
		return;
	}

	for (uint32 i = 0; i < anm::NOTIFY_LAYER_MAX; ++i)
	{
		const mm::Vector<anm::AsmNotify>& EnterNotifies = StateData->GetEnterNotifies(i);

		if (not EnterNotifies.IsEmpty())
		{
			anm::AsmCallbackDetector::Execute(InListener, anm::AsmListenerCallbackType_Enter, EnterNotifies);
		}

		for (const anm::AsmClipData& Clip : StateData->GetClips())
		{
			const mm::Vector<anm::AsmFrameNotify>& FrameNotifies = Clip.GetFrameNotifies(i);

			if (not FrameNotifies.IsEmpty())
			{
				anm::AsmCallbackDetector::ExecuteStartFrame(InListener, Clip.GetStartTime(), FrameNotifies);
			}
		}
	}
}

void anm::AsmState::NotifyLeave(anm::IAsmListener* InListener)
{
	if (not InListener)
	{
		return;
	}

	for (uint32 i = 0; i < anm::NOTIFY_LAYER_MAX; ++i)
	{
		const mm::Vector<anm::AsmNotify>& LeaveNotifies = StateData->GetLeaveNotifies(i);

		if (not LeaveNotifies.IsEmpty())
		{
			anm::AsmCallbackDetector::Execute(InListener, anm::AsmListenerCallbackType_Leave, LeaveNotifies);
		}
	}
}

bool anm::AsmState::IsEnd() const
{
	return IterCount and IterIndex >= IterCount;
}

bool anm::AsmState::IsLoop() const
{
	return IterCount == 0;
}

void anm::AsmState::SetSpeed(float InSpeed)
{
	Speed = InSpeed;

	OnSetSpeed();
}

float anm::AsmState::GetSpeed() const
{
	return Speed;
}

void anm::AsmState::SetWeight(float InWeight)
{
	Weight = InWeight;

	OnSetWeight();
}

float anm::AsmState::GetWeight() const
{
	return Weight;
}

const anm::AsmStateData* anm::AsmState::GetStateData() const
{
	return StateData;
}
