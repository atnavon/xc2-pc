#include "AsmSpeedLerpBlendTree.h"

#include "AsmBlender.h"
#include "AsmStateData.h"
#include "AsmVariable.h"
#include "Control.h"
#include "ResAsmStateArray.h"
#include "Util.h"

anm::AsmSpeedLerpBlendTree::AsmSpeedLerpBlendTree(const anm::AsmStateData* InStateData, anm::ResAsmLerpTree* InResBlendTree, const mm::Vector<anm::AsmVariable>* InVariables, mm::MemHandle InMemHandle)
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

anm::AsmSpeedLerpBlendTree::~AsmSpeedLerpBlendTree()
{
	for (uint32 i = 0; i < Clips.GetSize(); ++i)
	{
		Clips[i].Cleanup();
	}

	Clips.Destroy(MemHandle);
}

void anm::AsmSpeedLerpBlendTree::Attach(anm::AsmBlender* InBlender)
{
	for (anm::AsmClip& Clip : Clips)
	{
		InBlender->AddClip(&Clip);
	}
}

void anm::AsmSpeedLerpBlendTree::Detach(anm::AsmBlender* InBlender)
{
	for (anm::AsmClip& Clip : Clips)
	{
		InBlender->RemoveClip(&Clip);
	}
}

void anm::AsmSpeedLerpBlendTree::Update(float InDeltaTime, anm::IAsmListener* InListener)
{
	AdjustSpeedAndWeight();

	if (Clips[0].Update(InDeltaTime, InListener))
	{
		IterAdd();
	}

	for (uint32 i = 1; i < Clips.GetSize(); ++i)
	{
		Clips[i].Update(InDeltaTime, nullptr);
	}
}

void anm::AsmSpeedLerpBlendTree::SetLocalTime(float InTime)
{
	Clips[0].SetLocalTime(InTime);

	if (anm::Control* BaseControl = Clips[0].GetControl())
	{
		float BaseDuration = anm::Util::GetDuration(BaseControl->GetBinding());

		for (uint32 i = 1; i < Clips.GetSize(); ++i)
		{
			if (anm::Control* Control = Clips[i].GetControl())
			{
				if (BaseDuration > FLT_EPSILON)
				{
					float Duration = anm::Util::GetDuration(Control->GetBinding());

					Clips[i].SetLocalTime((Duration / BaseDuration) * InTime);
				}
				else
				{
					Clips[i].SetLocalTime(0.0f);
				}
			}
		}
	}
}

float anm::AsmSpeedLerpBlendTree::GetLocalTime()
{
	return Clips[0].GetLocalTime();
}

void anm::AsmSpeedLerpBlendTree::OnEnter(anm::IAsmListener* InListener)
{
	IterInit();
	SetSpeed(1.0f);
	NotifyEnter(InListener);
}

void anm::AsmSpeedLerpBlendTree::OnLeave(anm::IAsmListener* InListener)
{
	NotifyLeave(InListener);
}

void anm::AsmSpeedLerpBlendTree::OnSetSpeed()
{
	AdjustSpeedAndWeight();
}

void anm::AsmSpeedLerpBlendTree::OnSetWeight()
{
	AdjustSpeedAndWeight();
}

anm::AsmClip* anm::AsmSpeedLerpBlendTree::GetBaseClip()
{
	return &Clips[0];
}

void anm::AsmSpeedLerpBlendTree::AdjustSpeedAndWeight()
{
	float Value;

	Variable->GetValueFloat(Value);

	uint32 Index0 = SearchIndex(Value);
	uint32 Index1 = Index0 + 1;

	anm::Control* Control0 = Clips[Index0].GetControl();

	if (not Control0)
	{
		return;
	}

	anm::Control* Control1 = Clips[Index1].GetControl();

	if (not Control1)
	{
		return;
	}

	float Value0 = ResBlendTree->LerpClips[Index0].VariableValue;
	float Value1 = ResBlendTree->LerpClips[Index1].VariableValue;
	float Duration0 = anm::Util::GetDuration(Control0->GetBinding());
	float Duration1 = anm::Util::GetDuration(Control1->GetBinding());
	float TimeDifference;

	if (Duration0 > FLT_EPSILON)
	{
		TimeDifference = Duration1 / Duration0;
	}
	else
	{
		TimeDifference = 0.0f;
	}

	float BlendWeight = mm::Math::Sat((Value - Value0) / (Value1 - Value0));
	float SpeedFactor = mm::Math::Lerp(Value0, Value1 * TimeDifference, BlendWeight);
	float BlendSpeed;

	if (mm::Math::Abs(SpeedFactor) > FLT_EPSILON)
	{
		BlendSpeed = Value / SpeedFactor;
	}
	else
	{
		BlendSpeed = 0.0f;
	}

	for (uint32 i = 0; i < Clips.GetSize(); ++i)
	{
		anm::AsmClip& Clip = Clips[i];

		if (i == Index0)
		{
			Clip.SetWeight(Weight * (1.0f - BlendWeight));
			Clip.SetSpeed(Speed * BlendSpeed);
		}
		else if (i == Index1)
		{
			Clip.SetWeight(Weight * BlendWeight);
			Clip.SetSpeed(Speed * BlendSpeed * TimeDifference);
		}
		else
		{
			Clip.SetWeight(0.0f);

			if (anm::Control* Control = Clip.GetControl())
			{
				float Duration = anm::Util::GetDuration(Control->GetBinding());

				if (Duration > FLT_EPSILON)
				{
					Clip.SetSpeed(BlendSpeed * (Duration0 / Duration));
				}
				else
				{
					Clip.SetSpeed(0.0f);
				}
			}
		}
	}
}

uint32 anm::AsmSpeedLerpBlendTree::SearchIndex(float InValue)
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
