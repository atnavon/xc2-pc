#include "GfEventAnimMot.h"

#include "GfComModel.h"

#include "anm/Binding.h"
#include "anm/Blender.h"
#include "anm/Control.h"
#include "anm/Factory.h"
#include "anm/Util.h"

#include "fw/AnimationManager.h"

void GfEventAnimMot::Setup(GfComModel* InModelComponent, anm::AsmData* InAsmData, bool bInLocalSpace)
{
	ModelComponent = InModelComponent;
	AsmData = InAsmData;

	anm::Pose* Pose = InModelComponent->GetPose();

	if (not Pose)
	{
		return;
	}

	Blender = anm::Factory::CreateBlender(InModelComponent->GetSkeleton(), GfMem_Anim);

	Updater.Bind(Blender);

	if (not Updater.IsBound())
	{
		return;
	}

	PoseSampler.SetLocalSpace(bInLocalSpace);
	PoseSampler.Bind(Blender, Pose, InModelComponent->GetExtraTrackBuffer());
}

void GfEventAnimMot::Cleanup(uint8 InLayerIndex)
{
	Stop(InLayerIndex);

	for (uint32 i = 0; i < EaseControls.GetSize(); ++i)
	{
		Blender->RemoveControl(EaseControls[i]);

		mm::SafeRelease(EaseControls[i]);
	}

	PoseSampler.Unbind();
	Updater.Unbind();

	mm::SafeRelease(Blender);

	EaseControls.Clear();
	EaseStates.Clear();
}

void GfEventAnimMot::Init(uint8 InLayerIndex, const void** InBinDatas, uint32 InAnimCount)
{
	if (not InAnimCount)
	{
		return;
	}

	if (not Blender)
	{
		return;
	}

	Stop(InLayerIndex);

	for (uint32 i = 0; i < InAnimCount; ++i)
	{
		anm::Binding* Binding = anm::Binding::Import(InBinDatas[i]);
		anm::Control* Control = anm::Factory::CreateControl(Binding, GfMem_Anim);

		AnimControls[i] = Control;
		AnimDurations[i] = anm::Util::GetDuration(Binding);
		Blender->AddControl(Control);

		Binding->Release();
	}

	if (fw::AnimationManager* AnimationManager = fw::AnimationManager::GetPtr())
	{
		AnimationManager->AddControlUpdater(InLayerIndex, &Updater);
		AnimationManager->AddPoseSampler(InLayerIndex, &PoseSampler);

		bBound = true;
	}

	for (uint32 i = 0; i < InAnimCount; ++i)
	{
		AnimControls[i]->SetSpeed(0.0f);
		AnimControls[i]->SetWeight(i ? 0.0f : 1.0f);
	}

	AnimIndex = 0;
	AnimCount = InAnimCount;
	Speed = 1.0f;
}

void GfEventAnimMot::Play(uint32 InAnimIndex, float InStartTime)
{
	if (InAnimIndex >= AnimCount)
	{
		return;
	}

	if (not Blender)
	{
		return;
	}

	for (uint32 i = 0; i < AnimCount; ++i)
	{
		anm::Control* Control = AnimControls[i];

		if (i == InAnimIndex)
		{
			Control->SetTime(InStartTime);
			Control->SetSpeed(Speed);
			Control->SetWeight(1.0f);
		}
		else
		{
			Control->SetSpeed(0.0f);
			Control->SetWeight(0.0f);
		}
	}

	AnimIndex = InAnimIndex;
}

void GfEventAnimMot::Stop(uint8 InLayerIndex)
{
	if (not Blender)
	{
		return;
	}

	if (bBound)
	{
		if (fw::AnimationManager* AnimationManager = fw::AnimationManager::GetPtr())
		{
			PoseSampler.Reset();

			AnimationManager->RemovePoseSampler(InLayerIndex, &PoseSampler);
			AnimationManager->RemoveControlUpdater(InLayerIndex, &Updater);
		}

		bBound = false;
	}

	for (uint32 i = 0; i < AnimCount; ++i)
	{
		Blender->RemoveControl(AnimControls[i]);

		mm::SafeRelease(AnimControls[i]);
	}

	AnimCount = 0;
	AnimIndex = 0;
	Speed = 1.0f;
}

void GfEventAnimMot::SetSpeed(float InSpeed)
{
	for (uint32 i = 0; i < AnimCount; ++i)
	{
		anm::Control* Control = AnimControls[i];

		if (i == AnimIndex)
		{
			Control->SetSpeed(InSpeed);
		}
		else
		{
			Control->SetSpeed(0.0f);
		}
	}

	Speed = InSpeed;
}

void GfEventAnimMot::SetWeights(const float* InWeights)
{
	if (not Blender)
	{
		return;
	}

	for (uint32 i = 0; i < AnimCount; ++i)
	{
		anm::Control* Control = AnimControls[i];

		Control->SetWeight(InWeights[i]);
	}
}

bool GfEventAnimMot::IsEnd() const
{
	if (not Blender)
	{
		return true;
	}

	return AnimControls[AnimIndex]->GetTime() >= AnimDurations[AnimIndex];
}

bool GfEventAnimMot::EaseIn(const char* InState)
{
	if (not Blender)
	{
		return false;
	}

	if (not AsmData)
	{
		return false;
	}

	for (const mm::Str32& State : EaseStates)
	{
		if (State.Equals(InState))
		{
			return false;
		}
	}

	const anm::Binding* Binding = anm::Util::GetAsmBinding(AsmData, InState, 0);

	if (not Binding)
	{
		return false;
	}

	anm::Control* Control = anm::Factory::CreateControl(Binding, GfMem_Anim);

	Blender->AddControl(Control);

	Control->SetWeight(1.0f);
	Control->SetSpeed(1.0f);

	EaseStates.Add(InState);
	EaseControls.Add(Control);

	return true;
}

bool GfEventAnimMot::EaseOut(const char* InState)
{
	if (not Blender)
	{
		return false;
	}

	for (uint32 i = 0; i < EaseStates.GetSize(); ++i)
	{
		if (EaseStates[i].Equals(InState))
		{
			Blender->RemoveControl(EaseControls[i]);

			mm::SafeRelease(EaseControls[i]);

			EaseControls.RemoveAt(i);
			EaseStates.RemoveAt(i);

			return true;
		}
	}

	return false;
}

bool GfEventAnimMot::SetEaseWeight(const char* InState, float InWeight)
{
	for (uint32 i = 0; i < EaseStates.GetSize(); ++i)
	{
		if (EaseStates[i].Equals(InState))
		{
			EaseControls[i]->SetWeight(InWeight);

			return true;
		}
	}

	return false;
}

bool GfEventAnimMot::SetEaseSpeed(const char* InState, float InSpeed)
{
	for (uint32 i = 0; i < EaseStates.GetSize(); ++i)
	{
		if (EaseStates[i].Equals(InState))
		{
			EaseControls[i]->SetSpeed(InSpeed);

			return true;
		}
	}

	return false;
}
