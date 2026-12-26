#include "GfPackAnimMot.h"

#include "GfComModel.h"

#include "anm/Binding.h"
#include "anm/Control.h"
#include "anm/Factory.h"
#include "anm/Pose.h"
#include "anm/Util.h"

#include "fw/AnimationManager.h"

GfPackAnimMot::GfPackAnimMot()
{
}

GfPackAnimMot::~GfPackAnimMot()
{
}

void GfPackAnimMot::Setup(GfComModel* InModelComponent)
{
	ModelComponent = InModelComponent;
}

void GfPackAnimMot::Cleanup(uint8 InLayerIndex)
{
	Stop(InLayerIndex);
}

void GfPackAnimMot::ChangeLayer(uint8 InPrevLayerIndex, uint8 InNewLayerIndex)
{
	if (not Control)
	{
		return;
	}

	if (fw::AnimationManager* AnimationManager = fw::AnimationManager::GetPtr())
	{
		if (PoseSampler.IsBound())
		{
			AnimationManager->RemovePoseSampler(InPrevLayerIndex, &PoseSampler);
			AnimationManager->AddPoseSampler(InNewLayerIndex, &PoseSampler);
		}

		if (ControlUpdater.IsBound())
		{
			AnimationManager->RemoveControlUpdater(InPrevLayerIndex, &ControlUpdater);
			AnimationManager->AddControlUpdater(InNewLayerIndex, &ControlUpdater);
		}
	}
}

void GfPackAnimMot::Play(uint8 InLayerIndex, const void* InBinData, bool bInLocalSpace)
{
	if (not ModelComponent)
	{
		return;
	}

	anm::Pose* Pose = ModelComponent->GetPose();

	if (not Pose)
	{
		return;
	}

	anm::ExtraTrackBuffer* ExtraTrackBuffer = ModelComponent->GetExtraTrackBuffer();
	anm::Binding* Binding = anm::Binding::Import(InBinData);

	Duration = anm::Util::GetDuration(Binding);
	Control = anm::Factory::CreateControl(Binding, GfMem_Anim);

	mm::SafeRelease(Binding);

	ControlUpdater.Bind(Control);

	PoseSampler.SetLocalSpace(bInLocalSpace);
	PoseSampler.Bind(Control, Pose, ExtraTrackBuffer);

	if (fw::AnimationManager* AnimationManager = fw::AnimationManager::GetPtr())
	{
		if (ControlUpdater.IsBound())
		{
			AnimationManager->AddControlUpdater(InLayerIndex, &ControlUpdater);
		}

		if (PoseSampler.IsBound())
		{
			AnimationManager->AddPoseSampler(InLayerIndex, &PoseSampler);
		}
	}
}

void GfPackAnimMot::Stop(uint8 InLayerIndex)
{
	if (not Control)
	{
		return;
	}

	Duration = 0.0f;

	if (fw::AnimationManager* AnimationManager = fw::AnimationManager::GetPtr())
	{
		if (ControlUpdater.IsBound())
		{
			AnimationManager->RemoveControlUpdater(InLayerIndex, &ControlUpdater);
		}

		if (PoseSampler.IsBound())
		{
			AnimationManager->RemovePoseSampler(InLayerIndex, &PoseSampler);
		}
	}

	PoseSampler.Unbind();
	ControlUpdater.Unbind();

	mm::SafeRelease(Control);
}

void GfPackAnimMot::SetSpeed(float InSpeed)
{
	if (not Control)
	{
		return;
	}

	Control->SetSpeed(InSpeed);
}

bool GfPackAnimMot::IsPlayEnd() const
{
	if (not Control)
	{
		return true;
	}

	return Control->GetTime() >= Duration;
}
