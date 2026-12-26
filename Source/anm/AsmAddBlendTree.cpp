#include "AsmAddBlendTree.h"

#include "AsmBlender.h"
#include "AsmClip.h"
#include "AsmStateData.h"
#include "AsmVariable.h"
#include "ResAsmStateArray.h"

anm::AsmAddBlendTree::AsmAddBlendTree(const anm::AsmStateData* InStateData, anm::ResAsmAddTree* InResBlendTree, const mm::Vector<anm::AsmVariable>* InVariables, mm::MemHandle InMemHandle)
	: anm::AsmState(InStateData, InMemHandle)
{
	ResBlendTree = InResBlendTree;

	uint32 ClipCount = InStateData->GetClips().GetSize();

	Clips.Create(MM_TAG_ALLOC(InMemHandle), ClipCount);

	for (uint32 i = 0; i < ClipCount; ++i)
	{
		Clips[i].Setup(&InStateData->GetClips()[i], InMemHandle);
	}

	Variables = InVariables;
}

anm::AsmAddBlendTree::~AsmAddBlendTree()
{
	for (uint32 i = 0; i < Clips.GetSize(); ++i)
	{
		Clips[i].Cleanup();
	}

	Clips.Destroy(MemHandle);
}

void anm::AsmAddBlendTree::Attach(anm::AsmBlender* InBlender)
{
	for (anm::AsmClip& Clip : Clips)
	{
		InBlender->AddClip(&Clip);
	}
}

void anm::AsmAddBlendTree::Detach(anm::AsmBlender* InBlender)
{
	for (anm::AsmClip& Clip : Clips)
	{
		InBlender->RemoveClip(&Clip);
	}
}

void anm::AsmAddBlendTree::Update(float InDeltaTime, anm::IAsmListener* InListener)
{
	AdjustWeight();

	if (Clips[0].Update(InDeltaTime, InListener))
	{
		IterAdd();
	}

	for (uint32 i = 1; i < Clips.GetSize(); ++i)
	{
		Clips[i].Update(InDeltaTime, nullptr);
	}
}

void anm::AsmAddBlendTree::SetLocalTime(float InTime)
{
	for (anm::AsmClip& Clip : Clips)
	{
		Clip.SetLocalTime(InTime);
	}
}

float anm::AsmAddBlendTree::GetLocalTime()
{
	return Clips[0].GetLocalTime();
}

void anm::AsmAddBlendTree::OnEnter(anm::IAsmListener* InListener)
{
	IterInit();
	SetSpeed(1.0f);
	NotifyEnter(InListener);
}

void anm::AsmAddBlendTree::OnLeave(anm::IAsmListener* InListener)
{
	NotifyLeave(InListener);
}

void anm::AsmAddBlendTree::OnSetSpeed()
{
	for (anm::AsmClip& Clip : Clips)
	{
		Clip.SetSpeed(Speed);
	}
}

void anm::AsmAddBlendTree::OnSetWeight()
{
	AdjustWeight();
}

anm::AsmClip* anm::AsmAddBlendTree::GetBaseClip()
{
	return &Clips[0];
}

void anm::AsmAddBlendTree::AdjustWeight()
{
	for (uint32 i = 0; i < ResBlendTree->Clips.GetSize(); ++i)
	{
		Clips[i].SetWeight(Weight);
	}

	uint32 IndexOffset = ResBlendTree->Clips.GetSize();

	for (uint32 i = 0; i < ResBlendTree->AddClips.GetSize(); ++i)
	{
		float BlendWeight;

		(*Variables)[ResBlendTree->AddClips[i].VariableIndex].GetValueFloat(BlendWeight);

		Clips[IndexOffset + i].SetWeight(Weight * BlendWeight);
	}
}
