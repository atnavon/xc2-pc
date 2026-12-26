#include "GfEventAnimAsm.h"

#include "GfAnimCommon.h"
#include "GfComAsm.h"
#include "GfComModel.h"

#include "anm/AsmControl.h"
#include "anm/Factory.h"
#include "anm/Util.h"

#include "fw/AnimationManager.h"
#include "fw/Transform.h"

GfEventAnimAsm::GfEventAnimAsm()
{
	PendingCallbackData.Initialize(GfMem_Program);
}

GfEventAnimAsm::~GfEventAnimAsm()
{
}

void GfEventAnimAsm::IAsmListener_Callback(anm::AsmListenerCallbackType InType, const anm::AsmNotify& InNotify)
{
	GfAsmCallbackData& CallbackData = PendingCallbackData.Add();

	CallbackData.Type = InType;
	CallbackData.Notify = &InNotify;
}

void GfEventAnimAsm::Setup(uint8 InLayerIndex, GfComModel* InModelComponent, anm::AsmData* InAsmData, const char* InState, bool bInLocalSpace)
{
	ModelComponent = InModelComponent;

	if (not InAsmData)
	{
		return;
	}

	anm::Pose* Pose = InModelComponent->GetPose();

	if (not Pose)
	{
		return;
	}

	Control = anm::Factory::CreateAsmControl(InAsmData, GfMem_Anim);

	Updater.Bind(Control);

	if (not Updater.IsBound())
	{
		return;
	}

	PoseSampler.SetLocalSpace(bInLocalSpace);
	PoseSampler.Bind(Control, Pose, InModelComponent->GetExtraTrackBuffer());

	if (not PoseSampler.IsBound())
	{
		return;
	}

	if (fw::AnimationManager* AnimationManager = fw::AnimationManager::GetPtr())
	{
		AnimationManager->AddControlUpdater(InLayerIndex, &Updater);
		AnimationManager->AddPoseSampler(InLayerIndex, &PoseSampler);

		bBound = true;
	}

	Control->SetListener(this);

	PendingCallbackData.Expand(32);

	Control->GetLayer(GfAnimLayer_Main).SetState(InState, false);
	Control->GetLayer(GfAnimLayer_Main).ExecCommand("C_idle");
}

void GfEventAnimAsm::Cleanup(uint8 InLayerIndex)
{
	if (not Control)
	{
		return;
	}

	if (bBound)
	{
		if (fw::AnimationManager* AnimationManager = fw::AnimationManager::GetPtr())
		{
			AnimationManager->RemovePoseSampler(InLayerIndex, &PoseSampler);
			AnimationManager->RemoveControlUpdater(InLayerIndex, &Updater);
		}

		bBound = false;
	}

	PoseSampler.Unbind();
	Updater.Unbind();

	PendingCallbackData.Clear();

	Control->SetListener(nullptr);

	mm::SafeRelease(Control);
}

void GfEventAnimAsm::ExecuteCallbacks(GfComEventAnim* InEventAnimComponent)
{
	for (const GfAsmCallbackData& PendingCallback : PendingCallbackData)
	{
		uint32 LayerIndex = NO_INDEX;

		for (uint32 i = 1; i < anm::NOTIFY_LAYER_MAX; ++i)
		{
			if (CallbackLayers[i].Callback and mm::String::Equals(CallbackLayers[i].Name, PendingCallback.Notify->Name))
			{
				LayerIndex = i;

				break;
			}
		}

		if (LayerIndex == NO_INDEX)
		{
			if (CallbackLayers[0].Callback)
			{
				LayerIndex = 0;
			}
		}

		if (LayerIndex != NO_INDEX)
		{
			CallbackLayers[LayerIndex].Callback(InEventAnimComponent, PendingCallback);
		}
	}

	PendingCallbackData.Clear();
}

void GfEventAnimAsm::SetCallback(uint32 InLayerIndex, const char* InName, const GfEventAnimAsmCallback& InCallback)
{
	CallbackLayers[InLayerIndex].Name = InName;
	CallbackLayers[InLayerIndex].Callback = InCallback;
}

bool GfEventAnimAsm::SetState(const char* InState, GfAnimLayer InLayer)
{
	if (not Control)
	{
		return false;
	}

	return Control->GetLayer(InLayer).SetState(InState, false);
}

