#include "GfComEventAnim.h"

#include "GfAnimCommon.h"
#include "GfComModel.h"
#include "GfObj.h"

GfComEventAnim::GfComEventAnim()
{
}

GfComEventAnim::~GfComEventAnim()
{
}

void GfComEventAnim::ChangeLayer(uint8 InPrevLayerIndex, uint8 InNewLayerIndex)
{
	Cleanup();
}

void GfComEventAnim::Cleanup()
{
	MotControl.Cleanup(GetLayerIndex());
	AsmControl.Cleanup(GetLayerIndex());

	AsmData = nullptr;
	StartState.Clear();
	Flags.Clear();
}

void GfComEventAnim::Setup(const GfComEventAnimParams& InParams)
{
	AsmData = InParams.AsmData;
	StartState = InParams.StartState;
	bLocalSpace = InParams.bLocalSpace;

	UpdateSetup();
}

void GfComEventAnim::UpdateSetup()
{
	if (Flags.Test(GfComEventAnimFlag_Setup))
	{
		return;
	}

	GfComModel* ModelComponent = GetObj()->GetModelComponent();

	if (not ModelComponent)
	{
		return;
	}

	AsmControl.Setup(GetLayerIndex(), ModelComponent, AsmData, StartState, bLocalSpace);
	MotControl.Setup(ModelComponent, AsmData, bLocalSpace);

	Flags.Set(GfComEventAnimFlag_Setup);
}

void GfComEventAnim::ExecCallbacks()
{
	AsmControl.ExecuteCallbacks(this);
}

void GfComEventAnim::SetCallback(uint32 InLayerIndex, const char* InName, const GfEventAnimAsmCallback& InDelegate)
{
	AsmControl.SetCallback(InLayerIndex, InName, InDelegate);
}

bool GfComEventAnim::SetState(const char* InState)
{
	return AsmControl.SetState(InState, GfAnimLayer_Main);
}

const char* GfComEventAnim::GetState()
{
	return AsmControl.GetState(GfAnimLayer_Main);
}

bool GfComEventAnim::ExecCommand(const char* InCommand)
{
	return AsmControl.ExecCommand(InCommand, GfAnimLayer_Main);
}

bool GfComEventAnim::SetVariableFloat(const char* InVariable, float InValue)
{
	return AsmControl.SetVariableFloat(InVariable, InValue);
}

bool GfComEventAnim::SetVariableInt(const char* InVariable, int32 InValue)
{
	return AsmControl.SetVariableInt(InVariable, InValue);
}

bool GfComEventAnim::GetVariableFloat(const char* InVariable, float& OutValue)
{
	return AsmControl.GetVariableFloat(InVariable, OutValue);
}

bool GfComEventAnim::GetVariableInt(const char* InVariable, int32& OutValue)
{
	return AsmControl.GetVariableInt(InVariable, OutValue);
}

bool GfComEventAnim::EaseIn(const char* InState, GfAnimLayer InLayer)
{
	UpdateSetup();

	bool bAsmResult = AsmControl.EaseIn(InState, InLayer);
	bool bMotResult = MotControl.EaseIn(InState);

	return bAsmResult or bMotResult;
}

bool GfComEventAnim::EaseOut(const char* InState, GfAnimLayer InLayer)
{
	bool bAsmResult = AsmControl.EaseOut(InState, InLayer);
	bool bMotResult = MotControl.EaseOut(InState);

	return bAsmResult or bMotResult;
}

bool GfComEventAnim::SetEaseWeight(const char* InState, float InWeight, GfAnimLayer InLayer)
{
	bool bAsmResult = AsmControl.SetEaseWeight(InState, InWeight, InLayer);
	bool bMotResult = MotControl.SetEaseWeight(InState, InWeight);

	return bAsmResult or bMotResult;
}

bool GfComEventAnim::SetEaseSpeed(const char* InState, float InSpeed, GfAnimLayer InLayer)
{
	bool bAsmResult = AsmControl.SetEaseSpeed(InState, InSpeed, InLayer);
	bool bMotResult = MotControl.SetEaseSpeed(InState, InSpeed);

	return bAsmResult or bMotResult;
}

void GfComEventAnim::Play(const void* InBinData, float InStartTime)
{
	UpdateSetup();

	MotControl.Init(GetLayerIndex(), &InBinData, 1);
	MotControl.Play(0, InStartTime);
	AsmControl.Pause(true);
}

void GfComEventAnim::Stop()
{
	MotControl.Stop(GetLayerIndex());
	AsmControl.Pause(false);
}

void GfComEventAnim::SetLocalTime(float InTime, GfAnimLayer InLayer)
{
	AsmControl.SetLocalTime(InTime, InLayer);
}

void GfComEventAnim::SetSpeed(float InSpeed, GfAnimLayer InLayer)
{
	UpdateSetup();

	AsmControl.SetSpeed(InSpeed, InLayer);
	MotControl.SetSpeed(InSpeed);
}

void GfComEventAnim::InitMulti(const void** InBinDatas, uint32 InAnimCount)
{
	UpdateSetup();

	MotControl.Init(GetLayerIndex(), InBinDatas, InAnimCount);
}

void GfComEventAnim::PlayMulti(uint32 InAnimIndex, float InStartTime)
{
	MotControl.Play(InAnimIndex, InStartTime);
	AsmControl.Pause(true);
}

void GfComEventAnim::StopMulti()
{
	MotControl.Stop(GetLayerIndex());
	AsmControl.Pause(false);
}

void GfComEventAnim::SetWeightsMulti(const float* InWeights)
{
	MotControl.SetWeights(InWeights);
}

bool GfComEventAnim::GetDuration(const char* InState, float& OutDuration)
{
	return AsmControl.GetDuration(InState, OutDuration);
}

bool GfComEventAnim::GetLocomotionReference(const char* InState, float InTime, anm::Transform& OutTransform)
{
	return AsmControl.GetLocomotionReference(InState, InTime, OutTransform);
}

fw::Transform GfComEventAnim::GetLocomotionTransform() const
{
	return AsmControl.GetLocomotionTransform();
}

bool GfComEventAnim::IsEnd(GfAnimLayer InLayer) const
{
	return AsmControl.IsEnd(InLayer);
}

bool GfComEventAnim::IsEndMulti() const
{
	return MotControl.IsEnd();
}

bool GfComEventAnim::IsAsm() const
{
	return AsmData != nullptr;
}
