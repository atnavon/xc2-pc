#pragma once

#include "gf.h"

#include "anm/AsmCommon.h"
#include "anm/IAsmListener.h"

#include "fw/AnimAsmPoseSampler.h"
#include "fw/AnimAsmUpdater.h"

#include "mm/Function.h"
#include "mm/Vector.h"

MM_NAMESPACE(gf)

using GfEventAnimAsmCallback = mm::Delegate<void(GfComEventAnim*, const GfAsmCallbackData&)>;

struct GfEventAnimAsmCallbackLayer
{
	const char* Name = nullptr;
	GfEventAnimAsmCallback Callback;
};

class GfEventAnimAsm : public mm::NoCopy, public anm::IAsmListener
{
public:
	GfEventAnimAsm();
	virtual ~GfEventAnimAsm() override;
	virtual void IAsmListener_Callback(anm::AsmListenerCallbackType InType, const anm::AsmNotify& InNotify) override;
	void Setup(uint8 InLayerIndex, GfComModel* InModelComponent, anm::AsmData* InAsmData, const char* InState, bool bInLocalSpace);
	void Cleanup(uint8 InLayerIndex);
	void ExecuteCallbacks(GfComEventAnim* InEventAnimComponent);
	void SetCallback(uint32 InLayerIndex, const char* InName, const GfEventAnimAsmCallback& InCallback);
	bool SetState(const char* InState, GfAnimLayer InLayer);
	bool ExecCommand(const char* InCommand, GfAnimLayer InLayer);
	bool SetVariableFloat(const char* InVariable, float InValue);
	bool SetVariableInt(const char* InVariable, int32 InValue);
	bool GetVariableFloat(const char* InVariable, float& OutValue);
	bool GetVariableInt(const char* InVariable, int32& OutValue);
	void Pause(bool bInEnable);
	void SetLocalTime(float InTime, GfAnimLayer InLayer);
	void SetSpeed(float InSpeed, GfAnimLayer InLayer);
	bool EaseIn(const char* InState, GfAnimLayer InLayer);
	bool EaseOut(const char* InState, GfAnimLayer InLayer);
	bool SetEaseWeight(const char* InState, float InWeight, GfAnimLayer InLayer);
	bool SetEaseSpeed(const char* InState, float InSpeed, GfAnimLayer InLayer);
	const char* GetState(GfAnimLayer InLayer);
	bool GetDuration(const char* InState, float& OutDuration);
	bool GetLocomotionReference(const char* InState, float InTime, anm::Transform& OutTransform);
	fw::Transform GetLocomotionTransform() const;
	bool IsEnd(GfAnimLayer InLayer) const;

private:
	GfComModel* ModelComponent = nullptr;
	anm::AsmControl* Control = nullptr;
	fw::AnimAsmUpdater Updater;
	fw::AnimAsmPoseSampler PoseSampler;
	GfEventAnimAsmCallbackLayer CallbackLayers[anm::NOTIFY_LAYER_MAX];
	mm::Vector<GfAsmCallbackData> PendingCallbackData;
	bool bBound = false;
};

MM_NAMESPACE_END()