bool GfEventAnimAsm::ExecCommand(const char* InCommand, GfAnimLayer InLayer)
{
	if (not Control)
	{
		return false;
	}

	return Control->GetLayer(InLayer).ExecCommand(InCommand);
}

bool GfEventAnimAsm::SetVariableFloat(const char* InVariable, float InValue)
{
	if (not Control)
	{
		return false;
	}

	return Control->SetVariableFloat(InVariable, InValue);
}

bool GfEventAnimAsm::SetVariableInt(const char* InVariable, int32 InValue)
{
	if (not Control)
	{
		return false;
	}

	return Control->SetVariableInt(InVariable, InValue);
}

bool GfEventAnimAsm::GetVariableFloat(const char* InVariable, float& OutValue)
{
	if (not Control)
	{
		return false;
	}

	return Control->GetVariableFloat(InVariable, OutValue);
}

bool GfEventAnimAsm::GetVariableInt(const char* InVariable, int32& OutValue)
{
	if (not Control)
	{
		return false;
	}

	return Control->GetVariableInt(InVariable, OutValue);
}

void GfEventAnimAsm::Pause(bool bInEnable)
{
	if (not Control)
	{
		return;
	}

	PoseSampler.SetPause(bInEnable);
}

void GfEventAnimAsm::SetLocalTime(float InTime, GfAnimLayer InLayer)
{
	if (not Control)
	{
		return;
	}

	return Control->GetLayer(InLayer).SetLocalTime(InTime);
}

void GfEventAnimAsm::SetSpeed(float InSpeed, GfAnimLayer InLayer)
{
	if (not Control)
	{
		return;
	}

	return Control->GetLayer(InLayer).SetSpeed(InSpeed);
}

bool GfEventAnimAsm::EaseIn(const char* InState, GfAnimLayer InLayer)
{
	if (not Control)
	{
		return false;
	}

	return Control->GetLayer(InLayer).EaseInAdditiveState(InState, 0.0f, 1.0f, anm::AsmBlendMode_Crossfade, anm::AsmBlendCurve_Linear);
}

bool GfEventAnimAsm::EaseOut(const char* InState, GfAnimLayer InLayer)
{
	if (not Control)
	{
		return false;
	}

	return Control->GetLayer(InLayer).EaseOutAdditiveState(InState, 0.0f, anm::AsmBlendMode_Crossfade, anm::AsmBlendCurve_Linear);
}

bool GfEventAnimAsm::SetEaseWeight(const char* InState, float InWeight, GfAnimLayer InLayer)
{
	if (not Control)
	{
		return false;
	}

	return Control->GetLayer(InLayer).SetAdditiveStateWeight(InState, InWeight);
}

bool GfEventAnimAsm::SetEaseSpeed(const char* InState, float InSpeed, GfAnimLayer InLayer)
{
	if (not Control)
	{
		return false;
	}

	return Control->GetLayer(InLayer).SetAdditiveStateSpeed(InState, InSpeed);
}

const char* GfEventAnimAsm::GetState(GfAnimLayer InLayer)
{
	if (not Control)
	{
		return nullptr;
	}

	return Control->GetLayer(InLayer).GetState();
}

bool GfEventAnimAsm::GetDuration(const char* InState, float& OutDuration)
{
	if (not Control)
	{
		return false;
	}

	const anm::AsmData* AsmData = Control->GetAsmData();

	if (not AsmData)
	{
		return false;
	}

	return anm::Util::GetAsmDuration(AsmData, InState, 0, OutDuration);
}

bool GfEventAnimAsm::GetLocomotionReference(const char* InState, float InTime, anm::Transform& OutTransform)
{
	if (not Control)
	{
		return false;
	}

	const anm::AsmData* AsmData = Control->GetAsmData();

	if (not AsmData)
	{
		return false;
	}

	return anm::Util::GetAsmLocomotionReference(AsmData, InState, InTime, 0, OutTransform);
}

fw::Transform GfEventAnimAsm::GetLocomotionTransform() const
{
	if (not Control)
	{
		return fw::Transform::Identity;
	}

	const anm::Transform& LocomotionTransform = Control->GetLocomotionTransform();

	return fw::Transform(LocomotionTransform.Position, LocomotionTransform.Rotation);
}

bool GfEventAnimAsm::IsEnd(GfAnimLayer InLayer) const
{
	if (not Control)
	{
		return true;
	}

	return Control->GetLayer(InLayer).IsEnd();
}
