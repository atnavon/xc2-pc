#include "AsmSimplexState.h"

#include "AsmBlender.h"
#include "AsmStateData.h"

anm::AsmSimplexState::AsmSimplexState(const anm::AsmStateData* InStateData, mm::MemHandle InMemHandle)
	: anm::AsmState(InStateData, InMemHandle)
{
	Clip.Setup(&InStateData->GetClips()[0], InMemHandle);
}

anm::AsmSimplexState::~AsmSimplexState()
{
}

void anm::AsmSimplexState::Attach(anm::AsmBlender* InBlender)
{
	InBlender->AddClip(&Clip);
}

void anm::AsmSimplexState::Detach(anm::AsmBlender* InBlender)
{
	InBlender->RemoveClip(&Clip);
}

void anm::AsmSimplexState::Update(float InDeltaTime, anm::IAsmListener* InListener)
{
	if (Clip.Update(InDeltaTime, InListener))
	{
		IterAdd();
	}
}

void anm::AsmSimplexState::SetLocalTime(float InTime)
{
	Clip.SetLocalTime(InTime);
}

float anm::AsmSimplexState::GetLocalTime()
{
	return Clip.GetLocalTime();
}

void anm::AsmSimplexState::OnEnter(anm::IAsmListener* InListener)
{
	IterInit();
	SetSpeed(1.0f);
	NotifyEnter(InListener);
}

void anm::AsmSimplexState::OnLeave(anm::IAsmListener* InListener)
{
	NotifyLeave(InListener);
}

void anm::AsmSimplexState::OnSetSpeed()
{
	Clip.SetSpeed(Speed);
}

void anm::AsmSimplexState::OnSetWeight()
{
	Clip.SetWeight(Weight);
}

anm::AsmClip* anm::AsmSimplexState::GetBaseClip()
{
	return &Clip;
}
