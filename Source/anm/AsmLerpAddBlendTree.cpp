#include "AsmLerpAddBlendTree.h"

#include "AsmBlender.h"
#include "AsmClip.h"
#include "AsmStateData.h"
#include "AsmVariable.h"
#include "ResAsmStateArray.h"

anm::AsmLerpAddBlendTree::AsmLerpAddBlendTree(const anm::AsmStateData* InStateData, anm::ResAsmLerpAddTree* InResBlendTree, mm::Vector<anm::AsmVariable>* InVariables, mm::MemHandle InMemHandle)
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

anm::AsmLerpAddBlendTree::~AsmLerpAddBlendTree()
{
	for (uint32 i = 0; i < Clips.GetSize(); ++i)
	{
		Clips[i].Cleanup();
	}

	Clips.Destroy(MemHandle);
}

void anm::AsmLerpAddBlendTree::Attach(anm::AsmBlender* InBlender)
{
	for (anm::AsmClip& Clip : Clips)
	{
		InBlender->AddClip(&Clip);
	}
}

void anm::AsmLerpAddBlendTree::Detach(anm::AsmBlender* InBlender)
{
	for (anm::AsmClip& Clip : Clips)
	{
		InBlender->RemoveClip(&Clip);
	}
}

void anm::AsmLerpAddBlendTree::Update(float InDeltaTime, anm::IAsmListener* InListener)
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

void anm::AsmLerpAddBlendTree::SetLocalTime(float InTime)
{
	for (anm::AsmClip& Clip : Clips)
	{
		Clip.SetLocalTime(InTime);
	}
}

float anm::AsmLerpAddBlendTree::GetLocalTime()
{
	return Clips[0].GetLocalTime();
}

void anm::AsmLerpAddBlendTree::OnEnter(anm::IAsmListener* InListener)
{
	IterInit();
	SetSpeed(1.0f);
	NotifyEnter(InListener);
}

void anm::AsmLerpAddBlendTree::OnLeave(anm::IAsmListener* InListener)
{
	NotifyLeave(InListener);
}

void anm::AsmLerpAddBlendTree::OnSetSpeed()
{
	for (anm::AsmClip& Clip : Clips)
	{
		Clip.SetSpeed(Speed);
	}
}

void anm::AsmLerpAddBlendTree::OnSetWeight()
{
	AdjustWeight();
}

anm::AsmClip* anm::AsmLerpAddBlendTree::GetBaseClip()
{
	return &Clips[0];
}

void anm::AsmLerpAddBlendTree::AdjustWeight()
{
	for (uint32 i = 0; i < ResBlendTree->Clips.GetSize(); ++i)
	{
		Clips[i].SetWeight(Weight);
	}

	float Value;

	Variable->GetValueFloat(Value);

	uint32 Index = SearchIndex(Value);
	float RefValue = ResBlendTree->LerpClips[Index].VariableValue;
	float BlendWeight;

	if (mm::Math::Abs(RefValue) > FLT_EPSILON)
	{
		BlendWeight = Value / RefValue;
	}
	else
	{
		BlendWeight = 0.0f;
	}

	uint32 IndexOffset = ResBlendTree->Clips.GetSize();

	for (uint32 i = 0; i < ResBlendTree->LerpClips.GetSize(); ++i)
	{
		if (i == Index)
		{
			Clips[IndexOffset + i].SetWeight(Weight * BlendWeight);
		}
		else
		{
			Clips[IndexOffset + i].SetWeight(0.0f);
		}
	}
}

uint32 anm::AsmLerpAddBlendTree::SearchIndex(float InValue)
{
	uint32 Index = ResBlendTree->LerpClips.LowerBound([InValue](const anm::ResAsmLerpClip& IterNode)
	{
		return IterNode.VariableValue < InValue;
	});

	if (Index == NO_INDEX)
	{
		Index = ResBlendTree->LerpClips.GetSize() - 1;
	}

	if (InValue < 0.0f)
	{
		if (Index != 0)
		{
			--Index;
		}
	}

	return Index;
}
