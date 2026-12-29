#include "GfComAsm.h"

#include "GfComModel.h"
#include "GfMessage.h"
#include "GfObj.h"

#include "anm/AsmControl.h"
#include "anm/AsmData.h"
#include "anm/Factory.h"
#include "anm/Util.h"

#include "fw/AnimationManager.h"

GfComAsm::GfComAsm()
{
	PendingCallbackData.Initialize(GfMem_Program);
}

GfComAsm::~GfComAsm()
{
}

void GfComAsm::ChangeLayer(uint8 InPrevLayerIndex, uint8 InNewLayerIndex)
{
	if (InPrevLayerIndex == InNewLayerIndex)
	{
		return;
	}

	if (fw::AnimationManager* AnimationManager = fw::AnimationManager::GetPtr())
	{
		if (PoseSampler.IsBound())
		{
			AnimationManager->RemovePoseSampler(GetLayerIndex(), &PoseSampler);
			AnimationManager->AddPoseSampler(InNewLayerIndex, &PoseSampler);
		}

		if (Updater.IsBound())
		{
			AnimationManager->RemoveControlUpdater(GetLayerIndex(), &Updater);
			AnimationManager->AddControlUpdater(InNewLayerIndex, &Updater);
		}
	}
}

bool GfComAsm::ReceiveMessage(fw::MessageObj* InSender, fw::Message& InMsg)
{
	switch (InMsg.Id)
	{
		case GfMsgObjSetAsmPlaybackSpeed::MessageId:
			ProcMsgObjSetAsmPlaybackSpeed(InSender, InMsg.As<GfMsgObjSetAsmPlaybackSpeed>());
			return true;
	}

	return false;
}

void GfComAsm::IAsmListener_Callback(anm::AsmListenerCallbackType InType, const anm::AsmNotify& InNotify)
{
	GfAsmCallbackData& CallbackData = PendingCallbackData.Add();

	CallbackData.Type = InType;
	CallbackData.Notify = &InNotify;
}

void GfComAsm::Cleanup()
{
	PendingCallbackData.Clear();

	if (Control)
	{
		if (fw::AnimationManager* AnimationManager = fw::AnimationManager::GetPtr())
		{
			if (PoseSampler.IsBound())
			{
				AnimationManager->RemovePoseSampler(GetLayerIndex(), &PoseSampler);

				PoseSampler.Unbind();
			}

			if (Updater.IsBound())
			{
				AnimationManager->RemoveControlUpdater(GetLayerIndex(), &Updater);

				Updater.Unbind();
			}
		}

		mm::SafeRelease(Control);
	}
}

void GfComAsm::Setup(const GfComAsmParams& InParams)
{
	if (not InParams.AsmData)
	{
		return;
	}

	GfComModel* ModelComponent = GetObj()->GetModelComponent();

	if (not ModelComponent)
	{
		return;
	}

	anm::Pose* Pose = ModelComponent->GetPose();

	if (not Pose)
	{
		return;
	}

	Control = anm::Factory::CreateAsmControl(InParams.AsmData, GfMem_Anim);

	if (Control)
	{
		Control->SetListener(this);

		if (InParams.StartState)
		{
			Control->GetLayer(0).SetState(InParams.StartState, InParams.bRandomStart);
		}

		if (fw::AnimationManager* AnimationManager = fw::AnimationManager::GetPtr())
		{
			Updater.Bind(Control);

			if (Updater.IsBound())
			{
				AnimationManager->AddControlUpdater(GetLayerIndex(), &Updater);
			}

			PoseSampler.SetLocalSpace(InParams.bLocalSpace);
			PoseSampler.Bind(Control, Pose, ModelComponent->GetExtraTrackBuffer());

			if (PoseSampler.IsBound())
			{
				AnimationManager->AddPoseSampler(GetLayerIndex(), &PoseSampler);
			}
		}
	}

	PendingCallbackData.Expand(32);
}

void GfComAsm::ProcMsgObjSetAsmPlaybackSpeed(fw::MessageObj* InSender, GfMsgObjSetAsmPlaybackSpeed& InMsg)
{
	SetSpeed(InMsg.Speed, InMsg.Layer);
}

void GfComAsm::ExecCallbacks()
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
			CallbackLayers[LayerIndex].Callback(this, PendingCallback);
		}
	}

	PendingCallbackData.Clear();
}

void GfComAsm::SetCallback(uint32 InLayerIndex, const char* InName, const GfAsmCallback& InCallback)
{
	CallbackLayers[InLayerIndex].Name = InName;
	CallbackLayers[InLayerIndex].Callback = InCallback;
}

bool GfComAsm::SetState(const char* InState, GfAnimLayer InLayer)
{
	if (not Control)
	{
		return false;
	}

	return Control->GetLayer(InLayer).SetState(InState, false);
}

bool GfComAsm::BlendState(const char* InState, const anm::AsmBlendParams& InBlendParams, GfAnimLayer InLayer)
{
	if (not GetState(InLayer))
	{
		return SetState(InState, InLayer);
	}

	return Control->GetLayer(InLayer).Transition(InState, anm::AsmTransitionParams(), InBlendParams, 0.0f, 0.0f);
}

const char* GfComAsm::GetState(GfAnimLayer InLayer)
{
	if (not Control)
	{
		return nullptr;
	}

	return Control->GetLayer(InLayer).GetState();
}

bool GfComAsm::HasState(const char* InName) const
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

	return AsmData->FindStateData(InName) != nullptr;
}

bool GfComAsm::ExecCommand(const char* InCommand, GfAnimLayer InLayer)
{
	if (not Control)
	{
		return false;
	}

	return Control->GetLayer(InLayer).ExecCommand(InCommand);
}

