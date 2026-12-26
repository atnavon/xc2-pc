#include "AsmLerpBlendTree.h"

#include "AsmBlender.h"
#include "AsmClip.h"
#include "AsmStateData.h"
#include "AsmVariable.h"
#include "ResAsmStateArray.h"

anm::AsmLerpBlendTree::AsmLerpBlendTree(const anm::AsmStateData* InStateData, anm::ResAsmLerpTree* InResBlendTree, mm::Vector<anm::AsmVariable>* InVariables, mm::MemHandle InMemHandle)
	: anm::AsmState(InStateData, InMemHandle)
{
	ResBlendTree = InResBlendTree;

	uint32 ClipCount = InStateData->GetClips().GetSize();

	Clips.Create(MM_TAG_ALLOC(InMemHandle), ClipCount);

	for (uint32 i = 0; i < ClipCount; ++i)
	{
		Clips[i].Setup(&InStateData->GetClips()[i], InMemHandle);
	}

	Variable = &(*InVariables)[InResBlendTree->VariableIndex];

	MM_ASSERT(Variable->GetResVariable()->Type == anm::AsmVariableType_Float);
}

anm::AsmLerpBlendTree::~AsmLerpBlendTree()
{
	for (uint32 i = 0; i < Clips.GetSize(); ++i)
	{
		Clips[i].Cleanup();
	}

	Clips.Destroy(MemHandle);
}

void anm::AsmLerpBlendTree::Attach(anm::AsmBlender* InBlender)
{
	for (anm::AsmClip& Clip : Clips)
	{
		InBlender->AddClip(&Clip);
	}
}

void anm::AsmLerpBlendTree::Detach(anm::AsmBlender* InBlender)
{
	for (anm::AsmClip& Clip : Clips)
	{
		InBlender->RemoveClip(&Clip);
	}
}

void anm::AsmLerpBlendTree::Update(float InDeltaTime, anm::IAsmListener* InListener)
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

void anm::AsmLerpBlendTree::SetLocalTime(float InTime)
{
	for (anm::AsmClip& Clip : Clips)
	{
		Clip.SetLocalTime(InTime);
	}
}

float anm::AsmLerpBlendTree::GetLocalTime()
{
	return Clips[0].GetLocalTime();
}

void anm::AsmLerpBlendTree::OnEnter(anm::IAsmListener* InListener)
{
	IterInit();
	SetSpeed(1.0f);
	NotifyEnter(InListener);
}

void anm::AsmLerpBlendTree::OnLeave(anm::IAsmListener* InListener)
{
	NotifyLeave(InListener);
}

void anm::AsmLerpBlendTree::OnSetSpeed()
{
	for (anm::AsmClip& Clip : Clips)
	{
		Clip.SetSpeed(Speed);
	}
}

void anm::AsmLerpBlendTree::OnSetWeight()
{
	AdjustWeight();
}

anm::AsmClip* anm::AsmLerpBlendTree::GetBaseClip()
{
	return &Clips[0];
}

void anm::AsmLerpBlendTree::AdjustWeight()
{
	float Value;

	Variable->GetValueFloat(Value);

	uint32 Index0 = SearchIndex(Value);
	uint32 Index1 = Index0 + 1;
	float Value0 = ResBlendTree->LerpClips[Index0].VariableValue;
	float Value1 = ResBlendTree->LerpClips[Index1].VariableValue;
	float BlendWeight = (Value - Value1) / (Value0 - Value1);

	for (uint32 i = 0; i < Clips.GetSize(); ++i)
	{
		anm::AsmClip& Clip = Clips[i];

		if (i == Index0)
		{
			Clip.SetWeight(Weight * BlendWeight);
		}
		else if (i == Index1)
		{
			Clip.SetWeight(Weight * (1.0f - BlendWeight));
		}
		else
		{
			Clip.SetWeight(0.0f);
		}
	}
}

uint32 anm::AsmLerpBlendTree::SearchIndex(float InValue)
{
	uint32 Index = ResBlendTree->LerpClips.UpperBound([InValue](const anm::ResAsmLerpClip& IterNode)
	{
		return InValue < IterNode.VariableValue;
	});

	if (Index == NO_INDEX)
	{
		Index = ResBlendTree->LerpClips.GetSize() - 1;
	}

	if (Index != 0)
	{
		--Index;
	}

	return Index;
}
