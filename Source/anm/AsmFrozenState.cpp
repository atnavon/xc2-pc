#include "AsmFrozenState.h"

#include "AsmBlender.h"
#include "AsmClip.h"
#include "AsmStateData.h"

anm::AsmFrozenState::AsmFrozenState(const anm::AsmStateData* InStateData, mm::MemHandle InMemHandle)
	: anm::AsmState(InStateData, InMemHandle)
{
	Clip.Setup(&InStateData->GetClips()[0], InMemHandle);
}

anm::AsmFrozenState::~AsmFrozenState()
{
}

void anm::AsmFrozenState::Attach(anm::AsmBlender* InBlender)
{
	InBlender->AddClip(&Clip);
}

void anm::AsmFrozenState::Detach(anm::AsmBlender* InBlender)
{
	InBlender->RemoveClip(&Clip);
}

void anm::AsmFrozenState::Update(float InDeltaTime, anm::IAsmListener* InListener)
{
}

void anm::AsmFrozenState::SetLocalTime(float InTime)
{
}

float anm::AsmFrozenState::GetLocalTime()
{
	return Clip.GetLocalTime();
}

void anm::AsmFrozenState::OnEnter(anm::IAsmListener* InListener)
{
	Clip.SetLocalTime(StateData->GetClips()[0].GetStartTime());
	Clip.SetSpeed(0.0f);

	NotifyEnter(InListener);
}

void anm::AsmFrozenState::OnLeave(anm::IAsmListener* InListener)
{
	NotifyLeave(InListener);
}

void anm::AsmFrozenState::OnSetSpeed()
{
}

void anm::AsmFrozenState::OnSetWeight()
{
	Clip.SetWeight(Weight);
}

anm::AsmClip* anm::AsmFrozenState::GetBaseClip()
{
	return &Clip;
}