bool GfComAsm::SetVariableFloat(const char* InVariable, float InValue)
{
	if (not Control)
	{
		return false;
	}

	return Control->SetVariableFloat(InVariable, InValue);
}

bool GfComAsm::SetVariableInt(const char* InVariable, int32 InValue)
{
	if (not Control)
	{
		return false;
	}

	return Control->SetVariableInt(InVariable, InValue);
}

bool GfComAsm::GetVariableFloat(const char* InVariable, float& OutValue)
{
	if (not Control)
	{
		return false;
	}

	return Control->GetVariableFloat(InVariable, OutValue);
}

bool GfComAsm::GetVariableInt(const char* InVariable, int32& OutValue)
{
	if (not Control)
	{
		return false;
	}

	return Control->GetVariableInt(InVariable, OutValue);
}

const char* GfComAsm::GetAppendix(const char* InName)
{
	if (not Control)
	{
		return nullptr;
	}

	return anm::Util::GetAsmAppendix(Control->GetAsmData(), InName);
}

uint64 GfComAsm::GetAttribute(GfAnimLayer InLayer)
{
	if (not Control)
	{
		return 0;
	}

	return Control->GetLayer(InLayer).GetAttribute();
}

void GfComAsm::SetLocalTime(float InTime, GfAnimLayer InLayer)
{
	if (not Control)
	{
		return;
	}

	return Control->GetLayer(InLayer).SetLocalTime(InTime);
}

float GfComAsm::GetLocalTime(GfAnimLayer InLayer)
{
	if (not Control)
	{
		return 0.0f;
	}

	return Control->GetLayer(InLayer).GetLocalTime();
}

void GfComAsm::SetSpeed(float InSpeed, GfAnimLayer InLayer)
{
	if (not Control)
	{
		return;
	}

	return Control->GetLayer(InLayer).SetSpeed(InSpeed);
}

float GfComAsm::GetSpeed(GfAnimLayer InLayer)
{
	if (not Control)
	{
		return 0.0f;
	}

	return Control->GetLayer(InLayer).GetSpeed();
}

bool GfComAsm::EaseInAdditiveState(const char* InState, float InDuration, GfAnimLayer InLayer)
{
	if (not Control)
	{
		return false;
	}

	return Control->GetLayer(InLayer).EaseInAdditiveState(InState, InDuration, 1.0f, anm::AsmBlendMode_Crossfade, anm::AsmBlendCurve_Linear);
}

bool GfComAsm::EaseOutAdditiveState(const char* InState, float InDuration, GfAnimLayer InLayer)
{
	if (not Control)
	{
		return false;
	}

	return Control->GetLayer(InLayer).EaseOutAdditiveState(InState, InDuration, anm::AsmBlendMode_Crossfade, anm::AsmBlendCurve_Linear);
}

bool GfComAsm::SetAdditiveStateWeight(const char* InState, float InWeight, GfAnimLayer InLayer)
{
	if (not Control)
	{
		return false;
	}

	return Control->GetLayer(InLayer).SetAdditiveStateWeight(InState, InWeight);
}

bool GfComAsm::SetAdditiveStateSpeed(const char* InState, float InSpeed, GfAnimLayer InLayer)
{
	if (not Control)
	{
		return false;
	}

	return Control->GetLayer(InLayer).SetAdditiveStateSpeed(InState, InSpeed);
}

bool GfComAsm::IsActiveAdditiveState(const char* InState, GfAnimLayer InLayer)
{
	if (not Control)
	{
		return false;
	}

	return Control->GetLayer(InLayer).IsActiveAdditiveState(InState);
}

bool GfComAsm::IsEnd(GfAnimLayer InLayer)
{
	if (not Control)
	{
		return false;
	}

	return Control->GetLayer(InLayer).IsEnd();
}

bool GfComAsm::IsLoop(GfAnimLayer InLayer)
{
	if (not Control)
	{
		return false;
	}

	return Control->GetLayer(InLayer).IsLoop();
}

bool GfComAsm::IsBlend(GfAnimLayer InLayer)
{
	if (not Control)
	{
		return false;
	}

	return Control->GetLayer(InLayer).IsBlend();
}

bool GfComAsm::GetDuration(const char* InState, float& OutDuration)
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

bool GfComAsm::GetClipFPS(const char* InState, uint32 InClipIndex, float& OutFPS)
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

	const anm::Binding* Binding = anm::Util::GetAsmBinding(AsmData, InState, InClipIndex);

	if (not Binding)
	{
		return false;
	}

	OutFPS = anm::Util::GetFPS(Binding);

	return true;
}

bool GfComAsm::GetClipInvFPS(const char* InState, uint32 InClipIndex, float& OutFPS)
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

	const anm::Binding* Binding = anm::Util::GetAsmBinding(AsmData, InState, InClipIndex);

	if (not Binding)
	{
		return false;
	}

	OutFPS = anm::Util::GetInvFPS(Binding);

	return true;
}

bool GfComAsm::GetLocomotionReference(const char* InState, float InTime, anm::Transform& OutTransform)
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

bool GfComAsm::GetLocomotionDeltaReference(const char* InState, float InStartTime, float InEndTime, anm::Transform& OutTransform)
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

	return anm::Util::GetAsmLocomotionDeltaReference(AsmData, InState, InStartTime, InEndTime, 0, OutTransform);
}

fw::Transform GfComAsm::GetLocomotionTransform() const
{
	if (not Control)
	{
		return fw::Transform::Identity;
	}

	const anm::Transform& LocomotionTransform = Control->GetLocomotionTransform();

	return fw::Transform(LocomotionTransform.Position, LocomotionTransform.Rotation);
}

const anm::AsmData* GfComAsm::GetResource() const
{
	if (not Control)
	{
		return nullptr;
	}

	return Control->GetAsmData();
}
